<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 playtime tracker. gowithme.club: tot istoricul tău de jocuri într-un profil, de pe console PS5, PS3 și Switch modate și din conturi oficiale PlayStation, Steam, Xbox și Nintendo" width="100%"></a>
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
  <a href="README.hu.md" lang="hu">Magyar</a> ·
  <a href="README.el.md" lang="el">Ελληνικά</a> ·
  <b>Română</b> ·
  <a href="README.th.md" lang="th">ไทย</a> ·
  <a href="README.vi.md" lang="vi">Tiếng Việt</a> ·
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Ultima versiune" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 cu jailbreak" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licență MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 playtime tracker

Un tracker homebrew open-source pentru timpul de joc pe un PS5 cu jailbreak.
Înregistrează timpul de joc, sesiunile de joc, orele jucate și trofeele din
jocurile PS5 și PS4 și le sincronizează cu profilul tău de pe
[gowithme.club](https://gowithme.club). Nu ai nevoie de cont PSN.

**Cerințe:** un PS5 cu jailbreak, cu un loader ELF (Payload Manager sau elfldr), și un cont gratuit pe gowithme.club.<br>
**Testat pe:** PS5 cu firmware 13.40.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Un profil pe gowithme.club cu jocurile sale de PS5: 208 ore de joc și orele jucate în fiecare joc" width="100%">
</p>

## Funcții

- Fiecare sesiune de joc, cu începutul, sfârșitul și durata ei.
- Trofeele jocurilor PS5, citite din fișierele de trofee ale consolei.
- Trofeele jocurilor PS4, citite din notificările de trofee ale consolei.
- Sesiunile jucate cât timp payloadul era oprit, recuperate din jurnalul
  sistemului.
- Orele jucate înainte de instalarea payloadului, pentru jocurile aflate încă pe consolă.
- Starea „joacă acum” în timp real pe profilul tău, cât timp rulează payloadul.
- Rapoartele așteaptă la coadă pe consolă cât timp aceasta e offline.
- Aplicația gowithme.club în Media: codul de legare cu un cod QR pentru
  telefon, iar după legare, ultimul raport și profilul tău.
- Notificările și aplicația în 28 de limbi, în limba consolei.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Statisticile aceluiași profil pentru PS5: ore, jocuri, trofee și platine, un calendar de activitate, recorduri și ore pe luni" width="100%">
</p>

## Instalare

1. Descarcă `gowithme.club_v<version>.elf` din
   [ultima versiune](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Lansează-l din Payload Manager. Consola afișează un cod din șase cifre,
   iar în Media apare aplicația gowithme.club.
3. Deschide aplicația și scanează codul QR cu telefonul sau introdu codul pe
   [gowithme.club/ps5](https://gowithme.club/ps5). Conectează-te cu Google,
   Telegram sau Discord; la prima conectare se creează un cont nou.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Aplicația gowithme.club pe consolă: „Leagă acest PS5 la profilul tău”, un cod QR și un cod din șase cifre" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Aplicația după legare: numele profilului, orele, jocurile și trofeele înregistrate pe acest PS5" width="49%">
</p>

Nu ai nevoie de fișier de configurare.

## Întrebări frecvente

**Cum urmăresc timpul de joc pe un PS5 cu jailbreak?**
Lansează acest payload și leagă-l la un profil de pe gowithme.club cu codul de
pe ecran. Sesiunile, orele și trofeele apar apoi în profil.

**Am nevoie de un cont PSN?**
Nu. Payloadul citește activitatea de pe consolă și o trimite direct pe gowithme.club.

**Face jailbreak consolei?**
Nu. Funcționează doar pe o consolă care are deja jailbreak și poate încărca
payloaduri ELF.

**Trebuie să ruleze tot timpul?**
Nu. Sesiunile rămân în jurnalul sistemului și sunt preluate la următoarea
pornire. Notificările de trofee PS4 dispar după o vreme, așa că lansează
payloadul regulat dacă joci jocuri PS4.

**Pe o consolă joacă mai multe persoane. În ce profil ajung jocurile?**
Jocurile fiecărui profil de pe consolă ajung în profilul de pe gowithme.club la
care e legat acesta. Cel care a legat consola își primește jocurile în propriul
profil. Ceilalți deschid aplicația din propriul profil de pe consolă, scanează
codul afișat și se conectează la contul lor. În co-op local, jocul ajunge la
toate profilurile conectate pe consolă.

**Pot dezactiva notificările?**
Da, din comutatorul Notificări din Setările aplicației. Codul de legare și
mesajele care anunță că consola sau un profil nu e legat apar în continuare.

**Pot folosi elfldr?**
Da, trimite fișierul pe portul 9021. Cu elfldr, se poate întâmpla ca consola
să nu-i dea payloadului numele profilurilor, iar atunci site-ul afișează
profilurile după ID.

**Rămâne activ după repornire?**
Cu Payload Manager, da: la prima rulare, payloadul se adaugă singur la rularea
automată din Payload Manager și pornește după fiecare jailbreak. Comutatorul
Pornire automată din Setările aplicației oprește asta. Cu alt loader,
lansează-l din nou după fiecare jailbreak sau adaugă-l la pornirea automată
(autoload) a acelui loader.

**Are nevoie de internet?**
Pentru legarea consolei, da: trebuie să poată accesa gowithme.club prin HTTP.
Dacă blochezi actualizările prin DNS, permite accesul la gowithme.club. După
legare, cât timp consola e offline, rapoartele așteaptă la coadă și pleacă
de îndată ce revine conexiunea.

**Ce trimite?**
Title ID-ul și numele jocului, începutul și sfârșitul sesiunilor, trofeele
deblocate, numele profilului de pe consolă, numele consolei din setări,
versiunea de firmware și un identificator anonim al consolei: un hash al ID-ului
ei hardware.

**Cum îl dezinstalez?**
Nu mai lansa payloadul, șterge aplicația gowithme.club din Media cu butonul
OPTIONS și opțiunea Ștergere (Delete), apoi șterge `/data/gowithme.club` de pe
consolă. Ca să anulezi legarea consolei, șterge-o din setările tale de pe
gowithme.club.

## Compilare din cod sursă

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # teste pe computer, fără consolă
```

## Alte platforme

- **Console modate:** [PS3 playtime tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch playtime tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Conturi oficiale:** PlayStation · Steam · Xbox · Nintendo · Discord, pe [gowithme.club](https://gowithme.club)

## Asistență

[Asistență pe Telegram](https://t.me/gowithme_club_support) ·
[Issues pe GitHub](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
orice pull request e binevenit.

## Licență

[MIT](../../LICENSE).

Homebrew neoficial, fără legătură cu Sony Interactive Entertainment și neaprobat
de aceasta. PlayStation și PS5 sunt mărci comerciale ale proprietarilor lor.
