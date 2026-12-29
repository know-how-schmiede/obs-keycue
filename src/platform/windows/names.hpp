// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include "core/keycue.hpp"
#include <QStringList>
namespace keycue::windows {
QStringList keyNames(const Combination &combination);
QString shortcutText(const Combination &combination);
Combination parseShortcut(const QString &text);
} // namespace keycue::windows
