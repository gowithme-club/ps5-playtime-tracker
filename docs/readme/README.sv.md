<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 playtime tracker. gowithme.club: hela din spelhistorik i en profil, från moddade PS5-, PS3- och Switch-konsoler och officiella PlayStation-, Steam-, Xbox- och Nintendo-konton" width="100%"></a>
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
  <b>Svenska</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Senaste versionen" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Jailbreakad PS5" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT-licens" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 playtime tracker

Homebrew med öppen källkod som spårar speltiden på en jailbreakad PS5. Den
registrerar speltid, spelpass, spelade timmar och trophies i PS5- och PS4-spel
och synkar dem till din profil på [gowithme.club](https://gowithme.club). Inget
PSN-konto behövs.

**Krav:** en jailbreakad PS5 med en ELF-laddare (Payload Manager eller elfldr) och ett gratis konto på gowithme.club.<br>
**Testad på:** PS5 med firmware 13.40.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="En profil på gowithme.club med sina PS5-spel: 208 timmars speltid och antal spelade timmar i varje spel" width="100%">
</p>

## Funktioner

- Varje spelpass med start, slut och längd.
- Trophies i PS5-spel, lästa från konsolens trophy-filer.
- Trophies i PS4-spel, lästa från konsolens trophy-aviseringar.
- Spelpass från tiden då payloaden var stoppad, återställda från systemloggen.
- Timmar spelade innan payloaden installerades, för de spel som fortfarande finns på konsolen.
- Status ”spelar nu” i realtid på din profil medan payloaden körs.
- Rapporter köas på konsolen när den är offline.
- Appen gowithme.club under Media: koden för länkning med en QR-kod för
  mobilen och, när konsolen är länkad, den senaste rapporten och din profil.
- Aviseringar och appen på 28 språk, enligt konsolens språk.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Samma profils statistik för PS5: timmar, spel, trophies och platinum, en aktivitetskalender, rekord och timmar per månad" width="100%">
</p>

## Installation

1. Ladda ned `gowithme.club_v<version>.elf` från
   [den senaste versionen](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Kör den med Payload Manager. Konsolen visar en sexsiffrig kod och appen
   gowithme.club dyker upp under Media.
3. Öppna appen och skanna QR-koden med mobilen eller ange koden på
   [gowithme.club/ps5](https://gowithme.club/ps5). Logga in med Google,
   Telegram eller Discord; ett nytt konto skapas första gången du loggar in.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Appen gowithme.club på konsolen: ”Länka denna PS5 till din profil”, en QR-kod och en sexsiffrig kod" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Appen efter länkningen: profilnamnet samt timmar, spel och trophies som registrerats på denna PS5" width="49%">
</p>

Ingen konfigurationsfil behövs.

## Vanliga frågor

**Hur spårar jag speltid på en jailbreakad PS5?**
Kör den här payloaden och länka den till en profil på gowithme.club med koden
på skärmen. Spelpass, timmar och trophies visas sedan på profilen.

**Behöver jag ett PSN-konto?**
Nej. Payloaden läser aktiviteten på konsolen och skickar den direkt till
gowithme.club.

**Jailbreakar den konsolen?**
Nej. Den kräver en konsol som redan är jailbreakad och kan köra ELF-payloads.

**Måste den köras hela tiden?**
Nej. Spelpassen finns kvar i systemloggen och hämtas nästa gång den startar.
Trophy-aviseringar för PS4 försvinner efter ett tag, så kör payloaden
regelbundet om du spelar PS4-spel.

**Flera personer spelar på samma konsol. Vems profil får spelen?**
Varje konsolprofils spel hamnar på den profil på gowithme.club som den är
länkad till. Den som länkade konsolen får sin egen profil. Övriga öppnar
appen när de är inloggade med sin konsolprofil, skannar koden som visas och
loggar in på sitt eget konto. Vid lokal co-op får varje profil som är
inloggad på konsolen spelet.

**Kan jag stänga av aviseringarna?**
Ja, med reglaget Aviseringar under Inställningar i appen. Koden för länkning
och meddelandena om att konsolen eller en profil inte är länkad visas ändå.

**Kan jag använda elfldr?**
Ja, skicka filen till port 9021. Med elfldr kan det hända att konsolen inte
ger payloaden profilnamnen, och då visar webbplatsen profilerna med deras id.

**Överlever den en omstart?**
Med Payload Manager, ja: första gången den körs lägger payloaden till sig själv
i autostart i Payload Manager och startar efter varje jailbreak. Reglaget
Autostart under Inställningar i appen stänger av det. Med en annan laddare kör
du den igen efter varje jailbreak eller lägger till den i laddarens autoload.

**Behöver den internet?**
För att länka konsolen, ja: den måste nå gowithme.club över HTTP. Om du
blockerar uppdateringar via DNS måste du släppa igenom gowithme.club. När
konsolen är länkad väntar rapporterna i en kö medan den är offline och skickas
när den är online igen.

**Vad skickas?**
Spelets title ID och namn, tiderna för spelpassen, upplåsta trophies,
konsolprofilens namn, konsolens namn från inställningarna, dess
firmwareversion och en anonym konsolidentifierare, en hash av dess hårdvaru-id.

**Hur tar jag bort den?**
Sluta köra payloaden, radera appen gowithme.club under Media (Options, sedan
Radera) och radera `/data/gowithme.club` på konsolen. Om du vill ta bort
länkningen tar du bort konsolen i dina inställningar på gowithme.club.

## Bygga från källkod

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # tester på datorn, ingen konsol behövs
```

## Andra plattformar

- **Moddade konsoler:** [PS3 playtime tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch playtime tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Officiella konton:** PlayStation · Steam · Xbox · Nintendo · Discord, på [gowithme.club](https://gowithme.club)

## Support

[Support på Telegram](https://t.me/gowithme_club_support) ·
[Issues på GitHub](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
pull requests är välkomna.

## Licens

[MIT](../../LICENSE).

Inofficiell homebrew, inte ansluten till eller godkänd av Sony Interactive
Entertainment. PlayStation och PS5 är varumärken som tillhör respektive ägare.
