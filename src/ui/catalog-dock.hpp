// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include "core/keycue.hpp"
#include <QWidget>
#include <QString>
#include <functional>
#include <map>
#include <optional>

class QComboBox;
class QLabel;
class QTableWidget;
class QPushButton;
namespace keycue {
inline std::string entryIdentity(const Entry &entry) { return entry.program + '\t' + entry.combination.id(); }
struct CatalogView {
	Catalog catalog;
	bool learning = false;
	std::string target;
	std::map<std::string, unsigned> counts;
	QString error;
};
struct CatalogActions {
	std::function<std::uint64_t()> revision;
	std::function<CatalogView()> view;
	std::function<void(const Catalog &)> save;
	std::function<void(const Program &)> startLearning;
	std::function<void(bool)> finishLearning;
	std::function<void(const Entry &)> preview;
	std::function<void()> refreshSources;
	std::function<std::optional<Program>(QWidget *)> chooseWindow;
	std::function<QString(QWidget *)> chooseImport;
	std::function<QString(QWidget *)> chooseExport;
};
class CatalogDock : public QWidget {
public:
	CatalogDock(CatalogActions actions, const QString &version, QWidget *parent = nullptr);
	QSize sizeHint() const override { return {960, 600}; }
	void refresh(bool force = false);
	void shutdown();
private:
	void report(const QString &message, bool error = false);
	void run(const std::function<void()> &action);
	std::optional<Entry> selectedEntry() const;
	void programDialog(bool edit);
	void entryDialog(bool edit);
	void removeEntries();
	void cellChanged(int row, int column);
	void startLearning();
	void chooseLearningTarget();
	void importCatalog();
	void exportCatalog();
	CatalogActions actions_;
	QComboBox *filter_;
	QComboBox *target_;
	QLabel *status_;
	QLabel *learningStatus_;
	QTableWidget *table_;
	std::vector<QPushButton *> editing_;
	QPushButton *start_;
	QPushButton *accept_;
	QPushButton *discard_;
	QPushButton *chooseTarget_;
	std::optional<Program> pendingTarget_;
	std::uint64_t revision_ = ~std::uint64_t(0);
	std::set<std::string> options_;
	bool stopped_ = false;
};
} // namespace keycue
