// SPDX-License-Identifier: GPL-2.0-or-later
#include "branding.hpp"
#include <QApplication>
#include <QDesktopServices>
#include <QHBoxLayout>
#include <QLabel>
#include <QResource>
#include <QUrl>
#include <QVBoxLayout>
#include <QWidget>

// Qt's generated resource symbols live in the global namespace.
static void registerBrandingResource() { Q_INIT_RESOURCE(keycue_branding); }
static void unregisterBrandingResource() { Q_CLEANUP_RESOURCE(keycue_branding); }
static void ensureBrandingResource()
{
	static const bool ready = [] { registerBrandingResource(); return true; }();
	(void)ready;
}
namespace keycue {
static QString websiteLink(const QPalette &palette)
{
	const auto color = palette.color(QPalette::Window).lightness() < 128 ? "#55dde5" : "#005a75";
	return "<a href=\"" + QString::fromLatin1(brandWebsite) + "\" style=\"color:" + color + "\">Know-How-Schmiede</a>";
}
QIcon brandIcon()
{
	ensureBrandingResource();
	return QIcon(QString::fromLatin1(brandLogoResource));
}
void applyBranding(QWidget *window) { window->setWindowIcon(brandIcon()); }
QWidget *createBrandHeader(QWidget *parent, bool compact)
{
	auto *header = new QWidget(parent); header->setObjectName("keycueBrandHeader");
	auto *row = new QHBoxLayout(header); row->setContentsMargins(0, 0, 0, compact ? 4 : 8);
	const int size = compact ? 32 : 48;
	auto *logo = new QLabel(header); logo->setObjectName("keycueBrandLogo");
	logo->setAccessibleName("KeyCue OBS Logo"); logo->setFixedSize(size, size);
	logo->setPixmap(brandIcon().pixmap(size, size)); row->addWidget(logo);
	auto *copy = new QVBoxLayout; copy->setSpacing(1);
	auto *name = new QLabel("KeyCue OBS", header); name->setObjectName("keycueBrandName");
	auto font = name->font(); font.setBold(true); font.setPointSizeF(compact ? 11 : 14); name->setFont(font);
	copy->addWidget(name);
	auto *link = new QLabel("Ein Projekt der " + websiteLink(header->palette()), header);
	link->setObjectName("keycueBrandLink"); link->setTextFormat(Qt::RichText); link->setWordWrap(true);
	link->setTextInteractionFlags(Qt::LinksAccessibleByMouse | Qt::LinksAccessibleByKeyboard);
	link->setOpenExternalLinks(false);
	QObject::connect(link, &QLabel::linkActivated, link, [](const QString &target) {
		if (target == QString::fromLatin1(brandWebsite)) QDesktopServices::openUrl(QUrl(QString::fromLatin1(brandWebsite)));
	});
	copy->addWidget(link); row->addLayout(copy, 1);
	return header;
}
QString brandInfoHtml()
{
	ensureBrandingResource();
	return "<table cellspacing=\"0\" cellpadding=\"4\"><tr><td><img src=\"" + QString::fromLatin1(brandLogoResource) +
		"\" width=\"32\" height=\"32\" /></td><td><b>KeyCue OBS</b><br />Ein Projekt der " +
		websiteLink(QApplication::palette()) + "</td></tr></table>";
}
void releaseBrandingResources() { unregisterBrandingResource(); }
} // namespace keycue
