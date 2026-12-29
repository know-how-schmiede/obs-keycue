// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include "core/keycue.hpp"
#include <QByteArray>
#include <QString>

namespace keycue {
class CatalogFile {
public:
	static Catalog parse(const QByteArray &bytes);
	static QByteArray serialize(const Catalog &catalog);
	static Catalog load(const QString &path);
	static void save(const QString &path, const Catalog &catalog);
};
} // namespace keycue
