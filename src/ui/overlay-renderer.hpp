// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <QFont>
#include <QImage>
#include <QRectF>
#include <QStringList>
#include <vector>

namespace keycue {
enum class HorizontalAlignment { Left, Center, Right };
struct OverlayStyle {
	int width = 960;
	int height = 160;
	int paddingX = 20;
	int paddingY = 18;
	bool fitBackground = false;
	HorizontalAlignment keys = HorizontalAlignment::Left;
	HorizontalAlignment description = HorizontalAlignment::Left;
	HorizontalAlignment box = HorizontalAlignment::Left;
	OverlayStyle normalized() const;
	QString identity() const;
};
struct OverlayLayout {
	OverlayStyle style;
	QRectF background;
	std::vector<QRectF> keyRects;
	QRectF descriptionRect;
	QFont keyFont;
	QFont descriptionFont;
	QString description;
};
OverlayLayout layoutOverlay(const QStringList &labels, const QString &description, const OverlayStyle &style);
QImage renderOverlay(const QStringList &labels, const QString &description, const OverlayStyle &style);
} // namespace keycue
