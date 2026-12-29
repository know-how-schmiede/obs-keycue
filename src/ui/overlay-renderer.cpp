// SPDX-License-Identifier: GPL-2.0-or-later
#include "overlay-renderer.hpp"
#include <QFontMetricsF>
#include <QPainter>
#include <QPainterPath>
#include <algorithm>
#include <cmath>

namespace keycue {
namespace {
double offset(HorizontalAlignment alignment, double space)
{
	switch (alignment) {
	case HorizontalAlignment::Center: return space / 2;
	case HorizontalAlignment::Right: return space;
	default: return 0;
	}
}
HorizontalAlignment normalize(HorizontalAlignment value)
{
	return value == HorizontalAlignment::Center || value == HorizontalAlignment::Right ? value : HorizontalAlignment::Left;
}
double rowWidth(const QStringList &labels, const QFont &font)
{
	const QFontMetricsF metrics(font);
	double width = std::max(0, static_cast<int>(labels.size()) - 1) * 10.0;
	for (const auto &label : labels) width += metrics.horizontalAdvance(label) + 32;
	return width;
}
}
OverlayStyle OverlayStyle::normalized() const
{
	auto result = *this;
	result.width = std::clamp(width, 240, 3840);
	result.height = std::clamp(height, 100, 2160);
	result.paddingX = std::clamp(paddingX, 0, 120);
	result.paddingY = std::clamp(paddingY, 0, 120);
	result.keys = normalize(keys); result.description = normalize(description); result.box = normalize(box);
	return result;
}
QString OverlayStyle::identity() const
{
	const auto value = normalized();
	return QString("%1/%2/%3/%4/%5/%6/%7/%8").arg(value.width).arg(value.height).arg(value.paddingX)
		.arg(value.paddingY).arg(value.fitBackground).arg(static_cast<int>(value.keys))
		.arg(static_cast<int>(value.description)).arg(static_cast<int>(value.box));
}
OverlayLayout layoutOverlay(const QStringList &labels, const QString &description, const OverlayStyle &requested)
{
	OverlayLayout result;
	result.style = requested.normalized();
	const auto &style = result.style;
	const double px = std::min<double>(style.paddingX, (style.width - 1) / 2.0);
	const double py = std::min<double>(style.paddingY, (style.height - 1) / 2.0);
	const double availableWidth = std::max(1.0, style.width - 2 * px);
	const double availableHeight = std::max(1.0, style.height - 2 * py);
	int pointSize = 18;
	for (;;) {
		result.keyFont = QFont("Segoe UI", pointSize, QFont::DemiBold);
		if (rowWidth(labels, result.keyFont) <= availableWidth || pointSize <= 8) break;
		--pointSize;
	}
	result.descriptionFont = QFont("Segoe UI", 17);
	const QFontMetricsF descriptionMetrics(result.descriptionFont);
	const double naturalRowWidth = rowWidth(labels, result.keyFont);
	const double keysWidth = std::min(availableWidth, naturalRowWidth);
	const double naturalDescriptionWidth = descriptionMetrics.horizontalAdvance(description);
	const double contentWidth = style.fitBackground
		? std::min(availableWidth, std::ceil(std::max(keysWidth, naturalDescriptionWidth))) : availableWidth;
	const double width = contentWidth + 2 * px;
	const double gap = description.isEmpty() ? 0 : std::min(12.0, availableHeight / 8);
	const double keyHeight = labels.empty() ? 0 : std::min(54.0,
		std::max(1.0, availableHeight - (description.isEmpty() ? 0 : std::min(descriptionMetrics.height(), availableHeight / 2) + gap)));
	const double descriptionHeight = description.isEmpty() ? 0 : std::max(0.0, availableHeight - keyHeight - gap);
	const double height = style.fitBackground
		? std::min<double>(style.height, 2 * py + keyHeight + gap + std::min(descriptionHeight, descriptionMetrics.height())) : style.height;
	const double x = offset(style.box, style.width - width);
	result.background = QRectF(x, 0, width, height);
	double keyX = x + px + offset(style.keys, contentWidth - keysWidth);
	const double scale = naturalRowWidth > 0 ? keysWidth / naturalRowWidth : 1;
	const QFontMetricsF keyMetrics(result.keyFont);
	for (const auto &label : labels) {
		const double capWidth = (keyMetrics.horizontalAdvance(label) + 32) * scale;
		result.keyRects.emplace_back(keyX, py, capWidth, keyHeight);
		keyX += capWidth + 10 * scale;
	}
	result.description = descriptionMetrics.elidedText(description, Qt::ElideRight, contentWidth);
	const double descriptionWidth = std::min(contentWidth, descriptionMetrics.horizontalAdvance(result.description));
	result.descriptionRect = QRectF(x + px + offset(style.description, contentWidth - descriptionWidth), py + keyHeight + gap,
		descriptionWidth, std::max(0.0, height - 2 * py - keyHeight - gap));
	return result;
}
QImage renderOverlay(const QStringList &labels, const QString &description, const OverlayStyle &style)
{
	const auto layout = layoutOverlay(labels, description, style);
	QImage image(layout.style.width, layout.style.height, QImage::Format_RGBA8888);
	if (image.isNull()) return image;
	image.fill(Qt::transparent);
	QPainter painter(&image);
	painter.setRenderHint(QPainter::Antialiasing);
	QPainterPath background;
	const double radius = std::min({18.0, layout.background.width() / 2, layout.background.height() / 2});
	background.addRoundedRect(layout.background, radius, radius);
	painter.fillPath(background, QColor(18, 24, 35, 224));
	painter.setClipPath(background);
	painter.setFont(layout.keyFont);
	const QFontMetricsF metrics(layout.keyFont);
	for (int index = 0; index < static_cast<int>(layout.keyRects.size()); ++index) {
		const auto &rect = layout.keyRects[index];
		painter.setPen(Qt::NoPen); painter.setBrush(QColor(236, 241, 248));
		painter.drawRoundedRect(rect, 8, 8);
		painter.setPen(QColor(16, 24, 40));
		const auto label = metrics.elidedText(labels[index], Qt::ElideRight, std::max(0.0, rect.width() - 8));
		painter.drawText(rect, Qt::AlignCenter, label);
	}
	painter.setFont(layout.descriptionFont); painter.setPen(Qt::white);
	painter.drawText(layout.descriptionRect, Qt::AlignVCenter | Qt::AlignLeft | Qt::TextSingleLine, layout.description);
	return image;
}
} // namespace keycue
