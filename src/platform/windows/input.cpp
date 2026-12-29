// SPDX-License-Identifier: GPL-2.0-or-later
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "input.hpp"
#include <algorithm>
#include <chrono>
#include <future>
#include <utility>
#include <vector>

namespace keycue::windows {
namespace {
Input *hookOwner = nullptr; // One adapter per plugin, accessed on its message thread.

bool anyKeyboardKeyDown()
{
	for (int key = VK_BACK; key < 255; ++key)
		if (GetAsyncKeyState(key) & 0x8000)
			return true;
	return false;
}

std::uint16_t keyCode(USHORT vk, USHORT scan, bool extended)
{
	if (vk == VK_SHIFT)
		return static_cast<std::uint16_t>(MapVirtualKeyW(scan, MAPVK_VSC_TO_VK_EX));
	if (vk == VK_CONTROL)
		return extended ? VK_RCONTROL : VK_LCONTROL;
	if (vk == VK_MENU)
		return extended ? VK_RMENU : VK_LMENU;
	return vk;
}

LRESULT CALLBACK hookProc(int code, WPARAM message, LPARAM value)
{
	if (code == HC_ACTION && hookOwner && hookOwner->active()) {
		const auto *key = reinterpret_cast<const KBDLLHOOKSTRUCT *>(value);
		const bool down = message == WM_KEYDOWN || message == WM_SYSKEYDOWN;
		const bool up = message == WM_KEYUP || message == WM_SYSKEYUP;
		if (down || up)
			hookOwner->emitKey(keyCode(static_cast<USHORT>(key->vkCode),
						 static_cast<USHORT>(key->scanCode),
						 (key->flags & LLKHF_EXTENDED) != 0), down);
	}
	// Never swallow or alter input, including injected events used in test runs.
	return CallNextHookEx(nullptr, code, message, value);
}

bool keyboardRegistration(HWND &target)
{
	UINT count = 0;
	if (GetRegisteredRawInputDevices(nullptr, &count, sizeof(RAWINPUTDEVICE)) == UINT(-1))
		return false;
	std::vector<RAWINPUTDEVICE> devices(count);
	if (count && GetRegisteredRawInputDevices(devices.data(), &count, sizeof(RAWINPUTDEVICE)) == UINT(-1))
		return false;
	target = nullptr;
	for (UINT index = 0; index < count; ++index)
		if (devices[index].usUsagePage == 1 && devices[index].usUsage == 6) {
			target = devices[index].hwndTarget;
			return false; // Even a null target can represent somebody else's registration.
		}
	return true;
}

bool ownsKeyboard(HWND window)
{
	HWND target = nullptr;
	keyboardRegistration(target);
	return target == window;
}

LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM param, LPARAM value)
{
	auto *input = reinterpret_cast<Input *>(GetWindowLongPtrW(window, GWLP_USERDATA));
	if (message == WM_NCCREATE) {
		input = static_cast<Input *>(reinterpret_cast<CREATESTRUCTW *>(value)->lpCreateParams);
		SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(input));
	}
	if (message == WM_TIMER && input)
		input->checkFocus();
	if (message == WM_INPUT && input && input->active()) {
		RAWINPUT raw{};
		UINT bytes = sizeof(raw);
		if (GetRawInputData(reinterpret_cast<HRAWINPUT>(value), RID_INPUT, &raw, &bytes,
				    sizeof(RAWINPUTHEADER)) == bytes && raw.header.dwType == RIM_TYPEKEYBOARD &&
		    raw.data.keyboard.VKey != 255) {
			const auto &key = raw.data.keyboard;
			input->emitKey(keyCode(key.VKey, key.MakeCode, (key.Flags & RI_KEY_E0) != 0),
				       (key.Flags & RI_KEY_BREAK) == 0);
		}
	}
	return DefWindowProcW(window, message, param, value);
}
} // namespace

Millis now()
{
	return std::chrono::duration_cast<std::chrono::milliseconds>(
		       std::chrono::steady_clock::now().time_since_epoch()).count();
}

std::string normalizedPath(const std::wstring &path)
{
	std::wstring normalized = path;
	std::replace(normalized.begin(), normalized.end(), L'\\', L'/');
	if (!normalized.empty())
		CharLowerBuffW(normalized.data(), static_cast<DWORD>(normalized.size()));
	const auto length = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, normalized.data(),
					      static_cast<int>(normalized.size()), nullptr, 0, nullptr, nullptr);
	if (length <= 0)
		return {};
	std::string result(static_cast<size_t>(length), '\0');
	WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, normalized.data(), static_cast<int>(normalized.size()),
			    result.data(), length, nullptr, nullptr);
	return result;
}

std::string foregroundExecutable()
{
	HWND window = GetForegroundWindow();
	DWORD processId = 0;
	if (!window || !GetWindowThreadProcessId(window, &processId))
		return {};
	HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
	if (!process)
		return {};
	std::wstring path(32768, L'\0');
	DWORD length = static_cast<DWORD>(path.size());
	const bool success = QueryFullProcessImageNameW(process, 0, path.data(), &length) != FALSE;
	CloseHandle(process);
	// Foreground may have changed during the process query; suppress ambiguous results.
	if (!success || GetForegroundWindow() != window)
		return {};
	path.resize(length);
	return normalizedPath(path);
}

Input::Input(Event event, Focus focus, Status status, bool preferRawInput, Tick tick)
	: event_(std::move(event)), focus_(std::move(focus)), status_(std::move(status)), tick_(std::move(tick)), preferRawInput_(preferRawInput)
{
	std::promise<void> ready;
	auto future = ready.get_future();
	thread_ = std::thread([this, &ready] {
		MSG message;
		PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE);
		threadId_.store(GetCurrentThreadId());
		ready.set_value();
		run();
	});
	future.wait();
}

Input::~Input()
{
	active_.store(false);
	if (thread_.joinable()) {
		PostThreadMessageW(threadId_.load(), WM_QUIT, 0, 0);
		thread_.join();
	}
}

void Input::checkFocus()
{
	const bool enabled = active_.load();
	const auto foreground = enabled ? foregroundExecutable() : std::string{};
	const bool reset = resetRequested_.exchange(false);
	if (foreground != foreground_ || enabled != wasActive_ || reset) {
		foreground_ = foreground;
		wasActive_ = enabled;
		// A held modifier from the previous application must not turn a new key
		// into an incorrect unmodified shortcut after the recognizer reset.
		suppressUntilRelease_ = enabled && anyKeyboardKeyDown();
		focus_(foreground_);
	}
	if (suppressUntilRelease_ && !anyKeyboardKeyDown())
		suppressUntilRelease_ = false;
	if (enabled && tick_) tick_(now());
}

void Input::emitKey(std::uint16_t key, bool down)
{
	++eventsSeen_;
	checkFocus();
	if (active_.load() && !suppressUntilRelease_ && !foreground_.empty() && key > 0 && key < 255)
		event_(key, down, foreground_, now());
}

void Input::run()
{
	HMODULE instance = nullptr;
	if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
			       reinterpret_cast<LPCWSTR>(&windowProc), &instance)) {
		status_("Windows-Eingabemodul konnte nicht ermittelt werden.");
		return;
	}
	WNDCLASSW windowClass{};
	windowClass.lpfnWndProc = windowProc;
	windowClass.hInstance = instance;
	windowClass.lpszClassName = L"KeyCueInputReceiver";
	if (!RegisterClassW(&windowClass)) {
		status_("Windows-Eingabefenster konnte nicht registriert werden.");
		return;
	}
	HWND window = CreateWindowExW(0, windowClass.lpszClassName, L"", 0, 0, 0, 0, 0,
				     HWND_MESSAGE, nullptr, instance, this);
	if (!window) {
		UnregisterClassW(windowClass.lpszClassName, instance);
		status_("Windows-Eingabefenster konnte nicht erstellt werden.");
		return;
	}
	HWND previousTarget = nullptr;
	bool raw = false;
	if (preferRawInput_ && keyboardRegistration(previousTarget)) {
		RAWINPUTDEVICE keyboard{1, 6, RIDEV_INPUTSINK, window};
		raw = RegisterRawInputDevices(&keyboard, 1, sizeof(keyboard)) != FALSE;
	}
	HHOOK hook = nullptr;
	auto fallback = [&] {
		hookOwner = this;
		hook = SetWindowsHookExW(WH_KEYBOARD_LL, hookProc, instance, 0);
		status_(hook ? (preferRawInput_ ? "Raw Input nicht exklusiv verfuegbar: nicht blockierender Keyboard-Hook aktiv."
					      : "Nicht blockierender Windows-Keyboard-Hook aktiv (Raw Input experimentell).")
			     : "Windows-Eingabeadapter konnte nicht gestartet werden.");
	};
	if (raw)
		status_("Raw-Input-Adapter aktiv; vorhandene Registrierungen wurden nicht ersetzt.");
	else
		fallback();
	SetTimer(window, 1, 10, nullptr);
	MSG message{};
	while (GetMessageW(&message, nullptr, 0, 0) > 0) {
		if (raw && !ownsKeyboard(window)) {
			raw = false;
			fallback();
		}
		TranslateMessage(&message);
		DispatchMessageW(&message);
	}
	KillTimer(window, 1);
	if (hook)
		UnhookWindowsHookEx(hook);
	hookOwner = nullptr;
	if (raw && ownsKeyboard(window)) {
		RAWINPUTDEVICE keyboard{1, 6, RIDEV_REMOVE, nullptr};
		RegisterRawInputDevices(&keyboard, 1, sizeof(keyboard));
	}
	DestroyWindow(window);
	UnregisterClassW(windowClass.lpszClassName, instance);
}
} // namespace keycue::windows
