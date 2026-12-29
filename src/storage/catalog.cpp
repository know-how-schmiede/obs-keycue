// SPDX-License-Identifier: GPL-2.0-or-later
#include "catalog.hpp"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <nlohmann/json.hpp>
#include <regex>
#include <set>
#include <stdexcept>

namespace keycue {
using Json = nlohmann::json;
namespace {
constexpr qsizetype maxBytes = 4 * 1024 * 1024;
void require(bool valid, const char *message)
{
	if (!valid)
		throw std::runtime_error(message);
}
void fields(const Json &object, std::initializer_list<const char *> keys)
{
	require(object.is_object() && object.size() == keys.size(), "Fehlende oder unbekannte JSON-Felder.");
	for (auto key : keys)
		require(object.contains(key), "Erforderliches JSON-Feld fehlt.");
}
std::string text(const Json &value)
{
	require(value.is_string(), "JSON-Feld muss eine Zeichenkette sein.");
	auto result = value.get<std::string>();
	require(result.find('\0') == std::string::npos, "NUL-Zeichen sind im Katalog nicht erlaubt.");
	return result;
}
std::string executable(const Json &value)
{
	const auto original = QString::fromUtf8(text(value).c_str());
	require(QDir::isAbsolutePath(original) && original.endsWith(".exe", Qt::CaseInsensitive),
		"Programmzuordnung muss ein absoluter EXE-Pfad sein.");
	return QDir::cleanPath(QDir::fromNativeSeparators(original)).toLower().toUtf8().toStdString();
}
} // namespace

Catalog CatalogFile::parse(const QByteArray &bytes)
{
	require(bytes.size() <= maxBytes, "Katalogdatei ist zu gross (maximal 4 MiB).");
	std::vector<std::set<std::string>> objects;
	auto callback = [&](int depth, Json::parse_event_t event, Json &parsed) {
		require(depth <= 16, "JSON ist zu tief verschachtelt.");
		if (event == Json::parse_event_t::object_start)
			objects.emplace_back();
		else if (event == Json::parse_event_t::key)
			require(!objects.empty() && objects.back().insert(parsed.get<std::string>()).second,
				"Doppelter JSON-Schluessel.");
		else if (event == Json::parse_event_t::object_end)
			objects.pop_back();
		return true;
	};
	const auto root = Json::parse(bytes.constData(), bytes.constData() + bytes.size(), callback);
	fields(root, {"schema_version", "programs", "entries"});
	require(root["schema_version"].is_number_integer() && root["schema_version"] == 1,
		"Nicht unterstuetzte Katalog-Schemaversion.");
	require(root["programs"].is_array() && root["entries"].is_array(), "Programme und Eintraege muessen Listen sein.");
	require(root["programs"].size() <= 500 && root["entries"].size() <= 10000, "Zu viele Katalogeintraege.");
	Catalog result;
	for (const auto &item : root["programs"]) {
		fields(item, {"id", "name", "executable"});
		auto id = text(item["id"]);
		require(std::regex_match(id, std::regex("[A-Za-z0-9._-]{1,128}")), "Ungueltige Programm-ID.");
		result.programs.push_back({id, text(item["name"]), executable(item["executable"])});
	}
	for (const auto &item : root["entries"]) {
		fields(item, {"program", "modifiers", "keys", "note", "enabled"});
		require(item["modifiers"].is_number_unsigned() && item["modifiers"].get<std::uint64_t>() <= 31,
			"Ungueltige Modifikatoren.");
		require(item["keys"].is_array() && item["keys"].size() <= 8 && item["enabled"].is_boolean(),
			"Ungueltige Tastenliste oder Freigabe.");
		Combination combination;
		combination.modifiers = item["modifiers"].get<unsigned>();
		for (const auto &key : item["keys"]) {
			require(key.is_number_unsigned() && key.get<std::uint64_t>() > 0 && key.get<std::uint64_t>() <= 254,
				"Ungueltiger Tastencode.");
			combination.keys.push_back(key.get<std::uint16_t>());
		}
		result.entries.push_back({text(item["program"]), combination, text(item["note"]), item["enabled"].get<bool>()});
	}
	const auto error = result.validate();
	if (!error.empty())
		throw std::runtime_error(error);
	return result;
}

QByteArray CatalogFile::serialize(const Catalog &catalog)
{
	const auto error = catalog.validate();
	if (!error.empty())
		throw std::runtime_error(error);
	Json root = {{"schema_version", 1}, {"programs", Json::array()}, {"entries", Json::array()}};
	for (const auto &program : catalog.programs)
		root["programs"].push_back({{"id", program.id}, {"name", program.name}, {"executable", program.executable}});
	for (const auto &entry : catalog.entries)
		root["entries"].push_back({{"program", entry.program}, {"modifiers", entry.combination.modifiers},
			{"keys", entry.combination.keys}, {"note", entry.note}, {"enabled", entry.enabled}});
	const auto content = QByteArray::fromStdString(root.dump(2)) + '\n';
	// Roundtrip validation ensures that files written here satisfy the strict import schema.
	parse(content);
	return content;
}

Catalog CatalogFile::load(const QString &path)
{
	QFile file(path);
	if (!file.exists())
		return {};
	if (!file.open(QIODevice::ReadOnly))
		throw std::runtime_error(file.errorString().toStdString());
	require(file.size() <= maxBytes, "Katalogdatei ist zu gross.");
	return parse(file.readAll());
}

void CatalogFile::save(const QString &path, const Catalog &catalog)
{
	const auto bytes = serialize(catalog);
	if (!QDir().mkpath(QFileInfo(path).absolutePath()))
		throw std::runtime_error("Katalogverzeichnis konnte nicht erstellt werden.");
	QSaveFile file(path);
	file.setDirectWriteFallback(false);
	if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit())
		throw std::runtime_error(file.errorString().toStdString());
}
} // namespace keycue
