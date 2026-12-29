// SPDX-License-Identifier: GPL-2.0-or-later
#include "ui/catalog-dock.hpp"
#include "storage/catalog.hpp"
#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QTimer>
#include <iostream>
#include <stdexcept>
using namespace keycue;
int checks = 0;
void check(bool value, const char *description) { if (!value) throw std::runtime_error(description); ++checks; }
template<class T> T *child(QWidget &widget, const char *name) {
	auto *result = widget.findChild<T *>(name); if (!result) throw std::runtime_error(name); return result;
}
void click(QWidget &widget, const char *name) { child<QPushButton>(widget, name)->click(); }
void modal(const std::function<void(QDialog &)> &action) {
	QTimer::singleShot(0, [=] { auto *dialog = qobject_cast<QDialog *>(QApplication::activeModalWidget());
		if (!dialog) throw std::runtime_error("Expected modal dialog"); action(*dialog); });
}
void accept(QDialog &dialog) { dialog.findChild<QDialogButtonBox *>()->button(QDialogButtonBox::Ok)->click(); }
int main(int argc, char **argv) {
	QApplication app(argc, argv);
	try {
		QTemporaryDir temporary(QDir::currentPath() + "/keycue-ui-XXXXXX"); check(temporary.isValid(), "temporary directory");
		CatalogView state; state.catalog.programs = {{"cad", "SolidCraft", "c:/apps/cad.exe"}, {"web", "Firefox", "c:/apps/firefox.exe"}};
		state.catalog.entries = {{"cad", {3, {119}}, "CAD note", true}, {"web", {3, {119}}, "Web note", false}};
		std::uint64_t revision = 0; int saves = 0, refreshes = 0, previews = 0; bool rejectSave = false, finishAccepted = false;
		const auto importPath = temporary.filePath("import.json"), exportPath = temporary.filePath("export.json");
		CatalogActions actions;
		actions.revision = [&] { return revision; }; actions.view = [&] { return state; };
		actions.save = [&](const Catalog &catalog) { if (rejectSave) throw std::runtime_error("Simulated atomic save failure");
			state.catalog = CatalogFile::parse(CatalogFile::serialize(catalog)); ++revision; ++saves; };
		actions.startLearning = [&](const Program &program) { state.learning = true; state.target = program.id; ++revision; };
		actions.finishLearning = [&](bool value) { finishAccepted = value; state.learning = false; ++revision; };
		actions.preview = [&](const Entry &) { ++previews; }; actions.refreshSources = [&] { ++refreshes; };
		actions.chooseWindow = [](QWidget *) { return std::optional<Program>{{"new", "New app", "c:/apps/new.exe"}}; };
		actions.chooseImport = [&](QWidget *) { return importPath; }; actions.chooseExport = [&](QWidget *) { return exportPath; };
		CatalogDock dock(actions, "9.8.7"); dock.resize(960, 600); dock.show(); app.processEvents();
		auto *table = child<QTableWidget>(dock, "catalogTable"); auto *filter = child<QComboBox>(dock, "catalogFilter");
		check(dock.windowTitle().contains("9.8.7"), "central version in title");
		check(!dock.windowIcon().isNull() && dock.findChild<QLabel *>("keycueBrandLogo"), "dock logo and window icon present");
		check(child<QLabel>(dock, "keycueBrandLink")->text().contains("https://know-how-schmiede.de/"), "dock brand reference present");
		check(table->rowCount() == 2 && table->columnCount() == 5, "catalog rows and columns"); check(refreshes == 1, "initial options refresh");
		filter->setCurrentIndex(filter->findData("cad")); check(table->rowCount() == 1, "program filtering");
		table->item(0, 2)->setText("Edited CAD note"); check(state.catalog.entries[0].note == "Edited CAD note", "inline note");
		table->item(0, 3)->setCheckState(Qt::Unchecked); check(!state.catalog.entries[0].enabled, "inline approval");
		rejectSave = true; table->item(0, 2)->setText("Must not persist");
		check(state.catalog.entries[0].note == "Edited CAD note", "failed save preserves catalog");
		check(table->item(0, 2)->text() == "Edited CAD note", "failed save restores cell"); rejectSave = false;
		modal([&](QDialog &dialog) { child<QLineEdit>(dialog, "entryShortcut")->setText("Strg + Umschalt + F9");
			check(!dialog.windowIcon().isNull() && dialog.findChild<QLabel *>("keycueBrandLink"), "entry dialog branded");
			child<QLineEdit>(dialog, "entryNote")->setText("New manual note"); accept(dialog); }); click(dock, "addEntryButton");
		check(state.catalog.entries.size() == 3 && !state.catalog.entries.back().enabled, "new manual entry disabled");
		const int beforeDuplicate = saves;
		modal([&](QDialog &dialog) { child<QLineEdit>(dialog, "entryShortcut")->setText("Strg + Umschalt + F9"); accept(dialog);
			check(dialog.isVisible(), "duplicate keeps editor open"); dialog.reject(); }); click(dock, "addEntryButton");
		check(saves == beforeDuplicate, "duplicate rejected before save");
		table->sortItems(2, Qt::DescendingOrder); table->selectRow(0);
		const auto identity = table->item(0, 0)->data(Qt::UserRole).toString().toStdString(); table->item(0, 2)->setText("Sorted identity edit");
		bool correct = false; for (const auto &entry : state.catalog.entries) if (entryIdentity(entry) == identity) correct = entry.note == "Sorted identity edit";
		check(correct, "sort retains edit identity"); table->selectRow(0); click(dock, "previewEntryButton"); check(previews == 1, "selected preview");
		modal([&](QDialog &dialog) { child<QLineEdit>(dialog, "programName")->setText("Renamed CAD");
			check(!dialog.windowIcon().isNull() && dialog.findChild<QLabel *>("keycueBrandLink"), "program dialog branded");
			child<QLineEdit>(dialog, "programExecutable")->setText("C:\\New\\Cad.exe"); accept(dialog); }); click(dock, "editProgramButton");
		check(state.catalog.programs[0].id == "cad" && state.catalog.programs[0].executable == "c:/new/cad.exe", "reassign preserves stable ID");
		click(dock, "exportCatalogButton"); check(CatalogFile::load(exportPath).entries.size() == 3, "export roundtrip");
		const auto original = CatalogFile::serialize(state.catalog);
		{ QFile file(importPath); check(file.open(QIODevice::WriteOnly), "write invalid import fixture"); file.write("{\"schema\":1,\"schema\":1}"); }
		click(dock, "importCatalogButton"); check(CatalogFile::serialize(state.catalog) == original, "bad import preserves catalog");
		Catalog imported = state.catalog; imported.entries[0].note = "Imported note"; CatalogFile::save(importPath, imported);
		click(dock, "importCatalogButton"); check(state.catalog.entries[0].note == "Imported note", "valid import published");
		click(dock, "chooseLearningTargetButton"); check(child<QComboBox>(dock, "learningTarget")->currentData().toString() == "new", "pending window target");
		check(state.catalog.programs.size() == 2, "target selection does not save"); click(dock, "startLearningButton");
		check(state.learning && state.target == "new", "learning target independent of filter");
		check(!child<QPushButton>(dock, "addEntryButton")->isEnabled(), "editing disabled during learning");
		check(!child<QPushButton>(dock, "importCatalogButton")->isEnabled(), "import disabled during learning");
		check(child<QLabel>(dock, "learningStatus")->text().contains("AKTIV"), "visible learning status");
		check(!(table->item(0, 3)->flags() & Qt::ItemIsUserCheckable), "learning approval immutable");
		state.counts[entryIdentity(state.catalog.entries[0])] = 12; ++revision; dock.refresh(); bool countVisible = false;
		for (int row = 0; row < table->rowCount(); ++row) if (table->item(row, 4)->data(Qt::DisplayRole).toUInt() == 12) countVisible = true;
		check(countVisible, "learning count refresh"); click(dock, "acceptLearningButton"); check(finishAccepted && !state.learning, "accept action");
		click(dock, "startLearningButton"); click(dock, "discardLearningButton"); check(!finishAccepted && !state.learning, "discard action");
		filter->setCurrentIndex(filter->findData("web")); table->selectRow(0); click(dock, "deleteEntryButton");
		check(state.catalog.availablePrograms().count("web") == 0 && state.catalog.program("web"), "last row removes source option"); check(refreshes >= 2, "options removal propagated");
		filter->setCurrentIndex(0); QImage image(dock.size(), QImage::Format_ARGB32); image.fill(Qt::transparent); dock.render(&image);
		if (argc > 1) check(image.save(QString::fromLocal8Bit(argv[1])), "widget screenshot saved"); dock.shutdown();
		std::cout << "PASS: " << checks << " UI behavior checks\n"; return 0;
	} catch (const std::exception &exception) { std::cerr << "FAIL: " << exception.what() << '\n'; return 1; }
}
