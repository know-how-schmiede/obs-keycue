// SPDX-License-Identifier: GPL-2.0-or-later
#include "catalog-dock.hpp"
#include "branding.hpp"
#include "platform/windows/names.hpp"
#include "storage/catalog.hpp"
#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFile>
#include <QFormLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSignalBlocker>
#include <QTableWidget>
#include <QTimer>
#include <QUuid>
#include <QVBoxLayout>
#include <algorithm>
#include <stdexcept>

namespace keycue {
namespace {
QString qs(const std::string &text) { return QString::fromUtf8(text.c_str()); }
std::string ss(const QString &text) { return text.toUtf8().toStdString(); }
QPushButton *button(const QString &label, const char *name, QWidget *parent)
{
	auto *result = new QPushButton(label, parent);
	result->setObjectName(name);
	return result;
}
QString caption(const Program &program) { return qs(program.name); }
void fillPrograms(QComboBox *combo, const Catalog &catalog, const QString &empty, const QString &selected)
{
	QSignalBlocker blocker(combo);
	combo->clear();
	if (!empty.isEmpty()) combo->addItem(empty, "");
	for (const auto &program : catalog.programs) {
		combo->addItem(caption(program), qs(program.id));
		combo->setItemData(combo->count() - 1, qs(program.executable), Qt::ToolTipRole);
	}
	const auto index = combo->findData(selected);
	combo->setCurrentIndex(index >= 0 ? index : 0);
}
} // namespace

CatalogDock::CatalogDock(CatalogActions actions, const QString &version, QWidget *parent)
	: QWidget(parent), actions_(std::move(actions))
{
	setWindowTitle("KeyCue OBS - Version " + version);
	applyBranding(this);
	setObjectName("keycueCatalogDock");
	setMinimumSize(420, 350);
	auto *layout = new QVBoxLayout(this);
	layout->addWidget(createBrandHeader(this));
	auto *filterRow = new QHBoxLayout;
	filterRow->addWidget(new QLabel("Programmfilter:", this));
	filter_ = new QComboBox(this); filter_->setObjectName("catalogFilter");
	filterRow->addWidget(filter_, 1);
	layout->addLayout(filterRow);
	table_ = new QTableWidget(0, 5, this); table_->setObjectName("catalogTable");
	table_->setHorizontalHeaderLabels({"Programm", "Tastenkürzel", "Bemerkung", "Freigabe", "Anzahl im Lernlauf"});
	table_->setSelectionBehavior(QAbstractItemView::SelectRows);
	table_->setSelectionMode(QAbstractItemView::ExtendedSelection);
	table_->setSortingEnabled(true);
	table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
	table_->horizontalHeader()->setStretchLastSection(true);
	table_->setColumnWidth(0, 110); table_->setColumnWidth(1, 150); table_->setColumnWidth(2, 240);
	layout->addWidget(table_, 1);
	auto *programRow = new QHBoxLayout;
	auto *addProgram = button("Programm hinzufügen", "addProgramButton", this);
	auto *editProgram = button("Programm / EXE ändern", "editProgramButton", this);
	programRow->addWidget(addProgram); programRow->addWidget(editProgram); layout->addLayout(programRow);
	auto *entryRow = new QHBoxLayout;
	auto *addEntry = button("Eintrag hinzufügen", "addEntryButton", this);
	auto *editEntry = button("Bearbeiten", "editEntryButton", this);
	auto *remove = button("Löschen", "deleteEntryButton", this);
	auto *preview = button("Vorschau", "previewEntryButton", this);
	for (auto *item : {addEntry, editEntry, remove, preview}) entryRow->addWidget(item);
	layout->addLayout(entryRow);
	auto *files = new QHBoxLayout;
	auto *import = button("JSON importieren", "importCatalogButton", this);
	auto *exportFile = button("JSON exportieren", "exportCatalogButton", this);
	files->addWidget(import); files->addWidget(exportFile); layout->addLayout(files);
	editing_ = {addProgram, editProgram, addEntry, editEntry, remove, preview, exportFile};
	auto *learningRow = new QHBoxLayout;
	target_ = new QComboBox(this); target_->setObjectName("learningTarget");
	chooseTarget_ = button("Offenes Fenster als Lernziel", "chooseLearningTargetButton", this);
	learningRow->addWidget(target_, 1); learningRow->addWidget(chooseTarget_); layout->addLayout(learningRow);
	auto *learningButtons = new QHBoxLayout;
	start_ = button("Lernlauf starten", "startLearningButton", this);
	accept_ = button("Beenden und übernehmen", "acceptLearningButton", this);
	discard_ = button("Lernlauf verwerfen", "discardLearningButton", this);
	for (auto *item : {start_, accept_, discard_}) learningButtons->addWidget(item);
	layout->addLayout(learningButtons);
	learningStatus_ = new QLabel(this); learningStatus_->setObjectName("learningStatus");
	learningStatus_->setTextFormat(Qt::PlainText);
	learningStatus_->setWordWrap(true); layout->addWidget(learningStatus_);
	status_ = new QLabel(this); status_->setObjectName("catalogStatus"); status_->setWordWrap(true);
	status_->setTextFormat(Qt::PlainText);
	status_->setTextInteractionFlags(Qt::TextSelectableByMouse); layout->addWidget(status_);
	connect(filter_, &QComboBox::currentIndexChanged, this, [this] { refresh(true); });
	connect(target_, &QComboBox::currentIndexChanged, this, [this] { refresh(true); });
	connect(table_, &QTableWidget::cellChanged, this, [this](int row, int column) { cellChanged(row, column); });
	connect(addProgram, &QPushButton::clicked, this, [this] { programDialog(false); });
	connect(editProgram, &QPushButton::clicked, this, [this] { programDialog(true); });
	connect(addEntry, &QPushButton::clicked, this, [this] { entryDialog(false); });
	connect(editEntry, &QPushButton::clicked, this, [this] { entryDialog(true); });
	connect(remove, &QPushButton::clicked, this, [this] { removeEntries(); });
	connect(preview, &QPushButton::clicked, this, [this] { run([&] { const auto item = selectedEntry(); if (!item) throw std::runtime_error("Bitte einen Eintrag auswählen."); actions_.preview(*item); }); });
	connect(import, &QPushButton::clicked, this, [this] { importCatalog(); });
	connect(exportFile, &QPushButton::clicked, this, [this] { exportCatalog(); });
	connect(chooseTarget_, &QPushButton::clicked, this, [this] { chooseLearningTarget(); });
	connect(start_, &QPushButton::clicked, this, [this] { startLearning(); });
	connect(accept_, &QPushButton::clicked, this, [this] { run([&] { actions_.finishLearning(true); report("Lernlauf übernommen. Neue Einträge bleiben deaktiviert."); }); });
	connect(discard_, &QPushButton::clicked, this, [this] { run([&] { actions_.finishLearning(false); report("Lernlauf verworfen; Katalog unverändert."); }); });
	auto *timer = new QTimer(this); timer->setInterval(100); timer->setObjectName("catalogRefreshTimer");
	connect(timer, &QTimer::timeout, this, [this] { refresh(); }); timer->start();
	refresh(true);
}

void CatalogDock::shutdown()
{
	stopped_ = true;
	for (auto *timer : findChildren<QTimer *>()) timer->stop();
}
void CatalogDock::report(const QString &message, bool error)
{
	status_->setStyleSheet(error ? "color: #e26060;" : "");
	status_->setText(message);
}
void CatalogDock::run(const std::function<void()> &action)
{
	try { action(); } catch (const std::exception &exception) { report(QString::fromUtf8(exception.what()), true); }
	refresh(true);
}
std::optional<Entry> CatalogDock::selectedEntry() const
{
	const auto rows = table_->selectionModel()->selectedRows();
	if (rows.empty()) return std::nullopt;
	const auto identity = table_->item(rows[0].row(), 0)->data(Qt::UserRole).toString();
	for (const auto &entry : actions_.view().catalog.entries)
		if (qs(entryIdentity(entry)) == identity) return entry;
	return std::nullopt;
}
void CatalogDock::refresh(bool force)
{
	if (stopped_) return;
	const auto revision = actions_.revision();
	if (!force && revision == revision_) return;
	revision_ = revision;
	const auto view = actions_.view();
	const auto selected = selectedEntry();
	const auto selectedIdentity = selected ? qs(entryIdentity(*selected)) : QString{};
	const auto oldFilter = filter_->currentData().toString();
	const auto oldTarget = target_->currentData().toString();
	fillPrograms(filter_, view.catalog, "Alle Programme", oldFilter);
	fillPrograms(target_, view.catalog, "Lernziel wählen ...", oldTarget);
	if (pendingTarget_ && !view.catalog.program(pendingTarget_->id)) {
		QSignalBlocker blocker(target_);
		target_->addItem(qs(pendingTarget_->name) + " (neu)", qs(pendingTarget_->id));
		if (oldTarget == qs(pendingTarget_->id)) target_->setCurrentIndex(target_->count() - 1);
	}
	QSignalBlocker blocker(table_);
	table_->setSortingEnabled(false); table_->setRowCount(0);
	for (const auto &entry : view.catalog.entries) {
		if (!filter_->currentData().toString().isEmpty() && qs(entry.program) != filter_->currentData().toString()) continue;
		const auto *program = view.catalog.program(entry.program);
		if (!program) continue;
		const int row = table_->rowCount(); table_->insertRow(row);
		auto *name = new QTableWidgetItem(qs(program->name)); name->setData(Qt::UserRole, qs(entryIdentity(entry)));
		name->setToolTip(qs(program->executable)); name->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
		table_->setItem(row, 0, name);
		auto *shortcut = new QTableWidgetItem(windows::shortcutText(entry.combination));
		shortcut->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable); table_->setItem(row, 1, shortcut);
		table_->setItem(row, 2, new QTableWidgetItem(qs(entry.note)));
		auto *approval = new QTableWidgetItem(entry.enabled ? "Ja" : "Nein");
		approval->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | (view.learning ? Qt::NoItemFlags : Qt::ItemIsUserCheckable));
		approval->setCheckState(entry.enabled ? Qt::Checked : Qt::Unchecked); table_->setItem(row, 3, approval);
		auto *count = new QTableWidgetItem;
		const auto found = view.counts.find(entryIdentity(entry));
		count->setData(Qt::DisplayRole, found == view.counts.end() ? 0u : found->second);
		count->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable); table_->setItem(row, 4, count);
		if (qs(entryIdentity(entry)) == selectedIdentity) table_->selectRow(row);
	}
	table_->setSortingEnabled(true);
	const bool editable = !view.learning && view.error.isEmpty();
	for (auto *item : editing_) item->setEnabled(editable);
	table_->setEditTriggers(editable ? (QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed) : QAbstractItemView::NoEditTriggers);
	table_->setEnabled(true);
	findChild<QPushButton *>("importCatalogButton")->setEnabled(!view.learning);
	start_->setEnabled(editable && !target_->currentData().toString().isEmpty());
	accept_->setEnabled(view.learning); discard_->setEnabled(view.learning);
	chooseTarget_->setEnabled(!view.learning); target_->setEnabled(!view.learning);
	const auto *learningProgram = view.catalog.program(view.target);
	learningStatus_->setText(view.learning ? "LERNLAUF AKTIV: " + (learningProgram ? qs(learningProgram->name) : QString{}) + " – keine Einblendungen."
		: "Lernlauf beendet. Neue Einträge bitte bewusst freigeben.");
	if (!view.error.isEmpty()) report("Katalog nicht geladen; Originaldatei bleibt erhalten: " + view.error, true);
	const auto available = view.catalog.availablePrograms();
	if (available != options_) { options_ = available; if (actions_.refreshSources) actions_.refreshSources(); }
}

void CatalogDock::programDialog(bool edit)
{
	run([&] {
		auto catalog = actions_.view().catalog;
		std::optional<Program> existing;
		if (edit) {
			const auto entry = selectedEntry();
			const auto id = entry ? entry->program : ss(filter_->currentData().toString());
			const auto *program = catalog.program(id);
			if (!program) throw std::runtime_error("Bitte einen Eintrag oder Programmfilter auswählen.");
			existing = *program;
		}
		QDialog dialog(this); dialog.setWindowTitle(edit ? "Programm und EXE ändern" : "Programm hinzufügen");
		applyBranding(&dialog);
		dialog.setMinimumWidth(560);
		auto *layout = new QVBoxLayout(&dialog); auto *form = new QFormLayout;
		layout->addWidget(createBrandHeader(&dialog, true));
		auto *name = new QLineEdit(existing ? qs(existing->name) : QString{}, &dialog); name->setObjectName("programName");
		auto *path = new QLineEdit(existing ? qs(existing->executable) : QString{}, &dialog); path->setObjectName("programExecutable");
		form->addRow("Anzeigename:", name); form->addRow("Ausführbare Datei:", path); layout->addLayout(form);
		auto *pick = button("Offenes Fenster wählen", "pickProgramWindowButton", &dialog); layout->addWidget(pick);
		auto *error = new QLabel(&dialog); error->setTextFormat(Qt::PlainText); error->setWordWrap(true); layout->addWidget(error);
		auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog); layout->addWidget(buttons);
		connect(pick, &QPushButton::clicked, &dialog, [&] { const auto choice = actions_.chooseWindow(&dialog); if (choice) { path->setText(qs(choice->executable)); if (name->text().isEmpty()) name->setText(qs(choice->name)); } });
		connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
		connect(buttons, &QDialogButtonBox::accepted, &dialog, [&] {
			try {
				auto candidate = catalog;
				Program value{existing ? existing->id : QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString(), ss(name->text().trimmed()), ss(path->text().trimmed())};
				if (existing) { for (auto &item : candidate.programs) if (item.id == existing->id) item = value; }
				else candidate.programs.push_back(value);
				candidate = CatalogFile::parse(CatalogFile::serialize(candidate));
				actions_.save(candidate); dialog.accept();
			} catch (const std::exception &exception) { error->setText(QString::fromUtf8(exception.what())); }
		});
		if (dialog.exec() == QDialog::Accepted) report("Programm gespeichert. Einträge bleiben der stabilen Programm-ID zugeordnet.");
	});
}

void CatalogDock::entryDialog(bool edit)
{
	run([&] {
		const auto catalog = actions_.view().catalog;
		if (catalog.programs.empty()) throw std::runtime_error("Zuerst ein Programm hinzufügen oder ein Fenster als Lernziel wählen.");
		const auto old = edit ? selectedEntry() : std::optional<Entry>{};
		if (edit && !old) throw std::runtime_error("Bitte einen Eintrag auswählen.");
		QDialog dialog(this); dialog.setWindowTitle(edit ? "Katalogeintrag bearbeiten" : "Katalogeintrag hinzufügen");
		applyBranding(&dialog);
		dialog.setMinimumWidth(560);
		auto *layout = new QVBoxLayout(&dialog); auto *form = new QFormLayout;
		layout->addWidget(createBrandHeader(&dialog, true));
		auto *program = new QComboBox(&dialog); program->setObjectName("entryProgram");
		fillPrograms(program, catalog, {}, old ? qs(old->program) : filter_->currentData().toString());
		auto *shortcut = new QLineEdit(old ? windows::shortcutText(old->combination) : QString{}, &dialog); shortcut->setObjectName("entryShortcut");
		shortcut->setPlaceholderText("Strg + Umschalt + S");
		auto *note = new QLineEdit(old ? qs(old->note) : QString{}, &dialog); note->setObjectName("entryNote");
		auto *enabled = new QCheckBox("Für das Overlay freigeben", &dialog); enabled->setObjectName("entryEnabled"); enabled->setChecked(old && old->enabled);
		form->addRow("Programm:", program); form->addRow("Tastenkürzel:", shortcut); form->addRow("Bemerkung:", note); form->addRow(enabled); layout->addLayout(form);
		auto *error = new QLabel(&dialog); error->setTextFormat(Qt::PlainText); error->setWordWrap(true); layout->addWidget(error);
		auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog); layout->addWidget(buttons);
		connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
		connect(buttons, &QDialogButtonBox::accepted, &dialog, [&] {
			try {
				auto candidate = catalog;
				if (old) candidate.entries.erase(std::remove_if(candidate.entries.begin(), candidate.entries.end(), [&](const Entry &item) { return entryIdentity(item) == entryIdentity(*old); }), candidate.entries.end());
				candidate.entries.push_back({ss(program->currentData().toString()), windows::parseShortcut(shortcut->text()), ss(note->text()), enabled->isChecked()});
				CatalogFile::serialize(candidate); actions_.save(candidate); dialog.accept();
			} catch (const std::exception &exception) { error->setText(QString::fromUtf8(exception.what())); }
		});
		if (dialog.exec() == QDialog::Accepted) report("Katalogeintrag gespeichert.");
	});
}
void CatalogDock::removeEntries()
{
	run([&] {
		std::set<std::string> selected;
		for (const auto &row : table_->selectionModel()->selectedRows()) selected.insert(ss(table_->item(row.row(), 0)->data(Qt::UserRole).toString()));
		if (selected.empty()) throw std::runtime_error("Bitte mindestens einen Eintrag auswählen.");
		auto candidate = actions_.view().catalog;
		candidate.entries.erase(std::remove_if(candidate.entries.begin(), candidate.entries.end(), [&](const Entry &entry) { return selected.count(entryIdentity(entry)) > 0; }), candidate.entries.end());
		actions_.save(candidate); report("Ausgewählte Einträge gelöscht.");
	});
}
void CatalogDock::cellChanged(int row, int column)
{
	if (column != 2 && column != 3) return;
	run([&] {
		auto candidate = actions_.view().catalog;
		const auto identity = ss(table_->item(row, 0)->data(Qt::UserRole).toString());
		for (auto &entry : candidate.entries) if (entryIdentity(entry) == identity) {
			if (column == 2) entry.note = ss(table_->item(row, 2)->text());
			else entry.enabled = table_->item(row, 3)->checkState() == Qt::Checked;
		}
		actions_.save(candidate); report("Änderung gespeichert.");
	});
}
void CatalogDock::chooseLearningTarget()
{
	run([&] {
		const auto choice = actions_.chooseWindow(this);
		if (!choice) return;
		for (const auto &program : actions_.view().catalog.programs) if (program.executable == choice->executable) {
			target_->setCurrentIndex(target_->findData(qs(program.id))); return;
		}
		pendingTarget_ = *choice;
		{ QSignalBlocker blocker(target_); target_->addItem(qs(choice->name) + " (neu)", qs(choice->id)); target_->setCurrentIndex(target_->count() - 1); }
	});
}
void CatalogDock::startLearning()
{
	run([&] {
		const auto catalog = actions_.view().catalog;
		const auto id = ss(target_->currentData().toString());
		if (const auto *program = catalog.program(id)) actions_.startLearning(*program);
		else if (pendingTarget_ && pendingTarget_->id == id) actions_.startLearning(*pendingTarget_);
		else throw std::runtime_error("Bitte ein Lernziel wählen.");
		report("Lernlauf aktiv. Zum Zielprogramm wechseln und die gewünschten Kürzel ausführen.");
	});
}
void CatalogDock::importCatalog()
{
	run([&] {
		const auto path = actions_.chooseImport(this);
		if (path.isEmpty()) return;
		QFile file(path);
		if (!file.open(QIODevice::ReadOnly)) throw std::runtime_error(file.errorString().toStdString());
		if (file.size() > 4 * 1024 * 1024) throw std::runtime_error("Katalogdatei ist zu gross.");
		const auto candidate = CatalogFile::parse(file.readAll());
		actions_.save(candidate); report("Katalog vollständig geprüft und importiert.");
	});
}
void CatalogDock::exportCatalog()
{
	run([&] {
		const auto path = actions_.chooseExport(this);
		if (path.isEmpty()) return;
		CatalogFile::save(path, actions_.view().catalog); report("Katalog exportiert.");
	});
}
} // namespace keycue
