// SPDX-License-Identifier: GPL-2.0-or-later
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "storage/catalog.hpp"
#include "platform/windows/names.hpp"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <nlohmann/json.hpp>
#include <iostream>
#include <stdexcept>

using namespace keycue;
using Json = nlohmann::json;
namespace {
int checks = 0;
void check(bool value, const char *description)
{
	++checks;
	if (!value) throw std::runtime_error(description);
}
void rejected(const QByteArray &bytes, const char *description)
{
	bool failed = false;
	try { CatalogFile::parse(bytes); } catch (const std::exception &) { failed = true; }
	check(failed, description);
}
QByteArray read(const QString &path)
{
	QFile file(path);
	check(file.open(QIODevice::ReadOnly), "read test file");
	return file.readAll();
}
}
int main(int argc, char **argv)
{
	QCoreApplication application(argc, argv);
	try {
		Catalog catalog{{{"cad", "CAD", "C:/Apps/Cad.exe"}, {"web", "Browser", "C:/Apps/Web.exe"}},
			{{"cad", {Control | Shift, {83}}, "Speichern unter", true}, {"web", {Control, {83}}, "Web speichern", false}}};
		const auto valid = CatalogFile::serialize(catalog);
		auto parsed = CatalogFile::parse(valid);
		check(parsed.entries.size() == 2 && parsed.programs.size() == 2, "roundtrip preserves all entries/programs");
		check(parsed.entries[0].note == "Speichern unter" && parsed.entries[0].enabled, "note and approval preserved");
		check(!parsed.entries[1].enabled, "disabled approval preserved");
		check(parsed.programs[0].executable == "c:/apps/cad.exe", "Windows mappings normalized");
		check(parsed.availablePrograms().count("web") == 1, "disabled program remains selectable");
		check(CatalogFile::parse(CatalogFile::serialize({})).entries.empty(), "empty catalog supported");
		rejected("{\"schema_version\":1,\"programs\":[],\"programs\":[],\"entries\":[]}", "duplicate JSON key rejected");
		rejected(valid + " {}", "trailing JSON rejected");
		rejected("{", "malformed JSON rejected");
		rejected(QByteArray(4 * 1024 * 1024 + 1, ' '), "oversized file rejected");
		auto root = Json::parse(valid.toStdString());
		auto invalid = root;
		invalid["schema_version"] = 2; rejected(QByteArray::fromStdString(invalid.dump()), "unknown schema version rejected");
		invalid = root; invalid["extra"] = true; rejected(QByteArray::fromStdString(invalid.dump()), "unknown root fields rejected");
		invalid = root; invalid["entries"].push_back(invalid["entries"][0]); rejected(QByteArray::fromStdString(invalid.dump()), "duplicate program combination rejected");
		invalid = root; invalid["programs"][1]["executable"] = "C:/APPS/CAD.EXE"; rejected(QByteArray::fromStdString(invalid.dump()), "ambiguous executable mapping rejected");
		invalid = root; invalid["programs"][0]["executable"] = "relative.exe"; rejected(QByteArray::fromStdString(invalid.dump()), "relative executable mapping rejected");
		invalid = root; invalid["entries"][0]["program"] = "missing"; rejected(QByteArray::fromStdString(invalid.dump()), "dangling program mapping rejected");
		invalid = root; invalid["entries"][0]["enabled"] = "true"; rejected(QByteArray::fromStdString(invalid.dump()), "nonboolean approval rejected");
		invalid = root; invalid["entries"][0]["modifiers"] = 1.5; rejected(QByteArray::fromStdString(invalid.dump()), "fractional modifier rejected");
		invalid = root; invalid["entries"][0]["modifiers"] = Control | AltGr; rejected(QByteArray::fromStdString(invalid.dump()), "ambiguous AltGr rejected");
		invalid = root; invalid["entries"][0]["keys"] = {83, 65}; rejected(QByteArray::fromStdString(invalid.dump()), "noncanonical key order rejected");
		invalid = root; invalid["entries"][0]["keys"] = {83, 83}; rejected(QByteArray::fromStdString(invalid.dump()), "duplicate key rejected");
		invalid = root; invalid["entries"][0]["keys"] = {0xa0}; rejected(QByteArray::fromStdString(invalid.dump()), "modifier in normal keys rejected");
		invalid = root; invalid["programs"][0]["id"] = "bad id"; rejected(QByteArray::fromStdString(invalid.dump()), "invalid program ID rejected");
		check(windows::parseShortcut("Strg + Umschalt + S") == Combination{Control | Shift, {83}}, "German shortcut parser");
		check(windows::parseShortcut("AltGr + Q") == Combination{AltGr, {81}}, "AltGr parser");
		check(windows::parseShortcut("Ctrl + F8") == Combination{Control, {119}}, "function key parser");
		check(windows::parseShortcut(windows::shortcutText({Control, {0xbb}})) == Combination{Control, {0xbb}}, "Plus label roundtrip");
		QTemporaryDir temp(QDir::currentPath() + "/keycue-catalog-XXXXXX");
		check(temp.isValid() && temp.path().startsWith(QDir::currentPath() + "/keycue-catalog-"), "owned temporary workspace created");
		const auto path = temp.filePath("catalog.json");
		CatalogFile::save(path, catalog);
		const auto original = read(path);
		check(CatalogFile::load(path).entries.size() == 2, "persisted catalog loads");
		const auto widePath = path.toStdWString();
		HANDLE heldFile = CreateFileW(widePath.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
		check(heldFile != INVALID_HANDLE_VALUE, "lock existing catalog against replacement");
		auto changed = catalog;
		changed.entries[0].note = "Changed";
		bool failed = false;
		try { CatalogFile::save(path, changed); } catch (const std::exception &) { failed = true; }
		check(failed, "atomic replacement failure reported");
		check(read(path) == original, "failed atomic replacement preserves old catalog byte-for-byte");
		CloseHandle(heldFile);
		CatalogFile::save(path, changed);
		check(CatalogFile::load(path).entries[0].note == "Changed", "atomic replacement succeeds after unlocking");
		std::cout << "PASS: " << checks << " catalog/schema/atomicity checks\n";
		return 0;
	} catch (const std::exception &exception) {
		std::cerr << "FAIL after " << checks << " checks: " << exception.what() << '\n';
		return 1;
	}
}
