<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: je hele gamegeschiedenis in één profiel, van gemodde PS5-, PS3- en Switch-consoles en officiële PlayStation-, Steam-, Xbox- en Nintendo-accounts" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <a href="README.ja.md" lang="ja">日本語</a> ·
  <a href="README.fr.md" lang="fr">Français</a> ·
  <a href="README.es.md" lang="es">Español</a> ·
  <a href="README.de.md" lang="de">Deutsch</a> ·
  <a href="README.it.md" lang="it">Italiano</a> ·
  <b>Nederlands</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Nieuwste release" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Gejailbreakte PS5" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT-licentie" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

Een opensource homebrew-tracker voor een gejailbreakte PS5. Hij houdt je
speeltijd, speelsessies en gespeelde uren in PS5-, PS4- en homebrew-games bij,
plus je trofeeën, en synchroniseert alles met je profiel op
[gowithme.club](https://gowithme.club). Geen PSN-account nodig.

**Vereist:** een gejailbreakte PS5 met een ELF-loader (Payload Manager of elfldr) en een gratis account op gowithme.club.<br>
**Getest op:** PS5-firmware 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Een profiel op gowithme.club met PS5-games: 208 uur speeltijd en de gespeelde uren per game" width="100%">
</p>

## Functies

- Elke speelsessie met begin, einde en duur.
- Trofeeën van PS5- en PS4-games.
- Sessies die je speelde terwijl de payload niet draaide, hersteld uit het systeemlogboek.
- Uren die je speelde voordat de payload was geïnstalleerd, voor games die nog op de console staan.
- Live status “speelt nu” op je profiel zolang de payload draait.
- Werkt offline: sessies worden verstuurd zodra de console weer online is.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="De statistieken van hetzelfde profiel voor PS5: uren, games, trofeeën en platina's, een activiteitenkalender, records en uren per maand" width="100%">
</p>

## Installatie

1. Download `gowithme.club_v<version>.elf` van de
   [nieuwste release](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Laad het bestand met Payload Manager. In Media verschijnt de tegel van
   gowithme.club.
3. Open de tegel en scan de QR-code met je telefoon, of voer de code in op
   [gowithme.club/ps5](https://gowithme.club/ps5). Log in met Google, Telegram
   of Discord; bij de eerste keer inloggen wordt er een nieuw account
   aangemaakt.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="De tegel van gowithme.club op de console: “Koppel deze PS5 aan je profiel”, een QR-code en een zescijferige code" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="De tegel na het koppelen: de profielnaam en de uren, games en trofeeën die op deze PS5 zijn vastgelegd" width="49%">
</p>

Een configuratiebestand is niet nodig.

## Veelgestelde vragen

**Hoe zie ik mijn gespeelde uren op een gejailbreakte PS5?**
Start de payload en koppel de console aan je profiel op gowithme.club. Daar zie
je per game de uren en alle sessies.

**Worden homebrew-games ook bijgehouden?**
Ja. Homebrew-games en ports die als app draaien, krijgen sessies en uren zoals
elke andere game. In een emulator telt de tijd voor de emulator, niet voor elke
game daarin. De meeste homebrew-games hebben geen trofeeën.

**Werken trofeeën op een gejailbreakte PS5?**
Als een game op je console trofeeën ontgrendelt, voegt de payload ze toe aan je
profiel op gowithme.club. De payload ontgrendelt zelf geen trofeeën en stuurt
niets naar PSN.

**Heb ik een PSN-account nodig?**
Nee. De payload leest de activiteit op de console en stuurt die rechtstreeks naar gowithme.club.

**Jailbreakt de payload de console?**
Nee. De console moet al gejailbreakt zijn en ELF-payloads kunnen laden.

**Moet de payload altijd draaien?**
Nee. Sessies blijven in het systeemlogboek staan en worden bij de volgende start
opgehaald. Dat geldt ook voor trofeeën.

**Meerdere mensen spelen op één console. Op wiens profiel komen de games?**
De games van elk consoleprofiel gaan naar het profiel op gowithme.club waaraan
het gekoppeld is. Wie de console heeft gekoppeld, krijgt ze op het eigen
profiel. De anderen openen de tegel terwijl ze met hun eigen consoleprofiel zijn
aangemeld, scannen de code die de tegel toont en loggen in op hun eigen
account. Bij lokale co-op krijgt elk profiel dat op de console is aangemeld de
game.

**Kan ik de meldingen uitzetten?**
Ja, met de schakelaar Meldingen in de Instellingen van de tegel. De koppelcode
en de meldingen dat de console of een profiel niet gekoppeld is, verschijnen
nog wel.

**Kan ik elfldr gebruiken?**
Ja, stuur het bestand naar poort 9021. Onder elfldr geeft de console de payload
soms geen profielnamen door; de site toont profielen dan met hun id.

**Blijft hij werken na een herstart?**
Met Payload Manager wel: hij start na elke jailbreak als Autostart aanstaat in
de Instellingen van de tegel. Met een andere loader laad je hem opnieuw na elke
jailbreak, of zet je hem in de autoload van die loader.

**Is internet nodig?**
Om de console te koppelen wel: hij moet gowithme.club via HTTP kunnen bereiken.
Als je updates via DNS blokkeert, laat gowithme.club dan door. Na het koppelen
wachten de gegevens in een wachtrij zolang de console offline is en worden ze
verstuurd zodra hij weer online is.

**Wat wordt er verstuurd?**
De title ID en naam van de game, sessietijden, ontgrendelde trofeeën, de naam
van het consoleprofiel, de naam van de console uit de instellingen, de
firmwareversie en een anonieme console-ID: een hash van de hardware-ID.

**Hoe werk ik hem bij?**
Laad het nieuwe bestand in plaats van het oude. De console blijft gekoppeld.

**Hoe verwijder ik hem?**
Verwijder de payload in Payload Manager, of laad hem niet meer, en start de
console opnieuw op. Verwijder daarna de tegel van gowithme.club in Media
(Options, dan Verwijderen) en wis `/data/gowithme.club` op de console. De
console ontkoppel je in je instellingen op gowithme.club.

## Bouwen vanaf de broncode

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # tests op de computer, geen console nodig
```

## Andere platforms

- **Gemodde consoles:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Officiële accounts:** PlayStation · Steam · Xbox · Nintendo · Discord, op [gowithme.club](https://gowithme.club)

## Ondersteuning

[Ondersteuning via Telegram](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
pull requests zijn welkom.

## Licentie

[MIT](../../LICENSE).

Onofficiële homebrew, niet verbonden aan of goedgekeurd door Sony Interactive
Entertainment. PlayStation en PS5 zijn handelsmerken van hun respectieve
eigenaren.
