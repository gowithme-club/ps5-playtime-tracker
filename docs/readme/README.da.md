<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 playtime tracker. gowithme.club: hele din spilhistorik i én profil, fra moddede PS5-, PS3- og Switch-konsoller og officielle PlayStation-, Steam-, Xbox- og Nintendo-konti" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <a href="README.ja.md" lang="ja">日本語</a> ·
  <a href="README.fr.md" lang="fr">Français</a> ·
  <a href="README.es.md" lang="es">Español</a> ·
  <a href="README.de.md" lang="de">Deutsch</a> ·
  <a href="README.it.md" lang="it">Italiano</a> ·
  <a href="README.nl.md" lang="nl">Nederlands</a> ·
  <a href="README.pt.md" lang="pt">Português (Portugal)</a> ·
  <a href="README.ko.md" lang="ko">한국어</a> ·
  <a href="README.zh-Hant.md" lang="zh-Hant">繁體中文</a> ·
  <a href="README.zh-Hans.md" lang="zh-Hans">简体中文</a> ·
  <a href="README.fi.md" lang="fi">Suomi</a> ·
  <a href="README.sv.md" lang="sv">Svenska</a> ·
  <b>Dansk</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Seneste udgivelse" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Jailbreaket PS5" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT-licens" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 playtime tracker

En homebrew-tracker med åben kildekode, der holder styr på spilletiden på en
jailbreaket PS5. Den registrerer spilletid, spilsessioner, antal spillede timer
og trofæer i PS5- og PS4-spil og synkroniserer dem med din profil på
[gowithme.club](https://gowithme.club). Det kræver ingen PSN-konto.

**Kræver:** en jailbreaket PS5 med en ELF-loader (Payload Manager eller elfldr) og en gratis konto på gowithme.club.<br>
**Testet på:** PS5-firmware 13.40.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="En profil på gowithme.club med sine PS5-spil: 208 timers spilletid og antal spillede timer i hvert spil" width="100%">
</p>

## Funktioner

- Hver spilsession med start, slut og varighed.
- Trofæer i PS5-spil, læst fra konsollens trofæfiler.
- Trofæer i PS4-spil, læst fra konsollens trofæmeddelelser.
- Sessioner, du har spillet, mens payloaden var stoppet, hentet fra systemloggen.
- Timer spillet, før payloaden blev installeret, for de spil, der stadig ligger på konsollen.
- Live-status »spiller nu« på din profil, mens payloaden kører.
- Rapporter venter i kø på konsollen, mens den er offline.
- Appen gowithme.club i Medier: koden til tilknytning med en QR-kode til din
  telefon og, når konsollen er tilknyttet, den seneste synkronisering og din
  profil.
- Meddelelser og appen på 28 sprog, der følger konsollens sprog.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Samme profils statistik for PS5: timer, spil, trofæer og platintrofæer, en aktivitetskalender, rekorder og timer pr. måned" width="100%">
</p>

## Installation

1. Download `gowithme.club_v<version>.elf` fra den
   [seneste udgivelse](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Indlæs den med Payload Manager. Konsollen viser en sekscifret kode, og
   appen gowithme.club dukker op i Medier.
3. Åbn appen, og scan dens QR-kode med telefonen, eller indtast koden på
   [gowithme.club/ps5](https://gowithme.club/ps5). Log ind med Google,
   Telegram eller Discord; første gang du logger ind, oprettes der en ny konto.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Appen gowithme.club på konsollen: »Tilknyt denne PS5 til din profil«, en QR-kode og en sekscifret kode" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Appen efter tilknytning: profilnavnet samt timer, spil og trofæer registreret på denne PS5" width="49%">
</p>

Der skal ingen konfigurationsfil til.

## Ofte stillede spørgsmål

**Hvordan holder jeg styr på spilletiden på en jailbreaket PS5?**
Kør denne payload, og tilknyt den til en profil på gowithme.club med koden på
skærmen. Derefter vises sessioner, timer og trofæer på profilen.

**Skal jeg have en PSN-konto?**
Nej. Payloaden læser aktiviteten på konsollen og sender den direkte til
gowithme.club.

**Jailbreaker den konsollen?**
Nej. Den kræver en konsol, der allerede er jailbreaket og kan indlæse
ELF-payloads.

**Skal den køre hele tiden?**
Nej. Sessionerne bliver liggende i systemloggen og hentes ved næste start.
Meddelelser om PS4-trofæer forsvinder efter et stykke tid, så kør payloaden
jævnligt, hvis du spiller PS4-spil.

**Flere spiller på samme konsol. Hvis profil får spillene?**
Spillene fra hver profil på konsollen går til den profil på gowithme.club, som
den er tilknyttet. Den, der tilknyttede konsollen, får spillene på sin egen
profil. Alle andre åbner appen, mens de er logget ind på deres egen profil,
scanner den kode, appen viser, og logger ind på deres egen konto. I lokal co-op
får alle profiler, der er logget ind på konsollen, spillet.

**Kan jeg slå meddelelserne fra?**
Ja, med kontakten Meddelelser under Indstillinger i appen. Koden til
tilknytning og meddelelserne om, at konsollen eller en profil ikke er
tilknyttet, vises dog stadig.

**Kan jeg bruge elfldr?**
Ja, send filen til port 9021. Med elfldr får payloaden muligvis ikke
profilnavnene fra konsollen, og så viser siden profilerne med deres id.

**Overlever den en genstart?**
Med Payload Manager, ja: første gang den kører, føjer payloaden sig selv til
autoload i Payload Manager og starter efter hvert jailbreak. Kontakten
Autostart under Indstillinger i appen slår det fra. Med en anden loader skal du
indlæse den igen efter hvert jailbreak eller føje den til loaderens autoload.

**Kræver den internet?**
For at tilknytte konsollen, ja: den skal kunne nå gowithme.club via HTTP. Hvis
du blokerer opdateringer via DNS, skal du tillade gowithme.club. Når konsollen
er tilknyttet, venter rapporterne i kø, mens den er offline, og sendes, når den
er online igen.

**Hvad sender den?**
Spillets title ID og navn, sessionstider, optjente trofæer, konsolprofilens
navn, konsollens navn fra indstillingerne, dens firmwareversion og et anonymt
konsol-id, en hashværdi af dens hardware-id.

**Hvordan fjerner jeg den?**
Stop med at indlæse payloaden, slet appen gowithme.club i Medier
(OPTIONS-knappen, derefter Slet), og slet `/data/gowithme.club` på konsollen.
Hvis du vil fjerne konsollens tilknytning, skal du fjerne den i dine
indstillinger på gowithme.club.

## Byg fra kildekoden

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # test på computeren, ingen konsol nødvendig
```

## Andre platforme

- **Moddede konsoller:** [PS3 playtime tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch playtime tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Officielle konti:** PlayStation · Steam · Xbox · Nintendo · Discord, på [gowithme.club](https://gowithme.club)

## Support

[Support på Telegram](https://t.me/gowithme_club_support) ·
[Issues på GitHub](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
pull requests er velkomne.

## Licens

[MIT](../../LICENSE).

Uofficiel homebrew uden tilknytning til eller godkendelse fra Sony Interactive
Entertainment. PlayStation og PS5 er varemærker tilhørende deres respektive
ejere.
