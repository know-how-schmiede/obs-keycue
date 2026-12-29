// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <QIcon>
#include <QString>
class QWidget;

namespace keycue {
inline constexpr char brandWebsite[] = "https://know-how-schmiede.de/";
inline constexpr char brandLogoResource[] = ":/keycue/branding/logo.png";
QIcon brandIcon();
void applyBranding(QWidget *window);
QWidget *createBrandHeader(QWidget *parent, bool compact = false);
QString brandInfoHtml();
void releaseBrandingResources();
} // namespace keycue
