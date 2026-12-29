// SPDX-License-Identifier: GPL-2.0-or-later
#include "ui/branding.hpp"
#include <QApplication>
#include <QDesktopServices>
#include <QDialog>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QList>
#include <QUrl>
#include <QVBoxLayout>
#include <iostream>
#include <stdexcept>

class BrowserTrap : public QObject {
	Q_OBJECT
public:
	QList<QUrl> opened;
public Q_SLOTS:
	void capture(const QUrl &url) { opened.push_back(url); }
};
namespace {
int checks = 0;
void check(bool value, const char *description) { if (!value) throw std::runtime_error(description); ++checks; }
}
int main(int argc, char **argv)
{
	QApplication app(argc, argv);
	try {
		const auto icon = keycue::brandIcon();
		check(!icon.isNull(), "embedded icon available");
		check(QFile::exists(QString::fromLatin1(keycue::brandLogoResource)), "logo packaged in Qt resource");
		QImage image(QString::fromLatin1(keycue::brandLogoResource));
		check(!image.isNull(), "embedded PNG decodes");
		check(image.hasAlphaChannel() && image.pixelColor(0, 0).alpha() == 0, "logo background genuinely transparent");
		check(image.width() == image.height() && image.width() >= 512, "square high resolution master");
		for (int size : {16, 24, 32, 48, 64}) {
			const auto pixmap = icon.pixmap(size, size);
			check(!pixmap.isNull(), "icon size renders");
			check(pixmap.size() == QSize(size, size), "icon size exact");
		}
		QDialog dialog; keycue::applyBranding(&dialog);
		check(!dialog.windowIcon().isNull(), "window icon applied");
		auto *layout = new QVBoxLayout(&dialog);
		auto *header = keycue::createBrandHeader(&dialog); layout->addWidget(header);
		check(header->objectName() == "keycueBrandHeader", "visible brand header");
		auto *logo = header->findChild<QLabel *>("keycueBrandLogo");
		check(logo && !logo->pixmap().isNull(), "header logo displayed");
		check(header->findChild<QLabel *>("keycueBrandName")->text() == "KeyCue OBS", "project name accurate");
		auto *link = header->findChild<QLabel *>("keycueBrandLink");
		check(link && link->text().contains(QString::fromLatin1(keycue::brandWebsite)), "brand website exact");
		check(link->textInteractionFlags().testFlag(Qt::LinksAccessibleByKeyboard), "website keyboard accessible");
		BrowserTrap trap; QDesktopServices::setUrlHandler("https", &trap, "capture");
		check(trap.opened.empty(), "no website opened during widget construction");
		check(QMetaObject::invokeMethod(link, "linkActivated", Qt::DirectConnection,
			Q_ARG(QString, QString::fromLatin1(keycue::brandWebsite))), "link activation connected");
		check(trap.opened == QList<QUrl>{QUrl(QString::fromLatin1(keycue::brandWebsite))}, "click opens approved website without real network in test");
		check(QMetaObject::invokeMethod(link, "linkActivated", Qt::DirectConnection,
			Q_ARG(QString, QString("https://example.invalid/"))), "unexpected link test signal");
		check(trap.opened.size() == 1, "unexpected link targets ignored");
		QDesktopServices::unsetUrlHandler("https");
		const auto html = keycue::brandInfoHtml();
		check(html.contains(QString::fromLatin1(keycue::brandLogoResource)) && html.contains(QString::fromLatin1(keycue::brandWebsite)), "OBS properties use same logo and link");
		auto *compact = keycue::createBrandHeader(&dialog, true); layout->addWidget(compact);
		check(compact->findChild<QLabel *>("keycueBrandLogo")->size() == QSize(32, 32), "compact dialog header");
		QWidget dark; auto darkPalette = dark.palette(); darkPalette.setColor(QPalette::Window, QColor("#121823")); dark.setPalette(darkPalette);
		auto *darkHeader = keycue::createBrandHeader(&dark);
		check(darkHeader->findChild<QLabel *>("keycueBrandLink")->text().contains("#55dde5"), "bright link on dark theme");
		QWidget light; auto lightPalette = light.palette(); lightPalette.setColor(QPalette::Window, Qt::white); light.setPalette(lightPalette);
		auto *lightHeader = keycue::createBrandHeader(&light);
		check(lightHeader->findChild<QLabel *>("keycueBrandLink")->text().contains("#005a75"), "dark link on light theme");
		QImage banner(QString::fromUtf8(KEYCUE_IMAGES_DIR) + "/keycue-banner.png");
		check(!banner.isNull() && banner.width() > banner.height() * 2.7 && banner.width() < banner.height() * 3.3, "README banner packaged and wide");
		if (argc > 1) {
			dialog.resize(600, 160); dialog.show(); app.processEvents();
			QImage rendered(dialog.size(), QImage::Format_ARGB32); rendered.fill(Qt::transparent); dialog.render(&rendered);
			check(rendered.save(QString::fromLocal8Bit(argv[1])), "brand widget screenshot saved");
		}
		std::cout << "PASS: " << checks << " branding/resource/link checks\n"; return 0;
	} catch (const std::exception &exception) { std::cerr << "FAIL after " << checks << ": " << exception.what() << '\n'; return 1; }
}
#include "branding-tests.moc"
