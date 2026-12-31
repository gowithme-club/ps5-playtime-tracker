<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: tot istoricul tău de jocuri într-un profil, de pe console PS5, PS3 și Switch modate și din conturi oficiale PlayStation, Steam, Xbox și Nintendo" width="100%"></a>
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

# PS5 Playtime Tracker

Un tracker homebrew open-source pentru timpul de joc pe un PS5 cu jailbreak.
Înregistrează timpul de joc, sesiunile de joc și orele jucate în jocurile PS5,
PS4 și homebrew, precum și trofeele tale, și le sincronizează cu profilul tău de
pe [gowithme.club](https://gowithme.club). Nu ai nevoie de cont PSN.

**Cerințe:** un PS5 cu jailbreak, cu un loader ELF (Payload Manager sau elfldr), și un cont gratuit pe gowithme.club.<br>
**Testat pe:** PS5 cu firmware 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Un profil pe gowithme.club cu jocurile sale de PS5: 208 ore de joc și orele jucate în fiecare joc" width="100%">
</p>

## Funcții

- Fiecare sesiune de joc, cu începutul, sfârșitul și durata ei.
- Trofeele jocurilor PS5 și PS4.
- Sesiunile jucate cât timp payloadul era oprit, recuperate din jurnalul
  sistemului.
- Orele jucate înainte de instalarea payloadului, pentru jocurile aflate încă pe consolă.
- Starea „joacă acum” în timp real pe profilul tău, cât timp rulează payloadul.
- Funcționează offline: sesiunile sunt trimise când consola revine online.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Statisticile aceluiași profil pentru PS5: ore, jocuri, trofee și platine, un calendar de activitate, recorduri și ore pe luni" width="100%">
</p>

## Instalare

1. Descarcă `gowithme.club_v<version>.elf` din
   [ultima versiune](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Lansează-l din Payload Manager. În „Fișiere media” apare aplicația
   gowithme.club.
3. Deschide aplicația și scanează codul QR cu telefonul sau introdu codul pe
   [gowithme.club/ps5](https://gowithme.club/ps5). Conectează-te cu Google,
   Telegram sau Discord; la prima conectare se creează un cont nou.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Aplicația gowithme.club pe consolă: „Leagă acest PS5 la profilul tău”, un cod QR și un cod din șase cifre" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Aplicația după legare: numele profilului, orele, jocurile și trofeele înregistrate pe acest PS5" width="49%">
</p>

Nu ai nevoie de fișier de configurare.

## Întrebări frecvente

**Cum văd orele jucate pe un PS5 cu jailbreak?**
Lansează payloadul și leagă consola la profilul tău gowithme.club. Acolo vezi
orele și toate sesiunile fiecărui joc.

**Înregistrează și jocurile homebrew?**
Da. Jocurile homebrew și porturile care rulează ca aplicații primesc sesiuni și
ore ca orice alt joc. Într-un emulator, timpul se contorizează pentru emulator,
nu pentru fiecare joc din el. Majoritatea jocurilor homebrew nu au trofee.

**Funcționează trofeele pe un PS5 cu jailbreak?**
Dacă un joc deblochează trofee pe consola ta, payloadul le adaugă în profilul
tău gowithme.club. El nu deblochează singur trofee și nu trimite nimic către
PSN.

**Am nevoie de un cont PSN?**
Nu. Payloadul citește activitatea de pe consolă și o trimite direct pe gowithme.club.

**Face jailbreak consolei?**
Nu. Funcționează doar pe o consolă care are deja jailbreak și poate încărca
payloaduri ELF.

**Trebuie să ruleze tot timpul?**
Nu. Sesiunile rămân în jurnalul sistemului și sunt preluate la următoarea
pornire. La fel și trofeele.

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
Cu Payload Manager, da: pornește după fiecare jailbreak dacă opțiunea Pornire
automată e activată în Setările aplicației gowithme.club. Cu alt loader,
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

**Cum îl actualizez?**
Lansează fișierul nou în locul celui vechi. Consola rămâne legată.

**Cum îl dezinstalez?**
Șterge payloadul din Payload Manager sau nu-l mai lansa, apoi repornește
consola. După aceea șterge aplicația gowithme.club din „Fișiere media” cu
butonul OPTIONS și opțiunea Ștergere (Delete) și șterge `/data/gowithme.club` de
pe consolă. Ca să anulezi legarea consolei, deconecteaz-o din setările tale de
pe gowithme.club.

## Compilare din cod sursă

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # teste pe computer, fără consolă
```

## Alte platforme

- **Console modate:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Conturi oficiale:** PlayStation · Steam · Xbox · Nintendo · Discord, pe [gowithme.club](https://gowithme.club)

## Asistență

[Asistență pe Telegram](https://t.me/gowithme_club_support) ·
[Issues pe GitHub](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
orice pull request e binevenit.

## Licență

[MIT](../../LICENSE).

Homebrew neoficial, fără legătură cu Sony Interactive Entertainment și neaprobat
de aceasta. PlayStation și PS5 sunt mărci comerciale ale proprietarilor lor.
