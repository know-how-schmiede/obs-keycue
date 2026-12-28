// SPDX-License-Identifier: GPL-2.0-or-later
#include "core/keycue.hpp"
#include <iostream>
#include <stdexcept>

using namespace keycue;
static int checks = 0;
static void check(bool result, const char *description)
{
	++checks;
	if (!result)
		throw std::runtime_error(description);
}

int main()
{
	try {
		Combination save{Control, {83}}, saveAs{Control | Shift, {83}};
		Catalog catalog{{{"cad", "CAD", "c:/cad.exe"}, {"web", "Browser", "c:/web.exe"}},
				{{"cad", save, "CAD speichern", true}, {"web", save, "Web speichern", true},
				 {"cad", saveAs, "Speichern unter", false}}};
		check(catalog.validate().empty(), "valid catalog");
		Overlay overlay;
		check(!overlay.trigger(catalog, "cad", save, 0), "empty selection");
		overlay.selected = {"cad", "web"};
		check(overlay.trigger(catalog, "cad", save, 0), "CAD shortcut");
		check(overlay.message(5999)->note == "CAD speichern", "correct program note");
		check(!overlay.message(6000), "monotonic expiry at boundary");
		overlay.trigger(catalog, "cad", save, 7000);
		overlay.trigger(catalog, "web", save, 8000);
		check(overlay.message(8000)->note == "Web speichern", "other program note");
		check(overlay.message(13999).has_value(), "restart timer");
		overlay.focus("cad");
		check(!overlay.message(14000), "focus clears between selected programs");
		overlay.selected = {"cad"};
		check(!overlay.trigger(catalog, "web", save, 15000), "filtered program");
		check(!overlay.trigger(catalog, "cad", saveAs, 15000), "disabled entry");
		check(!overlay.trigger(catalog, "cad", {0, {83}}, 15000), "no subset match");
		catalog.entries.clear();
		check(!overlay.trigger(catalog, "cad", save, 16000), "deleted last entry");
		check(catalog.availablePrograms().empty(), "program options from entries only");
		catalog.entries.push_back({"cad", saveAs, "Existing", true});
		check(catalog.availablePrograms().count("cad") == 1, "program options include entries");
		catalog.entries[0].enabled = false;
		check(catalog.availablePrograms().count("cad") == 1, "disabled still selectable");
		catalog.entries.push_back(catalog.entries[0]);
		check(!catalog.validate().empty(), "duplicate entry rejected");
		catalog.entries.pop_back();

		Recognizer recognizer;
		check(recognizer.input(0xa2, true, 0).empty(), "modifier alone ignored");
		recognizer.input(0xa0, true, 1);
		check(recognizer.input(83, true, 2).empty(), "no premature output");
		check(!recognizer.poll(51), "window remains open");
		check(recognizer.poll(52).value() == saveAs, "exact modifier order");
		check(recognizer.input(83, true, 60).empty(), "autorepeat ignored");
		check(!recognizer.poll(200), "autorepeat never reschedules");
		recognizer.reset();
		recognizer.input(65, true, 300);
		recognizer.input(66, true, 320);
		check(recognizer.poll(350).value() == Combination{0, {65, 66}}, "simultaneous normal keys");
		recognizer.reset();
		recognizer.input(65, true, 400);
		recognizer.input(65, false, 410);
		check(recognizer.input(66, true, 420).at(0) == Combination{0, {65}}, "sequential taps separate");
		check(recognizer.poll(470).value() == Combination{0, {66}}, "second tap");
		recognizer.reset();
		recognizer.input(0xa2, true, 500);
		recognizer.input(0xa5, true, 501);
		recognizer.input(81, true, 502);
		check(recognizer.poll(552).value() == Combination{AltGr, {81}}, "AltGr distinct from Ctrl+Alt");
		recognizer.input(83, true, 600);
		recognizer.reset();
		check(!recognizer.poll(1000), "focus reset drops pending keys");
		check(!Combination{0, {0xa0}}.valid(), "modifier cannot be normal key");
		check(!Combination{Control | AltGr, {65}}.valid(), "ambiguous AltGr rejected");
		check(!Combination{0, {66, 65}}.valid(), "noncanonical persisted key order rejected");

		Learning learning;
		learning.start("cad");
		learning.observe("web", save);
		learning.observe("cad", save);
		learning.observe("cad", save);
		learning.observe("cad", saveAs);
		check(learning.counts().at(save.id()).second == 2, "learning aggregates target only");
		auto learned = learning.merged(catalog);
		check(learned.entries.size() == 2, "unique learning merge");
		check(!learned.find("cad", save)->enabled, "new shortcuts disabled");
		check(learned.find("cad", saveAs)->note == "Existing", "existing note preserved");
		check(!learned.find("cad", saveAs)->enabled, "existing approval preserved");
		learning.cancel();
		check(learning.merged(catalog).entries.size() == 1, "discard preserves catalog");
		std::cout << "PASS: " << checks << " core behavior checks\n";
		return 0;
	} catch (const std::exception &error) {
		std::cerr << "FAIL after " << checks << " checks: " << error.what() << '\n';
		return 1;
	}
}
