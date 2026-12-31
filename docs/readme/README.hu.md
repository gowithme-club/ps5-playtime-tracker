<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: teljes játékos múltad egyetlen profilban, a moddolt PS5, PS3 és Switch konzoloktól a hivatalos PlayStation-, Steam-, Xbox- és Nintendo-fiókokig" width="100%"></a>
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
  <a href="README.nb.md" lang="nb">Norsk</a> ·
  <a href="README.pl.md" lang="pl">Polski</a> ·
  <a href="README.pt-BR.md" lang="pt-BR">Português (Brasil)</a> ·
  <a href="README.tr.md" lang="tr">Türkçe</a> ·
  <a href="README.cs.md" lang="cs">Čeština</a> ·
  <b>Magyar</b> ·
  <a href="README.el.md" lang="el">Ελληνικά</a> ·
  <a href="README.ro.md" lang="ro">Română</a> ·
  <a href="README.th.md" lang="th">ไทย</a> ·
  <a href="README.vi.md" lang="vi">Tiếng Việt</a> ·
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Legújabb kiadás" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Jailbreakelt PS5" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT licenc" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

Nyílt forráskódú homebrew játékidő-követő jailbreakelt PS5-höz. Rögzíti a
játékidőt, a játékmeneteket és a játszott órákat a PS5-, PS4- és homebrew
játékokban, valamint a trófeáidat, majd szinkronizálja őket a
[gowithme.club](https://gowithme.club) profiloddal. Nem kell hozzá PSN-fiók.

**Szükséges:** jailbreakelt PS5 ELF-betöltővel (Payload Manager vagy elfldr), valamint egy ingyenes gowithme.club fiók.<br>
**Tesztelve:** PS5, firmware: 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Egy gowithme.club profil a PS5-játékaival: 208 óra játékidő és az egyes játékokban játszott órák" width="100%">
</p>

## Funkciók

- Minden játékmenet a kezdetével, a végével és a hosszával.
- PS5- és PS4-játékok trófeái.
- A payload leállása alatt játszott játékmenetek, a rendszernaplóból visszanyerve.
- A payload telepítése előtt játszott órák, a konzolon még meglévő játékoknál.
- Élő „most játszik” állapot a profilodon, amíg a payload fut.
- Offline is működik: a játékmeneteket elküldi, amint a konzol újra online.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Ugyanennek a profilnak a PS5-statisztikái: órák, játékok, trófeák és platinák, aktivitási naptár, rekordok és havi órák" width="100%">
</p>

## Telepítés

1. Töltsd le a `gowithme.club_v<version>.elf` fájlt a
   [legújabb kiadásból](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Töltsd be a Payload Managerrel. A Médiafájlok lapon megjelenik a
   gowithme.club alkalmazás.
3. Nyisd meg az alkalmazást, és olvasd be a QR-kódját a telefonoddal, vagy írd
   be a kódot a [gowithme.club/ps5](https://gowithme.club/ps5) oldalon.
   Jelentkezz be Google-, Telegram- vagy Discord-fiókkal; az első
   bejelentkezéskor új fiók jön létre.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="A gowithme.club alkalmazás a konzolon: „Csatold a konzolt a profilodhoz”, QR-kód és hatjegyű kód" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Az alkalmazás csatolás után: a profil neve, valamint az ezen a PS5-ön rögzített órák, játékok és trófeák" width="49%">
</p>

Konfigurációs fájlra nincs szükség.

## GYIK

**Hogyan láthatom a játszott órákat jailbreakelt PS5-ön?**
Futtasd a payloadot, és csatold a konzolt a gowithme.club profilodhoz. Ott
minden játéknál látod az órákat és az összes játékmenetet.

**A homebrew játékokat is rögzíti?**
Igen. Az alkalmazásként futó homebrew játékok és portok játékmeneteit és óráit
ugyanúgy rögzíti, mint bármely más játékét. Emulátorban az idő az emulátorhoz
számít, nem a benne futó egyes játékokhoz. A legtöbb homebrew játékban nincsenek
trófeák.

**Működnek a trófeák jailbreakelt PS5-ön?**
Ha egy játék trófeákat old fel a konzolodon, a payload hozzáadja őket a
gowithme.club profilodhoz. Maga a payload nem old fel trófeákat, és semmit sem
küld a PSN-re.

**Kell PSN-fiók?**
Nem. A payload a konzolon olvassa ki az aktivitást, és közvetlenül a
gowithme.club oldalra küldi.

**Jailbreakeli a konzolt?**
Nem. Olyan konzol kell hozzá, amely már jailbreakelt, és tud ELF-payloadokat
betölteni.

**Folyamatosan futnia kell?**
Nem. A játékmenetek megmaradnak a rendszernaplóban, és a következő indításkor
bekerülnek. Ugyanez igaz a trófeákra.

**Többen játszanak egy konzolon. Kinek a profiljába kerülnek a játékok?**
Minden konzolprofil játékai abba a gowithme.club profilba kerülnek, amelyhez
csatolva van. Aki a konzolt csatolta, annak a játékai a saját profiljába
kerülnek. A többiek a saját konzolprofiljukkal bejelentkezve megnyitják az
alkalmazást, beolvassák a megjelenő kódot, és belépnek a saját fiókjukba.
Helyi kooperatív játéknál a játék minden olyan profilhoz bekerül, amely be van
jelentkezve a konzolon.

**Kikapcsolhatom az értesítéseket?**
Igen, az alkalmazás Beállítások képernyőjén lévő Értesítések kapcsolóval. A
csatolási kód és az arról szóló értesítések, hogy a konzol vagy egy profil
nincs csatolva, továbbra is megjelennek.

**Használhatom az elfldr-t?**
Igen, küldd a fájlt a 9021-es portra. Ilyenkor előfordulhat, hogy a konzol nem
adja át a payloadnak a profilneveket, és az oldal azonosító (id) alapján
mutatja a profilokat.

**Megmarad újraindítás után?**
Payload Managerrel igen: minden jailbreak után elindul, ha a gowithme.club
alkalmazás Beállítások képernyőjén be van kapcsolva az Autoload. Más betöltővel
minden jailbreak után töltsd be újra, vagy vedd fel a betöltő autoload
listájába.

**Kell hozzá internet?**
A konzol csatolásához igen: el kell érnie a gowithme.club oldalt HTTP-n
keresztül. Ha DNS-szűrővel tiltod a frissítéseket, engedélyezd a gowithme.club
elérését. Csatolás után a jelentések sorban várnak, amíg a konzol offline, és
elmennek, amint újra van kapcsolat.

**Mit küld el?**
A játék title ID-ját és nevét, a játékmenetek időpontjait, a megszerzett
trófeákat, a konzolprofil nevét, a konzol beállításokban megadott nevét, a
firmware verzióját és egy anonim konzolazonosítót, ami a hardverazonosító
hash-e.

**Hogyan frissíthetem?**
Töltsd be az új fájlt a régi helyett. A konzol csatolva marad.

**Hogyan távolíthatom el?**
Távolítsd el a payloadot a Payload Managerben, vagy ne töltsd be többé, majd
indítsd újra a konzolt. Ezután töröld a gowithme.club alkalmazást a Médiafájlok
lapról (OPTIONS gomb, majd Törlés), és töröld a `/data/gowithme.club` mappát a
konzolon. A konzolt a gowithme.club oldalon, a beállításaidban tudod
leválasztani.

## Fordítás forráskódból

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # tesztek a számítógépen, konzol nélkül
```

## Más platformok

- **Moddolt konzolok:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Hivatalos fiókok:** PlayStation · Steam · Xbox · Nintendo · Discord, a [gowithme.club](https://gowithme.club) oldalon

## Támogatás

[Támogatás Telegramon](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
szívesen fogadjuk a pull requesteket.

## Licenc

[MIT](../../LICENSE).

Nem hivatalos homebrew, nem áll kapcsolatban a Sony Interactive Entertainment
vállalattal, és az nem is hagyta jóvá. A PlayStation és a PS5 a vonatkozó
tulajdonosaik védjegyei.
