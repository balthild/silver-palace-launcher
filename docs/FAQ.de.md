# Silver Palace Launcher für Mac: FAQ

[English](FAQ.en.md) · [한국어](FAQ.ko.md) · [日本語](FAQ.ja.md) · [简体中文](FAQ.zh-Hans.md) · [繁體中文](FAQ.zh-Hant.md) · [ไทย](FAQ.th.md) · [Français](FAQ.fr.md) · **Deutsch** · [Español](FAQ.es.md) · [Русский](FAQ.ru.md) · [Português (Brasil)](FAQ.pt-BR.md) · [Bahasa Indonesia](FAQ.id.md)

Häufige Probleme und ihre Lösungen. Hilft nichts davon, sende einen Bericht aus dem Launcher oder frag auf [Discord](https://discord.gg/y9mxJv2ctT).

## Installieren und Herunterladen

### 1. macOS blockiert die App beim ersten Öffnen

Öffne die App aus dem Ordner „Programme“. Sie ist nicht notarisiert, daher blockiert macOS den ersten Start: Öffne **Systemeinstellungen > Datenschutz & Sicherheit** und klicke einmal auf **Dennoch öffnen**.

### 2. Der Download hängt bei „Offizieller Installer wird geprüft“ oder meldet, dass die Adresse des offiziellen Installers nicht erreichbar ist

Aus manchen Netzen antwortet der offizielle Server nicht. Seit 0.3.34 wartet der Launcher höchstens 45 Sekunden pro Versuch und lädt den Installer dann direkt aus dem offiziellen Download-Netz (CDN). Aktualisiere also zuerst den Launcher. Klappt es weiterhin nicht, lade das PC-Installationsprogramm selbst von der offiziellen Website und wähle es über **Einstellungen > Spiel > Installiertes Spiel > Mit Installationsprogramm installieren …** aus.

### 3. Es steht „Download hängt“, aber der offizielle Launcher zeigt „Wird installiert“ (zum Beispiel bei 44,1 GB stehen geblieben)

Der Download ist fertig, und der offizielle Launcher prüft und entpackt die Dateien. In diesem Schritt wächst der Download-Ordner nicht mehr, deshalb haben ältere Versionen ihn fälschlich als hängend gemeldet. Seit 0.3.33 steht dort „Spieldateien werden entpackt“. Drück nicht auf Fortsetzen, sondern warte, bis es fertig ist. Auch das Entpacken braucht Speicherplatz, lass also genug frei.

### 4. Beim Installieren auf eine externe Festplatte zeigt das Installationsprogramm `Storage available: -1B`

Das passierte, wenn die Launcher-Daten auf eine externe Festplatte verschoben wurden und der Installationsordner ein `Z:\Volumes\…`-Pfad war. Behoben in Silver Wine sp12 (Launcher 0.3.30): Prüfe unter **Einstellungen > Wine**, dass die Laufzeit sp12 oder neuer ist. Behalte den Standard-Installationsordner `C:\Program Files\SilverPalaceLauncherGlobal`: Er liegt auf der Festplatte mit den Launcher-Daten und landet so ohnehin auf der externen Festplatte.

### 5. Das Spiel ist installiert, aber der Launcher will es erneut herunterladen (etwa 123 GB)

Der Launcher hat den Ort des Spiels verloren. Seit 0.3.29 sucht er alle 30 Sekunden erneut, solange er offen ist. Um sofort zu suchen, drück **Einstellungen > Spiel > Installiertes Spiel > Erneut suchen**. Findet er das Spiel immer noch nicht, schick einen Bericht, bevor du neu herunterlädst. ([#11](https://github.com/SELCORE/silver-palace-launcher/issues/11))

## Spiel starten

### 6. Spielen bewirkt nichts, und Launcher anzeigen meldet “no Qt platform plugin could be initialized”

Beim Wechsel der Grafik-Engine auf D3DMetal wurde d3d9.dll entfernt, die das Fenster des offiziellen Launchers braucht. Behoben in 0.3.29: Nach dem Update kommt die Datei von selbst zurück, wenn du auf Spielen drückst. Passiert es trotzdem, drück **Einstellungen > Erweitert > Fehlerbehebung > Launcher reparieren**.

### 7. Das Spielfenster erscheint nie und der Speicher wächst immer weiter

Das passiert unter macOS 26.2 und älter (auch 15). Nach dem Update auf macOS 27 startete das Spiel.

### 8. Der Spielbildschirm ist schwarz oder scheint eingefroren

Klick auf das Spielfenster, um es nach vorn zu holen. Wird es von anderen Fenstern verdeckt, hört das Spiel auf zu zeichnen.

### 9. Beim Öffnen des User Centers erscheint ein „fatal error“ und das Spiel schließt sich

Webseiten im Spiel (User Center, Anmeldefenster) zeichnet ein eingebauter Browser, der unter Wine die GPU nicht nutzen kann. Seit 0.3.32 lässt der Launcher das Spiel diese Seiten vor jedem Start ohne GPU zeichnen (`r.CEFGPUAcceleration=0` in Engine.ini). Aktualisiere den Launcher. ([#12](https://github.com/SELCORE/silver-palace-launcher/issues/12))

## Anmelden

### 10. Die Anmeldung endet mit „Authentifizierung fehlgeschlagen“

Die Anmeldung zum Spiel öffnet sich im Standardbrowser. Mit Safari als Standard schlug sie fehl; mit einem anderen Standardbrowser wie Chrome klappte es.

### 11. Das Anmeldefenster im Spiel ist schwarz

Das passiert mit DX11. Stelle Einstellungen > Spiel > DirectX auf Automatisch oder DX12.

### 12. Die Anmeldung scheitert mit Fehler -21001, oder die Anmeldeseite lädt endlos

Das Spiel erreicht seine Konfigurations- oder Anmeldeserver nicht. Windows-Spieler sehen das auch, es ist also ein Netzwerkproblem, nicht der Launcher oder Wine. Prüfe, ob `login.elementagames.com` in deinem Browser öffnet, und versuch ein anderes Netz (Handy-Hotspot) oder ein VPN nach Singapur oder Japan. Ein Spieler, bei dem es im WLAN scheiterte, konnte sich über den Handy-Hotspot anmelden.

## Bild und Grafik

### 13. Das Spielbild wirkt ausgewaschen, zu hell und grau

Das kann passieren, wenn die HDR-Ausgabe des Spiels an ist. Ab 0.3.31 schaltet der Launcher HDR bei jedem Spielstart aus. Beende das Spiel und starte es erneut über den Launcher. Wirkt es danach noch ausgewaschen, stelle unter Einstellungen > Grafik die Engine auf D3DMetal.

### 14. Schwarze Flecken oder Löcher an Bäumen, Haaren, Säulen und anderen Objekten

Das ist ein bekanntes Problem der DXMT-Engine. Stelle unter **Einstellungen > Grafik** bei Grafik-Engine > Engine **D3DMetal** (Standard) ein und starte das Spiel neu. Details: [#10](https://github.com/SELCORE/silver-palace-launcher/issues/10)

### 15. Auf einem 4K-Monitor rendert das Spiel in 8K

Schalte „Retina-Auflösung“ unter Einstellungen > Grafik aus. Seit 0.3.21 schaltet sie sich bei 1x-Skalierung von selbst aus.

### 16. Mit eingeschaltetem MetalFX (DLSS) friert das Spiel in einer Dialogszene ein und wird beendet

Das wurde als GPU-Zeitüberschreitung bei hohen Einstellungen wie 4K Sehr hoch gemeldet. Schalte MetalFX unter Einstellungen > Grafik aus, wähle im Spiel TSR oder FSR als Kantenglättung und senke die Qualität von volumetrischem Nebel und Licht auf Mittel.

## Controller und Chat

### 17. Der Controller wird nicht erkannt oder die Tastenhinweise wechseln ständig zwischen Pad und Tastatur

Prüfe unter Einstellungen > Wine, ob die Laufzeit sp11 oder neuer ist, und verbinde den Controller neu. Wenn es weiter passiert, schick bitte einen Bericht.

### 18. Ich nutze einen DualSense, sehe aber Xbox-Tasten (Y A X)

Wähle PlayStation unter Einstellungen > Erweitert > Controller > Tastensymbole. Das gilt, wenn das Spiel geschlossen ist.

### 19. Im Chat erscheint Koreanisch erst nach der Leertaste

Wird noch behoben. Drück vor Enter einmal die Leertaste, dann kommt auch der letzte Buchstabe mit.

## Leistung

### 20. Weniger als 16 GB Speicher, und das Spiel ruckelt oder beendet sich

Das Spiel empfiehlt 16 GB oder mehr. Schließe beim Spielen andere Apps und probiere Schwache Hardware unter Einstellungen > Wine.

## Immer noch nicht gelöst?

- Sende einen Bericht über **Einstellungen > Erweitert > Problem melden …**. Du kannst auf Deutsch schreiben.
- Frag in der [Discord-Community](https://discord.gg/y9mxJv2ctT).
- Bekannte Probleme und andere Berichte: [GitHub Issues](https://github.com/SELCORE/silver-palace-launcher/issues)
