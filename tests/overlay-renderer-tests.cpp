// SPDX-License-Identifier: GPL-2.0-or-later
#include "ui/overlay-renderer.hpp"
#include <QApplication>
#include <QDir>
#include <cmath>
#include <iostream>
#include <stdexcept>
using namespace keycue;
namespace {
int checks = 0;
void check(bool value, const char *description) { if (!value) throw std::runtime_error(description); ++checks; }
bool near(double a, double b) { return std::abs(a - b) < 0.01; }
QRectF keysBounds(const OverlayLayout &layout) {
	QRectF result;
	for (const auto &rect : layout.keyRects) result = result.isNull() ? rect : result.united(rect);
	return result;
}
}
int main(int argc, char **argv)
{
	QApplication app(argc, argv);
	try {
		const QStringList keys{"Strg", "Umschalt", "S"}; const QString note("Ansicht speichern");
		OverlayStyle style;
		auto layout = layoutOverlay(keys, note, style);
		check(layout.background == QRectF(0, 0, 960, 160), "legacy canvas and fixed box preserved");
		check(layout.keyRects.size() == 3, "one cap per key");
		check(near(keysBounds(layout).left(), 20), "left keys respect horizontal padding");
		check(near(layout.descriptionRect.left(), 20), "left note respects horizontal padding");
		check(near(layout.keyRects.front().top(), 18), "keys respect vertical padding");
		style.keys = style.description = HorizontalAlignment::Center; layout = layoutOverlay(keys, note, style);
		check(near(keysBounds(layout).center().x(), 480), "key row centered as one group");
		check(near(layout.descriptionRect.center().x(), 480), "description centered independently of width");
		style.keys = style.description = HorizontalAlignment::Right; layout = layoutOverlay(keys, note, style);
		check(near(keysBounds(layout).right(), 940), "right key edge includes padding");
		check(near(layout.descriptionRect.right(), 940), "right note edge includes padding");
		style.description = HorizontalAlignment::Left; layout = layoutOverlay(keys, note, style);
		check(near(keysBounds(layout).right(), 940) && near(layout.descriptionRect.left(), 20), "key and note alignment independent");
		style.fitBackground = true; style.box = HorizontalAlignment::Left;
		layout = layoutOverlay(keys, note, style);
		check(layout.background.width() < 960 && layout.background.height() < 160, "compact background fits content in both dimensions");
		check(near(layout.background.width(), keysBounds(layout).width() + 40), "compact width follows widest row plus padding");
		const auto compactWidth = layout.background.width(), compactHeight = layout.background.height();
		style.paddingX = 40; style.paddingY = 28; layout = layoutOverlay(keys, note, style);
		check(near(layout.background.width(), compactWidth + 40), "horizontal padding grows both sides");
		check(near(layout.background.height(), compactHeight + 20), "vertical padding grows top and bottom");
		style.paddingX = 20; style.paddingY = 18; style.box = HorizontalAlignment::Center; layout = layoutOverlay(keys, note, style);
		check(near(layout.background.center().x(), 480), "compact background centered in placement area");
		style.box = HorizontalAlignment::Right; layout = layoutOverlay(keys, note, style);
		check(near(layout.background.right(), 960), "compact background right anchored");
		const auto shortLayout = layout;
		layout = layoutOverlay({"S"}, "Eine längere Beschreibung bestimmt die Breite", style);
		check(layout.background.width() > shortLayout.background.width(), "longer description determines compact width");
		style.width = 480; style.height = 240; layout = layoutOverlay(keys, QString(1000, 'W'), style);
		check(near(layout.background.width(), 480), "long description constrained by configured width");
		check(layout.description.size() < 1000, "long note elided");
		const auto image = renderOverlay(keys, note, style);
		check(image.size() == QSize(480, 240), "source dimensions have no fixed aspect ratio");
		check(image.pixelColor(0, 239).alpha() == 0, "unused canvas stays transparent");
		style.width = 960; style.height = 160;
		const auto fitted = renderOverlay(keys, note, style); layout = layoutOverlay(keys, note, style);
		check(fitted.pixelColor(0, 40).alpha() == 0, "outside right anchored compact box transparent");
		check(fitted.pixelColor(959, 50).alpha() > 0, "compact background reaches right anchor");
		layout = layoutOverlay(keys, "", style);
		check(near(layout.background.height(), 90), "empty note removes note row and gap");
		check(layout.descriptionRect.isEmpty(), "no phantom note rectangle");
		style.width = -10; style.height = 99999; style.paddingX = -2; style.paddingY = 999;
		const auto sanitized = style.normalized();
		check(sanitized.width == 240 && sanitized.height == 2160 && sanitized.paddingX == 0 && sanitized.paddingY == 120, "invalid dimensions and margins clamped");
		check(style.identity() == sanitized.identity(), "cache identity uses normalized style");
		style = {}; style.width = 240; style.height = 100; style.paddingX = style.paddingY = 120; style.fitBackground = true;
		const QStringList manyKeys{"Strg", "Umschalt", "Alt", "Win", "F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8"};
		layout = layoutOverlay(manyKeys, note, style);
		for (const auto &rect : layout.keyRects) check(layout.background.adjusted(-0.01, -0.01, 0.01, 0.01).contains(rect), "extreme margins keep caps inside box");
		check(!renderOverlay(manyKeys, note, style).isNull(), "extreme layout renders safely");
		if (argc > 1) {
			const QDir directory(QString::fromLocal8Bit(argv[1])); check(QDir().mkpath(directory.path()), "artifact directory");
			for (const auto &pair : {std::pair{"left", HorizontalAlignment::Left}, {"center", HorizontalAlignment::Center}, {"right", HorizontalAlignment::Right}}) {
				OverlayStyle sample; sample.keys = sample.description = pair.second;
				check(renderOverlay(keys, note, sample).save(directory.filePath(QString(pair.first) + "-fixed.png")), "fixed sample saved");
				sample.fitBackground = true; sample.box = pair.second; sample.paddingX = 28; sample.paddingY = 22;
				check(renderOverlay(keys, note, sample).save(directory.filePath(QString(pair.first) + "-compact.png")), "compact sample saved");
			}
		}
		std::cout << "PASS: " << checks << " overlay geometry/pixel checks\n"; return 0;
	} catch (const std::exception &exception) { std::cerr << "FAIL after " << checks << ": " << exception.what() << '\n'; return 1; }
}
