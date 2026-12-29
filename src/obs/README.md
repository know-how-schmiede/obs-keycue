# OBS-Anbindung

`module.cpp` verwaltet den Modul-Lebenszyklus, `runtime.*` den gemeinsamen Katalog
und die Eingabezustände, `source.cpp` Quellenauswahl und Rendering. Jede Quelle
speichert ihre Programm-IDs und Dauer getrennt. Eingaben werden im Adapterthread
kanonisiert, GPU-Ressourcen ausschließlich im OBS-Grafikkontext angefasst.
Gemeinsamer Katalog, Programmfilter und Persistenz über OBS-Neustart sind geprüft.
Siehe [Architektur](../../docs/ARCHITEKTUR.md).
