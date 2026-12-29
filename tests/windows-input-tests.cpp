// SPDX-License-Identifier: GPL-2.0-or-later
// Isolated process test: no input injection, user-window changes or raw-event logging.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "platform/windows/input.hpp"
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <stdexcept>
#include <vector>

namespace {
int checks = 0;
void check(bool value, const char *description)
{
	++checks;
	if (!value)
		throw std::runtime_error(description);
}

HWND registeredKeyboard()
{
	UINT count = 0;
	check(GetRegisteredRawInputDevices(nullptr, &count, sizeof(RAWINPUTDEVICE)) != UINT(-1), "query registrations");
	std::vector<RAWINPUTDEVICE> devices(count);
	if (count)
		check(GetRegisteredRawInputDevices(devices.data(), &count, sizeof(RAWINPUTDEVICE)) != UINT(-1), "read registrations");
	for (UINT index = 0; index < count; ++index)
		if (devices[index].usUsagePage == 1 && devices[index].usUsage == 6)
			return devices[index].hwndTarget;
	return nullptr;
}

struct Ready {
	std::mutex mutex;
	std::condition_variable changed;
	std::string status;
	void receive(const std::string &value)
	{
		std::lock_guard<std::mutex> lock(mutex);
		status = value;
		changed.notify_one();
	}
	std::string wait()
	{
		std::unique_lock<std::mutex> lock(mutex);
		check(changed.wait_for(lock, std::chrono::seconds(3), [&] { return !status.empty(); }), "adapter ready timeout");
		return status;
	}
};
} // namespace

int main()
{
	try {
		check(registeredKeyboard() == nullptr, "clean test process");
		for (int cycle = 0; cycle < 3; ++cycle) {
			Ready ready;
			{
				keycue::windows::Input input([](auto, auto, const auto &, auto) {}, [](const auto &) {},
					[&](const std::string &status) { ready.receive(status); }, true);
				check(ready.wait().find("Raw-Input-Adapter aktiv") != std::string::npos, "Raw Input started");
				check(registeredKeyboard() != nullptr, "own receiver registered");
				check(!input.active(), "input processing disabled by default");
			}
			check(registeredKeyboard() == nullptr, "registration removed after thread join");
		}
		{
			Ready ready;
			{
				keycue::windows::Input input([](auto, auto, const auto &, auto) {}, [](const auto &) {},
					[&](const std::string &status) { ready.receive(status); });
				check(ready.wait().find("Windows-Keyboard-Hook aktiv") != std::string::npos, "default backend is nonblocking hook");
				check(registeredKeyboard() == nullptr, "default hook does not claim Raw Input registration");
				check(!input.active(), "default hook starts with input processing disabled");
			}
			check(registeredKeyboard() == nullptr, "hook unload preserves empty Raw Input registration");
		}

		const auto instance = GetModuleHandleW(nullptr);
		WNDCLASSW fixture{};
		fixture.hInstance = instance;
		fixture.lpfnWndProc = DefWindowProcW;
		fixture.lpszClassName = L"KeyCueInputConflictFixture";
		check(RegisterClassW(&fixture) != 0, "create fixture class");
		HWND fixtureWindow = CreateWindowExW(0, fixture.lpszClassName, L"", 0, 0, 0, 0, 0,
						    HWND_MESSAGE, nullptr, instance, nullptr);
		check(fixtureWindow != nullptr, "create fixture window");
		RAWINPUTDEVICE keyboard{1, 6, RIDEV_INPUTSINK, fixtureWindow};
		check(RegisterRawInputDevices(&keyboard, 1, sizeof(keyboard)) != FALSE, "fixture owns keyboard registration");
		Ready ready;
		{
			keycue::windows::Input input([](auto, auto, const auto &, auto) {}, [](const auto &) {},
				[&](const std::string &status) { ready.receive(status); }, true);
			check(ready.wait().find("Keyboard-Hook aktiv") != std::string::npos, "fallback when class already owned");
			check(registeredKeyboard() == fixtureWindow, "existing raw receiver preserved");
		}
		check(registeredKeyboard() == fixtureWindow, "existing receiver preserved on unload");
		keyboard.dwFlags = RIDEV_REMOVE;
		keyboard.hwndTarget = nullptr;
		check(RegisterRawInputDevices(&keyboard, 1, sizeof(keyboard)) != FALSE, "remove own fixture");
		DestroyWindow(fixtureWindow);
		UnregisterClassW(fixture.lpszClassName, instance);
		std::cout << "PASS: " << checks << " Windows adapter lifecycle/conflict checks\n";
		return 0;
	} catch (const std::exception &error) {
		std::cerr << "FAIL after " << checks << " checks: " << error.what() << '\n';
		return 1;
	}
}
