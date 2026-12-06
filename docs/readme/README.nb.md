<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 playtime tracker. gowithme.club: hele spillhistorikken din i én profil, fra moddede PS5-, PS3- og Switch-konsoller og offisielle PlayStation-, Steam-, Xbox- og Nintendo-kontoer" width="100%"></a>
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
  <a href="README.da.md" lang="da">Dansk</a> ·
  <b>Norsk</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Siste versjon" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 med jailbreak" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT-lisens" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 playtime tracker

Homebrew med åpen kildekode som sporer spilletid på en PS5 med jailbreak. Den
registrerer spilletid, spilløkter, timer spilt og trofeer i PS5- og PS4-spill og
synkroniserer dem til profilen din på [gowithme.club](https://gowithme.club).
Ingen PSN-konto nødvendig.

**Krever:** en PS5 med jailbreak og en ELF-laster (Payload Manager eller elfldr), og en gratis konto på gowithme.club.<br>
**Testet på:** PS5 med systemprogramvare 13.40.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="En profil på gowithme.club som viser PS5-spillene sine: 208 timer spilletid og timene spilt i hvert spill" width="100%">
</p>

## Funksjoner

- Hver spilløkt med start, slutt og varighet.
- Trofeer i PS5-spill, lest fra trofefilene på konsollen.
- Trofeer i PS4-spill, lest fra trofevarslene på konsollen.
- Økter spilt mens payloaden var stoppet, hentet inn fra systemloggen.
- Timer spilt før payloaden ble installert, for spillene som fortsatt ligger på konsollen.
- Sanntidsstatus «spiller nå» på profilen din mens payloaden kjører.
- Rapporter venter i kø på konsollen mens den er uten nett.
- En flis for gowithme.club i Medier (Media): tilkoblingskoden med en QR-kode
  for telefonen, og etter tilkobling siste synkronisering og profilen din.
- Varslene og flisen finnes på 28 språk og følger språket på konsollen.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Statistikken for PS5 i samme profil: timer, spill, trofeer og platinatrofeer, en aktivitetskalender, rekorder og timer per måned" width="100%">
</p>

## Installering

1. Last ned `gowithme.club_v<version>.elf` fra
   [siste versjon](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Last den inn med Payload Manager. Konsollen viser en sekssifret kode, og
   flisen for gowithme.club dukker opp i Medier (Media).
3. Åpne flisen og skann QR-koden med telefonen, eller skriv inn koden på
   [gowithme.club/ps5](https://gowithme.club/ps5). Logg inn med Google,
   Telegram eller Discord; en ny konto opprettes første gang du logger inn.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Flisen for gowithme.club på konsollen: «Koble PS5 til profilen din», en QR-kode og en sekssifret kode" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Flisen etter tilkobling: profilnavnet og timer, spill og trofeer lagret på denne konsollen" width="49%">
</p>

Ingen konfigurasjonsfil trengs.

## Ofte stilte spørsmål

**Hvordan sporer jeg spilletid på en PS5 med jailbreak?**
Kjør denne payloaden og koble den til en profil på gowithme.club med koden på
skjermen. Økter, timer og trofeer dukker så opp på profilen.

**Trenger jeg en PSN-konto?**
Nei. Payloaden leser aktiviteten på konsollen og sender den direkte til
gowithme.club.

**Jailbreaker den konsollen?**
Nei. Den krever en konsoll som allerede har jailbreak og kan laste inn
ELF-payloader.

**Må den kjøre hele tiden?**
Nei. Øktene blir liggende i systemloggen og hentes inn neste gang den starter.
Trofevarsler fra PS4 forsvinner etter en stund, så kjør payloaden jevnlig hvis
du spiller PS4-spill.

**Flere spiller på samme konsoll. Hvilken profil får spillene?**
Spillene til hver profil på konsollen havner på den profilen på gowithme.club
som den er koblet til. Den som koblet til konsollen, får spillene på sin egen
profil. Alle andre åpner flisen mens de er logget inn med sin profil, skanner
koden som vises, og logger inn på sin egen konto. I lokal co-op får hver profil
som er logget inn på konsollen, spillet.

**Kan jeg slå av varslene?**
Ja, med bryteren Varsler under Innstillinger på flisen. Tilkoblingskoden og
meldingene om at konsollen eller en profil ikke er koblet til, vises fortsatt.

**Kan jeg bruke elfldr?**
Ja, send filen til port 9021. Med elfldr gir konsollen kanskje ikke payloaden
profilnavnene, og da viser nettstedet profilene med ID-ene deres.

**Overlever den en omstart?**
Med Payload Manager, ja: første gang den kjører, legger payloaden seg selv til
i autoload i Payload Manager og starter etter hver jailbreak. Bryteren
Autostart under Innstillinger på flisen slår det av. Med en annen laster må du
laste den inn igjen etter hver jailbreak, eller legge den til i lasterens
autoload.

**Trenger den internett?**
For å koble til konsollen, ja: den må nå gowithme.club over HTTP. Hvis du
blokkerer oppdateringer via DNS, må du tillate gowithme.club. Etter tilkobling
venter rapportene i kø mens konsollen er uten nett, og sendes når den er på
nett igjen.

**Hva sender den?**
Spillets title ID og navn, tidspunktene for øktene, opplåste trofeer,
profilnavnet på konsollen, navnet på konsollen fra innstillingene, versjonen av
systemprogramvaren og en anonym konsollidentifikator, en hash av maskinvare-ID-en.

**Hvordan fjerner jeg den?**
Slutt å laste inn payloaden, slett flisen for gowithme.club i Medier (Media)
med Options-knappen og Slett (Delete), og slett `/data/gowithme.club` på
konsollen. For å koble fra konsollen fjerner du den i innstillingene dine på
gowithme.club.

## Bygg fra kildekode

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # tester på datamaskinen, ingen konsoll nødvendig
```

## Andre plattformer

- **Moddede konsoller:** [PS3 playtime tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch playtime tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Offisielle kontoer:** PlayStation · Steam · Xbox · Nintendo · Discord, på [gowithme.club](https://gowithme.club)

## Støtte

[Støtte på Telegram](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
pull requests er velkomne.

## Lisens

[MIT](../../LICENSE).

Uoffisiell homebrew som ikke er tilknyttet eller godkjent av Sony Interactive
Entertainment. PlayStation og PS5 er varemerker som tilhører sine respektive
eiere.
