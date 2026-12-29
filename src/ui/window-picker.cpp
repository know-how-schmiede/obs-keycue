// SPDX-License-Identifier: GPL-2.0-or-later
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "window-picker.hpp"
#include "branding.hpp"
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QFileInfo>
#include <QLabel>
#include <QPushButton>
#include <QUuid>
#include <QVBoxLayout>
#include <algorithm>
#include <vector>

namespace keycue {
namespace {
struct WindowChoice { QString title, executable; };
BOOL CALLBACK enumerate(HWND window, LPARAM data)
{
	if (!IsWindowVisible(window) || GetWindow(window, GW_OWNER)) return TRUE;
	const auto length = GetWindowTextLengthW(window);
	if (length <= 0) return TRUE;
	DWORD id = 0;
	GetWindowThreadProcessId(window, &id);
	if (!id || id == GetCurrentProcessId()) return TRUE;
	auto process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, id);
	if (!process) return TRUE;
	std::wstring path(32768, L'\0'); DWORD size = static_cast<DWORD>(path.size());
	const bool success = QueryFullProcessImageNameW(process, 0, path.data(), &size) != FALSE;
	CloseHandle(process);
	if (!success) return TRUE;
	path.resize(size);
	std::wstring title(static_cast<std::size_t>(length) + 1, L'\0');
	const auto actual = GetWindowTextW(window, title.data(), length + 1);
	if (!actual) return TRUE;
	title.resize(actual);
	const auto executable = QDir::fromNativeSeparators(QString::fromStdWString(path)).toLower();
	if (executable.endsWith(".exe"))
		reinterpret_cast<std::vector<WindowChoice> *>(data)->push_back({QString::fromStdWString(title), executable});
	return TRUE;
}
}
std::optional<Program> chooseOpenWindow(QWidget *parent)
{
	std::vector<WindowChoice> windows;
	EnumWindows(enumerate, reinterpret_cast<LPARAM>(&windows));
	std::sort(windows.begin(), windows.end(), [](const auto &a, const auto &b) { return a.title < b.title; });
	QDialog dialog(parent); dialog.setWindowTitle("KeyCue – offenes Programm wählen");
	applyBranding(&dialog);
	dialog.resize(680, 180);
	auto *layout = new QVBoxLayout(&dialog);
	layout->addWidget(createBrandHeader(&dialog, true));
	auto *help = new QLabel("Das Fenster bestimmt die EXE-Zuordnung. Fenstertitel werden nicht gespeichert.", &dialog);
	help->setWordWrap(true); layout->addWidget(help);
	auto *combo = new QComboBox(&dialog); layout->addWidget(combo);
	for (const auto &window : windows) combo->addItem(window.title + " — " + QFileInfo(window.executable).fileName(), window.executable);
	auto *path = new QLabel(&dialog); path->setTextFormat(Qt::PlainText); path->setWordWrap(true); layout->addWidget(path);
	QObject::connect(combo, &QComboBox::currentIndexChanged, &dialog, [=] { path->setText(combo->currentData().toString()); });
	path->setText(combo->currentData().toString());
	auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
	buttons->button(QDialogButtonBox::Ok)->setEnabled(!windows.empty()); layout->addWidget(buttons);
	QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
	QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
	if (dialog.exec() != QDialog::Accepted) return std::nullopt;
	const auto executable = combo->currentData().toString();
	return Program{QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString(),
		QFileInfo(executable).completeBaseName().toUtf8().toStdString(), executable.toUtf8().toStdString()};
}
} // namespace keycue
