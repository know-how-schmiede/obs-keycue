#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Read capability flags only. No keyboard subscriptions, titles or event capture."""
import ctypes as c
import ctypes.util
import json
import os
import platform
import shutil
import subprocess

result = {"kernel": platform.release(), "x11_connected": False, "wayland_connected": False}
try:
    x = c.CDLL(ctypes.util.find_library("X11") or "libX11.so.6")
    x.XOpenDisplay.argtypes = [c.c_char_p]
    x.XOpenDisplay.restype = c.c_void_p
    x.XCloseDisplay.argtypes = [c.c_void_p]
    display = x.XOpenDisplay(None)
    result["x11_connected"] = bool(display)
    if display:
        try:
            x.XQueryExtension.argtypes = [c.c_void_p, c.c_char_p, c.POINTER(c.c_int), c.POINTER(c.c_int), c.POINTER(c.c_int)]
            for name in ("RECORD", "XInputExtension"):
                opcode, event, error = c.c_int(), c.c_int(), c.c_int()
                result["x11_" + name] = bool(x.XQueryExtension(display, name.encode(), c.byref(opcode), c.byref(event), c.byref(error)))
            x.XInternAtom.argtypes = [c.c_void_p, c.c_char_p, c.c_int]
            x.XInternAtom.restype = c.c_ulong
            x.XDefaultRootWindow.argtypes = [c.c_void_p]
            x.XDefaultRootWindow.restype = c.c_ulong
            x.XGetWindowProperty.argtypes = [c.c_void_p, c.c_ulong, c.c_ulong, c.c_long, c.c_long, c.c_int, c.c_ulong,
                c.POINTER(c.c_ulong), c.POINTER(c.c_int), c.POINTER(c.c_ulong), c.POINTER(c.c_ulong), c.POINTER(c.c_void_p)]
            x.XFree.argtypes = [c.c_void_p]
            atom = x.XInternAtom(display, b"_NET_ACTIVE_WINDOW", 1)
            actual, fmt, count, after, data = c.c_ulong(), c.c_int(), c.c_ulong(), c.c_ulong(), c.c_void_p()
            status = x.XGetWindowProperty(display, x.XDefaultRootWindow(display), atom, 0, 1, 0, 0,
                c.byref(actual), c.byref(fmt), c.byref(count), c.byref(after), c.byref(data)) if atom else -1
            result["x11_active_window_property"] = status == 0 and bool(actual.value) and count.value > 0
            if data: x.XFree(data)
        finally:
            x.XCloseDisplay(display)
except OSError:
    result["x11_library"] = "unavailable"

try:
    wayland = c.CDLL(ctypes.util.find_library("wayland-client") or "libwayland-client.so.0")
    wayland.wl_display_connect.argtypes = [c.c_char_p]
    wayland.wl_display_connect.restype = c.c_void_p
    wayland.wl_display_disconnect.argtypes = [c.c_void_p]
    connection = wayland.wl_display_connect(None)
    result["wayland_connected"] = bool(connection)
    if connection: wayland.wl_display_disconnect(connection)
except OSError:
    result["wayland_library"] = "unavailable"

result["portal_global_shortcuts_interface"] = None
if shutil.which("gdbus"):
    try:
        response = subprocess.run(["gdbus", "introspect", "--session", "--dest", "org.freedesktop.portal.Desktop",
            "--object-path", "/org/freedesktop/portal/desktop", "--xml"], capture_output=True, text=True, timeout=5)
        result["portal_global_shortcuts_interface"] = "org.freedesktop.portal.GlobalShortcuts" in response.stdout if response.returncode == 0 else None
    except subprocess.TimeoutExpired:
        result["portal_query"] = "timeout"
result["native_cpp_compiler"] = bool(shutil.which("g++") or shutil.which("clang++"))
result["cmake"] = bool(shutil.which("cmake"))
print(json.dumps(result, indent=2))
