<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: deine ganze Gaming-Geschichte in einem Profil, von gemoddeten PS5-, PS3- und Switch-Konsolen sowie offiziellen PlayStation-, Steam-, Xbox- und Nintendo-Konten" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <a href="README.ja.md" lang="ja">日本語</a> ·
  <a href="README.fr.md" lang="fr">Français</a> ·
  <a href="README.es.md" lang="es">Español</a> ·
  <b>Deutsch</b> ·
  <a href="README.it.md" lang="it">Italiano</a> ·
  <a href="README.nl.md" lang="nl">Nederlands</a> ·
  <a href="README.pt.md" lang="pt">Português (Portugal)</a> ·
  <a href="README.ko.md" lang="ko">한국어</a> ·
  <a href="README.zh-Hant.md" lang="zh-Hant">繁體中文</a> ·
  <a href="README.zh-Hans.md" lang="zh-Hans">简体中文</a> ·
  <a href="README.fi.md" lang="fi">Suomi</a> ·
  <a href="README.sv.md" lang="sv">Svenska</a> ·
  <a href="README.da.md" lang="da">Dansk</a> ·
  <a href="README.nb.md" lang="nb">Norsk</a> ·
  <a href="README.pl.md" lang="pl">Polski</a> ·
  <a href="README.pt-BR.md" lang="pt-BR">Português (Brasil)</a> ·
  <a href="README.tr.md" lang="tr">Türkçe</a> ·
  <a href="README.cs.md" lang="cs">Čeština</a> ·
  <a href="README.hu.md" lang="hu">Magyar</a> ·
  <a href="README.el.md" lang="el">Ελληνικά</a> ·
  <a href="README.ro.md" lang="ro">Română</a> ·
  <a href="README.th.md" lang="th">ไทย</a> ·
  <a href="README.vi.md" lang="vi">Tiếng Việt</a> ·
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Neueste Version" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 mit Jailbreak" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT-Lizenz" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

Ein quelloffener Homebrew-Spielzeit-Tracker für eine PS5 mit Jailbreak. Er
erfasst Spielzeit, Spielsitzungen und gespielte Stunden in PS5-, PS4- und
Homebrew-Spielen sowie Ihre Trophäen und synchronisiert alles mit Ihrem Profil
auf [gowithme.club](https://gowithme.club). Ein PSN-Konto ist nicht nötig.

**Voraussetzungen:** eine PS5 mit Jailbreak und ELF-Loader (Payload Manager oder elfldr) sowie ein kostenloses Konto bei gowithme.club.<br>
**Getestet auf:** PS5-Firmware 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Ein Profil auf gowithme.club mit seinen PS5-Spielen: 208 Stunden Spielzeit und die gespielten Stunden pro Spiel" width="100%">
</p>

## Funktionen

- Jede Spielsitzung mit Beginn, Ende und Dauer.
- Trophäen aus PS5- und PS4-Spielen.
- Sitzungen, in denen der Payload nicht lief, werden aus dem Systemprotokoll wiederhergestellt.
- Stunden, die vor der Installation des Payloads gespielt wurden, für Spiele, die noch auf der Konsole sind.
- Live-Status „spielt gerade“ in Ihrem Profil, solange der Payload läuft.
- Funktioniert offline: Sitzungen werden gesendet, sobald die Konsole wieder online ist.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Die Statistik desselben Profils für PS5: Stunden, Spiele, Trophäen und Platin-Trophäen, ein Aktivitätskalender, Rekorde und Stunden pro Monat" width="100%">
</p>

## Installation

1. Laden Sie `gowithme.club_v<version>.elf` aus der
   [neuesten Version](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest) herunter.
2. Starten Sie die Datei im Payload Manager. Im Bereich Medien erscheint die
   Kachel von gowithme.club.
3. Öffnen Sie die Kachel und scannen Sie den QR-Code mit Ihrem Smartphone, oder
   geben Sie den Code auf [gowithme.club/ps5](https://gowithme.club/ps5) ein.
   Melden Sie sich mit Google, Telegram oder Discord an; bei der ersten
   Anmeldung wird ein neues Konto erstellt.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Die Kachel von gowithme.club auf der Konsole: „Verknüpfe diese PS5 mit deinem Profil“, ein QR-Code und ein sechsstelliger Code" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Die Kachel nach dem Verknüpfen: der Profilname sowie die auf dieser PS5 erfassten Stunden, Spiele und Trophäen" width="49%">
</p>

Eine Konfigurationsdatei ist nicht nötig.

## Häufige Fragen

**Wie sehe ich meine Spielstunden auf einer PS5 mit Jailbreak?**
Starten Sie den Payload und verknüpfen Sie die Konsole mit Ihrem Profil auf
gowithme.club. Dort sehen Sie die Stunden und jede Sitzung zu jedem Spiel.

**Werden auch Homebrew-Spiele erfasst?**
Ja. Homebrew-Spiele und Portierungen, die als App laufen, erhalten Sitzungen und
Stunden wie jedes andere Spiel. Bei einem Emulator zählt die Zeit für den
Emulator, nicht für die einzelnen Spiele darin. Die meisten Homebrew-Spiele
haben keine Trophäen.

**Funktionieren Trophäen auf einer PS5 mit Jailbreak?**
Wenn ein Spiel auf Ihrer Konsole Trophäen freischaltet, fügt der Payload sie
Ihrem Profil auf gowithme.club hinzu. Er schaltet selbst keine Trophäen frei und
sendet nichts an das PSN.

**Brauche ich ein PSN-Konto?**
Nein. Der Payload liest die Aktivität auf der Konsole und sendet sie direkt an
gowithme.club.

**Führt der Payload den Jailbreak durch?**
Nein. Er braucht eine Konsole, die bereits einen Jailbreak hat und
ELF-Payloads laden kann.

**Muss der Tracker ständig laufen?**
Nein. Sitzungen bleiben im Systemprotokoll erhalten und werden beim nächsten
Start übernommen. Das gilt auch für Trophäen.

**Mehrere Personen spielen auf einer Konsole. Wessen Profil bekommt die Spiele?**
Die Spiele jedes Konsolenprofils gehen an das Profil auf gowithme.club, mit dem
es verknüpft ist. Wer die Konsole verknüpft hat, bekommt sein eigenes Profil.
Alle anderen öffnen die Kachel, während sie mit ihrem Profil an der Konsole
angemeldet sind, scannen den angezeigten Code und melden sich mit ihrem eigenen
Konto an. Im lokalen Koop bekommt jedes an der Konsole angemeldete Profil das
Spiel.

**Kann ich die Mitteilungen ausschalten?**
Ja, mit dem Schalter „Mitteilungen“ in den Einstellungen der Kachel. Der
Verknüpfungscode und die Hinweise, dass die Konsole oder ein Profil nicht
verknüpft ist, erscheinen weiterhin.

**Kann ich elfldr verwenden?**
Ja, senden Sie die Datei an Port 9021. Unter elfldr gibt die Konsole dem
Payload möglicherweise keine Profilnamen weiter; die Website zeigt die Profile
dann mit ihrer ID an.

**Übersteht der Tracker einen Neustart?**
Mit Payload Manager ja: Der Payload startet nach jedem Jailbreak, wenn in den
Einstellungen der Kachel „Autoload“ eingeschaltet ist. Mit einem anderen Loader
starten Sie den Payload nach jedem Jailbreak erneut, oder nehmen Sie ihn in
dessen Autoload auf.

**Braucht der Tracker Internet?**
Zum Verknüpfen der Konsole ja: Die Konsole muss gowithme.club über HTTP
erreichen. Wenn Sie Updates per DNS blockieren, geben Sie gowithme.club frei.
Nach dem Verknüpfen warten Berichte in einer Warteschlange, solange die Konsole
offline ist, und werden gesendet, sobald sie wieder online ist.

**Was wird gesendet?**
Die Title-ID und der Name des Spiels, die Sitzungszeiten, freigeschaltete
Trophäen, der Name des Konsolenprofils, der Name der Konsole aus ihren
Einstellungen, ihre Firmware-Version und eine anonyme Konsolenkennung, ein Hash
ihrer Hardware-ID.

**Wie aktualisiere ich den Tracker?**
Starten Sie die neue Datei anstelle der alten. Die Konsole bleibt verknüpft.

**Wie entferne ich den Tracker?**
Entfernen Sie den Payload im Payload Manager, oder starten Sie ihn nicht mehr,
und starten Sie die Konsole neu. Löschen Sie danach die Kachel von gowithme.club
im Bereich Medien (Taste OPTIONS, dann „Löschen“) und `/data/gowithme.club` auf
der Konsole. Um die Verknüpfung der Konsole aufzuheben, trennen Sie sie in Ihren
Einstellungen auf gowithme.club.

## Aus dem Quellcode bauen

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # Host-Tests, keine Konsole nötig
```

## Andere Plattformen

- **Gemoddete Konsolen:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Offizielle Konten:** PlayStation · Steam · Xbox · Nintendo · Discord, auf [gowithme.club](https://gowithme.club)

## Support

[Support über Telegram](https://t.me/gowithme_club_support) ·
[GitHub-Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
Pull-Requests sind willkommen.

## Lizenz

[MIT](../../LICENSE).

Inoffizielle Homebrew-Software, weder mit Sony Interactive Entertainment
verbunden noch von Sony Interactive Entertainment unterstützt. PlayStation und
PS5 sind Marken ihrer jeweiligen Inhaber.
