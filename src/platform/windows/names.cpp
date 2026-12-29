// SPDX-License-Identifier: GPL-2.0-or-later
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "names.hpp"
#include <QRegularExpression>
#include <stdexcept>

namespace keycue::windows {
namespace {
QString keyName(unsigned key, HKL layout)
{
	if (key >= VK_F1 && key <= VK_F24)
		return "F" + QString::number(key - VK_F1 + 1);
	if (key >= VK_NUMPAD0 && key <= VK_NUMPAD9)
		return "Num" + QString::number(key - VK_NUMPAD0);
	switch (key) {
	case VK_SPACE: return "Leertaste";
	case VK_RETURN: return "Enter";
	case VK_TAB: return "Tab";
	case VK_ESCAPE: return "Esc";
	case VK_BACK: return "Rücktaste";
	case VK_DELETE: return "Entf";
	case VK_INSERT: return "Einfg";
	case VK_HOME: return "Pos1";
	case VK_END: return "Ende";
	case VK_PRIOR: return "BildAuf";
	case VK_NEXT: return "BildAb";
	case VK_LEFT: return "Links";
	case VK_RIGHT: return "Rechts";
	case VK_UP: return "Oben";
	case VK_DOWN: return "Unten";
	case VK_ADD: return "NumPlus";
	case VK_SUBTRACT: return "NumMinus";
	case VK_MULTIPLY: return "NumMal";
	case VK_DIVIDE: return "NumGeteilt";
	case VK_DECIMAL: return "NumKomma";
	case VK_OEM_PLUS: return "Plus";
	default: break;
	}
	const auto value = MapVirtualKeyExW(key, MAPVK_VK_TO_CHAR, layout) & 0xffff;
	if (value >= 32 && value != 127) {
		const QString character(QChar(static_cast<char16_t>(value)));
		return value < 128 ? character.toUpper() : character;
	}
	return "VK" + QString::number(key);
}
} // namespace

QStringList keyNames(const Combination &combination)
{
	QStringList result;
	if (combination.modifiers & Control) result << "Strg";
	if (combination.modifiers & Shift) result << "Umschalt";
	if (combination.modifiers & Alt) result << "Alt";
	if (combination.modifiers & Super) result << "Win";
	if (combination.modifiers & AltGr) result << "AltGr";
	const auto thread = GetWindowThreadProcessId(GetForegroundWindow(), nullptr);
	const auto layout = GetKeyboardLayout(thread);
	for (auto key : combination.keys)
		result << keyName(key, layout);
	return result;
}

QString shortcutText(const Combination &combination) { return keyNames(combination).join(" + "); }

Combination parseShortcut(const QString &text)
{
	Combination result;
	const auto parts = text.split('+');
	for (const auto &part : parts) {
		const auto raw = part.trimmed();
		const auto key = raw.toUpper();
		if (key == "STRG" || key == "CTRL") { result.modifiers |= Control; continue; }
		if (key == "UMSCHALT" || key == "SHIFT") { result.modifiers |= Shift; continue; }
		if (key == "ALT") { result.modifiers |= Alt; continue; }
		if (key == "WIN") { result.modifiers |= Super; continue; }
		if (key == "ALTGR") { result.modifiers |= AltGr; continue; }
		unsigned vk = 0;
		const auto function = QRegularExpression("^F([1-9]|1[0-9]|2[0-4])$").match(key);
		if (function.hasMatch()) vk = VK_F1 + function.captured(1).toUInt() - 1;
		else if (QRegularExpression("^NUM[0-9]$").match(key).hasMatch()) vk = VK_NUMPAD0 + key.right(1).toUInt();
		else if (key == "LEERTASTE" || key == "SPACE") vk = VK_SPACE;
		else if (key == "ENTER") vk = VK_RETURN;
		else if (key == "TAB") vk = VK_TAB;
		else if (key == "ESC") vk = VK_ESCAPE;
		else if (key == "RÜCKTASTE" || key == "BACKSPACE") vk = VK_BACK;
		else if (key == "ENTF" || key == "DELETE") vk = VK_DELETE;
		else if (key == "EINFG" || key == "INSERT") vk = VK_INSERT;
		else if (key == "POS1" || key == "HOME") vk = VK_HOME;
		else if (key == "ENDE" || key == "END") vk = VK_END;
		else if (key == "BILDAUF") vk = VK_PRIOR;
		else if (key == "BILDAB") vk = VK_NEXT;
		else if (key == "LINKS") vk = VK_LEFT;
		else if (key == "RECHTS") vk = VK_RIGHT;
		else if (key == "OBEN") vk = VK_UP;
		else if (key == "UNTEN") vk = VK_DOWN;
		else if (key == "NUMPLUS") vk = VK_ADD;
		else if (key == "NUMMINUS") vk = VK_SUBTRACT;
		else if (key == "NUMMAL") vk = VK_MULTIPLY;
		else if (key == "NUMGETEILT") vk = VK_DIVIDE;
		else if (key == "NUMKOMMA") vk = VK_DECIMAL;
		else if (key == "PLUS") vk = VK_OEM_PLUS;
		else if (key.startsWith("VK")) vk = key.mid(2).toUInt();
		else if (raw.size() == 1) {
			const auto scan = VkKeyScanExW(static_cast<WCHAR>(raw[0].unicode()), GetKeyboardLayout(0));
			if (scan != -1) vk = static_cast<unsigned>(scan) & 0xff;
		}
		if (vk == 0 || vk > 254 || Recognizer::modifier(static_cast<std::uint16_t>(vk)))
			throw std::runtime_error("Unbekannte Taste. Beispiel: Strg + Umschalt + S; Plus-Taste als Plus eingeben.");
		result.keys.push_back(static_cast<std::uint16_t>(vk));
	}
	result.canonicalize();
	if (!result.valid())
		throw std::runtime_error("Eine Kombination braucht mindestens eine normale Taste.");
	return result;
}
} // namespace keycue::windows
