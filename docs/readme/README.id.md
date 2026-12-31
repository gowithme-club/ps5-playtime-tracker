<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: seluruh riwayat game Anda dalam satu profil, dari konsol PS5, PS3, dan Switch yang dimodifikasi serta akun resmi PlayStation, Steam, Xbox, dan Nintendo" width="100%"></a>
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
  <a href="README.ro.md" lang="ro">Română</a> ·
  <a href="README.th.md" lang="th">ไทย</a> ·
  <a href="README.vi.md" lang="vi">Tiếng Việt</a> ·
  <b>Bahasa Indonesia</b> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Rilis terbaru" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 yang sudah di-jailbreak" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Lisensi MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

Pelacak waktu bermain homebrew open source untuk PS5 yang sudah di-jailbreak.
Pelacak ini mencatat waktu bermain, sesi bermain, dan jam bermain di game PS5,
PS4, dan homebrew, serta trofi Anda, lalu menyinkronkannya ke profil Anda di
[gowithme.club](https://gowithme.club). Tidak perlu akun PSN.

**Persyaratan:** PS5 yang sudah di-jailbreak dengan ELF loader (Payload Manager atau elfldr) dan akun gowithme.club gratis.<br>
**Diuji pada:** firmware PS5 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Profil gowithme.club yang menampilkan game PS5: 208 jam waktu bermain dan jam bermain di setiap game" width="100%">
</p>

## Fitur

- Setiap sesi bermain dengan waktu mulai, waktu selesai, dan durasinya.
- Trofi game PS5 dan PS4.
- Sesi yang dimainkan saat payload tidak berjalan dipulihkan dari jurnal sistem.
- Jam bermain sebelum payload dipasang, untuk game yang masih ada di konsol.
- Status “sedang bermain” secara real-time di profil Anda selama payload berjalan.
- Berfungsi saat offline: sesi dikirim begitu konsol kembali online.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Statistik PS5 dari profil yang sama: jam, game, trofi dan platinum, kalender aktivitas, rekor, serta jam per bulan" width="100%">
</p>

## Instalasi

1. Unduh `gowithme.club_v<version>.elf` dari
   [rilis terbaru](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Jalankan file tersebut dengan Payload Manager. Aplikasi gowithme.club muncul
   di Media.
3. Buka aplikasi tersebut, lalu pindai kode QR dengan ponsel atau masukkan kode
   di [gowithme.club/ps5](https://gowithme.club/ps5). Masuk dengan Google,
   Telegram, atau Discord; akun baru dibuat saat pertama kali masuk.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Aplikasi gowithme.club di konsol: “Tautkan PS5 ini ke profil Anda”, kode QR, dan kode enam digit" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Aplikasi setelah konsol tertaut: nama profil, serta jam, game, dan trofi yang tercatat di PS5 ini" width="49%">
</p>

Tidak perlu file konfigurasi.

## Pertanyaan umum

**Bagaimana cara melihat jam bermain di PS5 yang sudah di-jailbreak?**
Jalankan payload dan tautkan konsol ke profil gowithme.club Anda. Profil
menampilkan jam bermain dan semua sesi setiap game.

**Apakah game homebrew juga dicatat?**
Ya. Game homebrew dan port yang berjalan sebagai aplikasi mendapat sesi dan jam
bermain seperti game lainnya. Di emulator, waktu dihitung untuk emulatornya,
bukan untuk setiap game di dalamnya. Sebagian besar game homebrew tidak punya
trofi.

**Apakah trofi berfungsi di PS5 yang sudah di-jailbreak?**
Jika sebuah game membuka trofi di konsol Anda, payload menambahkannya ke profil
gowithme.club Anda. Payload tidak membuka trofi sendiri dan tidak mengirim apa
pun ke PSN.

**Apakah perlu akun PSN?**
Tidak. Payload membaca aktivitas di konsol dan mengirimkannya langsung ke
gowithme.club.

**Apakah payload ini men-jailbreak konsol?**
Tidak. Payload ini memerlukan konsol yang sudah di-jailbreak dan bisa
menjalankan payload ELF.

**Apakah payload harus terus berjalan?**
Tidak. Sesi tetap tersimpan di jurnal sistem dan diambil saat payload dijalankan
lagi. Begitu juga trofi.

**Beberapa orang bermain di satu konsol. Game masuk ke profil siapa?**
Game dari setiap profil konsol masuk ke profil gowithme.club yang tertaut
dengannya. Orang yang menautkan konsol mendapatkan profilnya sendiri. Pengguna
lain cukup membuka aplikasi saat masuk dengan profil konsolnya, memindai kode
yang ditampilkan, lalu masuk ke akunnya sendiri. Dalam co-op lokal, game
tercatat untuk setiap profil yang sedang masuk di konsol.

**Bisakah saya mematikan notifikasi?**
Bisa, dengan sakelar Notifikasi di Pengaturan aplikasi. Kode penautan dan
pemberitahuan bahwa konsol atau profil belum tertaut tetap ditampilkan.

**Bisakah saya memakai elfldr?**
Bisa, kirim file ke port 9021. Jika dijalankan lewat elfldr, konsol mungkin
tidak memberikan nama profil ke payload, sehingga situs menampilkan profil
berdasarkan ID-nya.

**Apakah payload tetap berjalan setelah konsol di-restart?**
Dengan Payload Manager, ya: payload berjalan setiap kali selesai jailbreak jika
sakelar Mulai otomatis aktif di Pengaturan aplikasi gowithme.club. Dengan loader
lain, jalankan lagi setiap kali selesai jailbreak, atau tambahkan ke daftar
autoload loader tersebut.

**Apakah perlu internet?**
Untuk menautkan konsol, ya: konsol harus bisa terhubung ke gowithme.club lewat
HTTP. Jika Anda memblokir pembaruan lewat DNS, izinkan gowithme.club. Setelah
konsol tertaut, laporan menunggu dalam antrean selama konsol offline dan
dikirim saat konsol kembali online.

**Data apa saja yang dikirim?**
Title ID dan nama game, waktu sesi, trofi yang diraih, nama profil konsol, nama
konsol dari pengaturannya, versi firmware, dan pengenal konsol anonim berupa
hash dari ID perangkat kerasnya.

**Bagaimana cara memperbaruinya?**
Jalankan file baru sebagai pengganti file lama. Konsol tetap tertaut.

**Bagaimana cara menghapusnya?**
Hapus payload di Payload Manager, atau berhenti menjalankannya, lalu restart
konsol. Setelah itu, hapus aplikasi gowithme.club di Media: tekan Options, lalu
pilih Hapus (Delete). Hapus juga `/data/gowithme.club` di konsol. Untuk
menghapus tautan konsol, putuskan koneksinya di pengaturan akun Anda di
gowithme.club.

## Build dari kode sumber

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # tes di komputer, tanpa konsol
```

## Platform lain

- **Konsol yang dimodifikasi:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Akun resmi:** PlayStation · Steam · Xbox · Nintendo · Discord, di [gowithme.club](https://gowithme.club)

## Dukungan

[Dukungan di Telegram](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
pull request dipersilakan.

## Lisensi

[MIT](../../LICENSE).

Homebrew tidak resmi, tidak berafiliasi dengan maupun didukung oleh Sony
Interactive Entertainment. PlayStation dan PS5 adalah merek dagang dari
pemiliknya masing-masing.
