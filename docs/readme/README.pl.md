<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: cała historia gier w jednym profilu, z przerobionych konsol PS5, PS3 i Switch oraz z oficjalnych kont PlayStation, Steam, Xbox i Nintendo" width="100%"></a>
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
  <b>Polski</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Najnowsze wydanie" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 z jailbreakiem" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licencja MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

Otwartoźródłowy tracker czasu gry typu homebrew dla PS5 z jailbreakiem. Zapisuje
czas gry, sesje i przegrane godziny w grach na PS5 i PS4 oraz homebrew, a także
trofea, i synchronizuje je z profilem na [gowithme.club](https://gowithme.club).
Konto PSN nie jest potrzebne.

**Wymagania:** PS5 z jailbreakiem i loaderem ELF (Payload Manager lub elfldr) oraz darmowe konto na gowithme.club.<br>
**Przetestowano:** PS5 z oprogramowaniem systemowym 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Profil na gowithme.club z grami na PS5: 208 godzin gry i przegrane godziny w każdej grze" width="100%">
</p>

## Funkcje

- Każda sesja gry z godziną rozpoczęcia, zakończenia i czasem trwania.
- Trofea w grach na PS5 i PS4.
- Sesje rozegrane, gdy payload był zatrzymany, odzyskiwane z dziennika systemu.
- Godziny rozegrane przed instalacją payloadu, dla gier, które nadal są na konsoli.
- Status „gra teraz” na żywo w profilu, dopóki działa payload.
- Działa offline: sesje zostaną wysłane, gdy konsola znów będzie online.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Statystyki tego samego profilu dla PS5: godziny, gry, trofea i platyny, kalendarz aktywności, rekordy i godziny w poszczególnych miesiącach" width="100%">
</p>

## Instalacja

1. Pobierz `gowithme.club_v<version>.elf` z
   [najnowszego wydania](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Uruchom plik w aplikacji Payload Manager. W sekcji „Multimedia” pojawi się
   kafelek gowithme.club.
3. Otwórz kafelek i zeskanuj kod QR telefonem albo wpisz kod na
   [gowithme.club/ps5](https://gowithme.club/ps5). Zaloguj się przez Google,
   Telegram lub Discord; przy pierwszym logowaniu powstanie nowe konto.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Kafelek gowithme.club na konsoli: Połącz konsolę PS5 ze swoim profilem, kod QR i sześciocyfrowy kod" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Kafelek po połączeniu: nazwa profilu oraz godziny, gry i trofea zapisane na tej konsoli PS5" width="49%">
</p>

Plik konfiguracyjny nie jest potrzebny.

## Najczęstsze pytania

**Jak sprawdzić przegrane godziny na PS5 z jailbreakiem?**
Uruchom payload i połącz konsolę ze swoim profilem na gowithme.club. Zobaczysz w
nim godziny i wszystkie sesje każdej gry.

**Czy zapisuje też gry homebrew?**
Tak. Gry homebrew i porty uruchamiane jako aplikacje mają sesje i godziny jak
każda inna gra. W emulatorze czas liczy się dla emulatora, a nie dla
poszczególnych gier w nim. Większość gier homebrew nie ma trofeów.

**Czy trofea działają na PS5 z jailbreakiem?**
Jeśli gra odblokuje trofea na konsoli, payload doda je do profilu gowithme.club.
Sam nie odblokowuje trofeów i niczego nie wysyła do PSN.

**Czy potrzebuję konta PSN?**
Nie. Payload odczytuje aktywność na konsoli i wysyła ją bezpośrednio na gowithme.club.

**Czy robi jailbreak konsoli?**
Nie. Wymaga konsoli, która ma już jailbreak i potrafi uruchamiać payloady ELF.

**Czy musi działać cały czas?**
Nie. Sesje zostają w dzienniku systemu i zostaną odczytane przy następnym
uruchomieniu. To samo dotyczy trofeów.

**Na jednej konsoli gra kilka osób. Do czyjego profilu trafiają gry?**
Gry z każdego profilu konsoli trafiają do profilu na gowithme.club, z którym
ten profil jest połączony. Gry osoby, która połączyła konsolę, trafiają do jej
własnego profilu. Pozostali otwierają kafelek, będąc zalogowani na swoim
profilu konsoli, skanują kod, który się pojawi, i logują się na własne konto.
W lokalnej kooperacji grę dostaje każdy profil zalogowany na konsoli.

**Czy można wyłączyć powiadomienia?**
Tak, przełącznikiem Powiadomienia w Ustawieniach kafelka. Kod do połączenia i
komunikaty o tym, że konsola lub profil nie są połączone, nadal się
wyświetlają.

**Czy mogę używać elfldr?**
Tak, wyślij plik na port 9021. Przy elfldr konsola może nie przekazać payloadowi
nazw profili i wtedy serwis pokazuje profile według ich identyfikatorów.

**Czy działa po restarcie?**
Z Payload Managerem tak: payload uruchamia się po każdym jailbreaku, jeśli
w Ustawieniach kafelka włączony jest Autostart. Z innym loaderem uruchom go
ponownie po każdym jailbreaku albo dodaj do autoloadu tego loadera.

**Czy potrzebuje internetu?**
Do połączenia konsoli tak: musi mieć dostęp do gowithme.club przez HTTP. Jeśli
blokujesz aktualizacje przez DNS, odblokuj gowithme.club. Po połączeniu raporty
czekają w kolejce, gdy konsola jest offline, i zostają wysłane, gdy wróci
do sieci.

**Co jest wysyłane?**
Title ID i nazwa gry, czasy sesji, odblokowane trofea, nazwa profilu konsoli,
nazwa konsoli z jej ustawień, wersja oprogramowania systemowego i anonimowy
identyfikator konsoli, czyli hash jej identyfikatora sprzętowego.

**Jak go zaktualizować?**
Uruchom nowy plik zamiast starego. Konsola pozostanie połączona.

**Jak go usunąć?**
Usuń payload w Payload Managerze albo przestań go uruchamiać, a następnie
zrestartuj konsolę. Potem usuń kafelek gowithme.club w sekcji „Multimedia”
(przycisk opcji, potem Usuń) i usuń `/data/gowithme.club` na konsoli. Konsolę
odłączysz w ustawieniach konta na gowithme.club.

## Kompilacja ze źródeł

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # testy na hoście, konsola niepotrzebna
```

## Inne platformy

- **Przerobione konsole:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Oficjalne konta:** PlayStation · Steam · Xbox · Nintendo · Discord, na [gowithme.club](https://gowithme.club)

## Pomoc

[Pomoc na Telegramie](https://t.me/gowithme_club_support) ·
[Zgłoszenia na GitHubie](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
pull requesty są mile widziane.

## Licencja

[MIT](../../LICENSE).

Nieoficjalne homebrew, niepowiązane z Sony Interactive Entertainment ani przez
nią niezatwierdzone. PlayStation i PS5 są znakami towarowymi odpowiednich
właścicieli.
