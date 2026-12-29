// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include "core/keycue.hpp"
#include <optional>
class QWidget;
namespace keycue {
std::optional<Program> chooseOpenWindow(QWidget *parent);
}
