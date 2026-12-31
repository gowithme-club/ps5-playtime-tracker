<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: celá herní historie v jednom profilu, z upravených konzolí PS5, PS3 a Switch i z oficiálních účtů PlayStation, Steam, Xbox a Nintendo" width="100%"></a>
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
  <b>Čeština</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Nejnovější vydání" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 s jailbreakem" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licence MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

Open-source homebrew tracker herního času pro konzoli PS5 s jailbreakem.
Zaznamenává herní čas, herní relace a odehrané hodiny ve hrách pro PS5 a PS4 i v
homebrew hrách, k tomu tvoje trofeje, a vše synchronizuje do tvého profilu na
[gowithme.club](https://gowithme.club). Účet PSN není potřeba.

**Požadavky:** konzole PS5 s jailbreakem a ELF loaderem (Payload Manager nebo elfldr) a bezplatný účet na gowithme.club.<br>
**Testováno na:** firmware PS5 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Profil na gowithme.club s hrami pro PS5: 208 hodin herního času a odehrané hodiny v každé hře" width="100%">
</p>

## Funkce

- Každá herní relace se začátkem, koncem a délkou.
- Trofeje z her pro PS5 a PS4.
- Relace odehrané, když payload neběžel, dohledané v systémovém deníku.
- Hodiny odehrané před instalací payloadu, u her, které jsou na konzoli stále nainstalované.
- Živý stav „právě hraje“ v tvém profilu, dokud payload běží.
- Funguje i offline: relace se odešlou, jakmile je konzole znovu online.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Statistiky stejného profilu pro PS5: hodiny, hry, trofeje a platiny, kalendář aktivity, rekordy a hodiny po měsících" width="100%">
</p>

## Instalace

1. Stáhni `gowithme.club_v<version>.elf`
   z [nejnovějšího vydání](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Načti ho v aplikaci Payload Manager. V sekci Média (Media) se objeví
   dlaždice gowithme.club.
3. Otevři dlaždici a naskenuj její QR kód telefonem, nebo zadej kód na
   [gowithme.club/ps5](https://gowithme.club/ps5). Přihlas se přes Google,
   Telegram nebo Discord; při prvním přihlášení se vytvoří nový účet.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Dlaždice gowithme.club na konzoli: „Propoj konzoli PS5 se svým profilem“, QR kód a šestimístný kód" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Dlaždice po propojení: jméno profilu a hodiny, hry a trofeje zaznamenané na této konzoli PS5" width="49%">
</p>

Žádný konfigurační soubor není potřeba.

## Časté dotazy

**Jak zjistím odehrané hodiny na konzoli PS5 s jailbreakem?**
Spusť payload a propoj konzoli se svým profilem na gowithme.club. Uvidíš v něm
hodiny a všechny relace každé hry.

**Zaznamenává i homebrew hry?**
Ano. Homebrew hry a porty, které běží jako aplikace, mají relace a hodiny jako
každá jiná hra. V emulátoru se čas počítá emulátoru, ne jednotlivým hrám v něm.
Většina homebrew her nemá trofeje.

**Fungují na konzoli PS5 s jailbreakem trofeje?**
Když hra na tvé konzoli odemkne trofeje, payload je přidá do tvého profilu na
gowithme.club. Sám trofeje neodemyká a do PSN nic neposílá.

**Potřebuju účet PSN?**
Ne. Payload čte aktivitu přímo na konzoli a posílá ji rovnou na gowithme.club.

**Udělá na konzoli jailbreak?**
Ne. Potřebuje konzoli, která už jailbreak má a umí načítat ELF payloady.

**Musí běžet pořád?**
Ne. Relace zůstávají v systémovém deníku a payload si je načte při příštím
spuštění. Stejně tak trofeje.

**Na jedné konzoli hraje víc lidí. Do čího profilu se hry zapíšou?**
Hry každého profilu na konzoli se zapisují do profilu na gowithme.club, se
kterým je propojený. Kdo konzoli propojil, má hry ve svém profilu. Ostatní
otevřou dlaždici, když jsou na konzoli přihlášení pod svým profilem, naskenují
kód, který ukáže, a přihlásí se ke svému účtu. V lokálním co-opu se hra zapíše
každému profilu, který je na konzoli přihlášený.

**Dají se oznámení vypnout?**
Ano, přepínačem Oznámení v Nastavení na dlaždici. Kód pro propojení a
upozornění, že konzole nebo profil nejsou propojené, se zobrazují dál.

**Můžu použít elfldr?**
Ano, pošli soubor na port 9021. Pod elfldr konzole nemusí payloadu předat jména
profilů a web pak profily zobrazí podle jejich ID.

**Přežije restart?**
S Payload Managerem ano: spustí se po každém jailbreaku, pokud je v Nastavení
na dlaždici zapnutý Autostart. S jiným loaderem ho po každém jailbreaku načti
znovu, nebo ho přidej do jeho automatického spouštění (autoload).

**Potřebuje internet?**
K propojení konzole ano: musí se přes HTTP spojit s gowithme.club. Pokud
blokuješ aktualizace přes DNS, povol gowithme.club. Po propojení záznamy čekají
ve frontě, dokud je konzole offline, a odešlou se, jakmile bude zase online.

**Co odesílá?**
Title ID a název hry, časy relací, získané trofeje, jméno profilu na konzoli,
název konzole z jejího nastavení, verzi firmwaru a anonymní identifikátor
konzole: hash jejího hardwarového ID.

**Jak ho aktualizovat?**
Načti nový soubor místo starého. Konzole zůstane propojená.

**Jak ho odstranit?**
Odeber payload v Payload Manageru nebo ho přestaň načítat. Pak restartuj konzoli
a smaž dlaždici gowithme.club v sekci Média (Media): tlačítko Options, pak
Odstranit (Delete). Na konzoli smaž i `/data/gowithme.club`. Konzoli odpojíš
v nastavení svého účtu na gowithme.club.

## Sestavení ze zdrojového kódu

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # testy na počítači, bez konzole
```

## Další platformy

- **Upravené konzole:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Oficiální účty:** PlayStation · Steam · Xbox · Nintendo · Discord, na [gowithme.club](https://gowithme.club)

## Podpora

[Podpora přes Telegram](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
pull requesty vítáme.

## Licence

[MIT](../../LICENSE).

Neoficiální homebrew bez vazby na společnost Sony Interactive Entertainment
a bez jejího schválení. PlayStation a PS5 jsou ochranné známky příslušných
vlastníků.
