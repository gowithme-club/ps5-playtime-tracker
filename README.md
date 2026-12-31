<p align="center">
  <a href="https://gowithme.club"><img src=".github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: your whole gaming history in one profile, from jailbroken PS5, PS3 and Switch consoles and official PlayStation, Steam, Xbox and Nintendo accounts" width="100%"></a>
</p>

<p align="center">
  <b>English</b> ·
  <a href="docs/readme/README.ru.md" lang="ru">Русский</a> ·
  <a href="docs/readme/README.ja.md" lang="ja">日本語</a> ·
  <a href="docs/readme/README.fr.md" lang="fr">Français</a> ·
  <a href="docs/readme/README.es.md" lang="es">Español</a> ·
  <a href="docs/readme/README.de.md" lang="de">Deutsch</a> ·
  <a href="docs/readme/README.it.md" lang="it">Italiano</a> ·
  <a href="docs/readme/README.nl.md" lang="nl">Nederlands</a> ·
  <a href="docs/readme/README.pt.md" lang="pt">Português (Portugal)</a> ·
  <a href="docs/readme/README.ko.md" lang="ko">한국어</a> ·
  <a href="docs/readme/README.zh-Hant.md" lang="zh-Hant">繁體中文</a> ·
  <a href="docs/readme/README.zh-Hans.md" lang="zh-Hans">简体中文</a> ·
  <a href="docs/readme/README.fi.md" lang="fi">Suomi</a> ·
  <a href="docs/readme/README.sv.md" lang="sv">Svenska</a> ·
  <a href="docs/readme/README.da.md" lang="da">Dansk</a> ·
  <a href="docs/readme/README.nb.md" lang="nb">Norsk</a> ·
  <a href="docs/readme/README.pl.md" lang="pl">Polski</a> ·
  <a href="docs/readme/README.pt-BR.md" lang="pt-BR">Português (Brasil)</a> ·
  <a href="docs/readme/README.tr.md" lang="tr">Türkçe</a> ·
  <a href="docs/readme/README.cs.md" lang="cs">Čeština</a> ·
  <a href="docs/readme/README.hu.md" lang="hu">Magyar</a> ·
  <a href="docs/readme/README.el.md" lang="el">Ελληνικά</a> ·
  <a href="docs/readme/README.ro.md" lang="ro">Română</a> ·
  <a href="docs/readme/README.th.md" lang="th">ไทย</a> ·
  <a href="docs/readme/README.vi.md" lang="vi">Tiếng Việt</a> ·
  <a href="docs/readme/README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="docs/readme/README.uk.md" lang="uk">Українська</a> ·
  <a href="docs/readme/README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Latest release" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Jailbroken PS5" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="LICENSE"><img alt="MIT license" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

An open-source homebrew playtime tracker for a jailbroken PS5. It records play
time, play sessions and hours played in PS5, PS4 and homebrew games, along with
your trophies, and syncs them to your [gowithme.club](https://gowithme.club)
profile. No PSN account needed.

**Requires:** a jailbroken PS5 with an ELF loader (Payload Manager or elfldr) and a free gowithme.club account.<br>
**Tested on:** PS5 firmware 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src=".github/assets/profile.png" alt="A gowithme.club profile showing its PS5 games: 208 hours of playtime and the hours played in each game" width="100%">
</p>

## Features

- Every play session with its start, end and length.
- Trophies for PS5 and PS4 games.
- Sessions played while the payload was stopped, recovered from the system journal.
- Hours played before the payload was installed, for the games still on the console.
- Live “playing now” status on your profile while the payload runs.
- Works offline: sessions are sent once the console is back online.

<p align="center">
  <img src=".github/assets/profile-stats.png" alt="The same profile's statistics for PS5: hours, games, trophies and platinums, an activity calendar, records and hours by month" width="100%">
</p>

## Install

1. Download `gowithme.club_v<version>.elf` from the
   [latest release](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Load it with Payload Manager. The gowithme.club tile appears in Media.
3. Open the tile and scan its QR code with your phone, or enter the code at
   [gowithme.club/ps5](https://gowithme.club/ps5). Sign in with Google,
   Telegram or Discord; a new account is created on first sign-in.

<p align="center">
  <img src=".github/assets/tile-code.png" alt="The gowithme.club tile on the console: Link this PS5 to your profile, a QR code and a six-digit code" width="49%">
  <img src=".github/assets/tile-linked.png" alt="The tile after linking: the profile name, hours, games and trophies recorded on this PS5" width="49%">
</p>

No config file is needed.

## FAQ

**How can I see hours played on a jailbroken PS5?**
Load the payload and link the console to your gowithme.club profile. It shows
the hours and every session for each game.

**Does it track homebrew games?**
Yes. Homebrew games and ports that run as apps get sessions and hours like any
other game. In an emulator, the time counts for the emulator, not for each game
inside it. Most homebrew has no trophies.

**Do trophies work on a jailbroken PS5?**
If a game unlocks trophies on your console, the payload adds them to your
gowithme.club profile. It doesn't unlock trophies itself and sends nothing to
PSN.

**Do I need a PSN account?**
No. The payload reads activity on the console and sends it to gowithme.club directly.

**Does it jailbreak the console?**
No. It needs a console that is already jailbroken and can load ELF payloads.

**Does it have to run all the time?**
No. Sessions stay in the system journal and are picked up on the next start.
Trophies are picked up too.

**Several people play on one console. Whose profile gets the games?**
Each console profile's games go to the gowithme.club profile it is linked to.
The person who linked the console gets their own profile. Anyone else opens
the tile while signed in to their profile, scans the code it shows and signs
in to their own account. In local co-op every profile signed in on the
console gets the game.

**Can I turn off the notifications?**
Yes, with the Notifications switch in the tile's Settings. The pairing code and
the notices that the console or a profile isn't linked still show.

**Can I use elfldr?**
Yes, send the file to port 9021. Under elfldr the console may not give the
payload profile names, and the site then shows profiles by their id.

**Does it survive a reboot?**
With Payload Manager, yes: it starts after every jailbreak when Autoload is on
in the tile's Settings. With another loader, load it again after each jailbreak
or add it to the loader's autoload.

**Does it need internet?**
To link the console, yes: it has to reach gowithme.club over HTTP. If you
block updates through DNS, let gowithme.club through. Once linked, reports
wait in a queue while the console is offline and go out once it is back.

**What does it send?**
The game's title ID and name, session times, unlocked trophies, the console
profile name, the console's name from its settings, its firmware version and
an anonymous console identifier, a hash of its hardware id.

**How do I update it?**
Load the new file in place of the old one. The console stays linked.

**How do I remove it?**
Remove the payload in Payload Manager, or stop loading it, and restart the
console. Then delete the gowithme.club tile in Media (Options, then Delete) and
`/data/gowithme.club` on the console. To unlink the console, disconnect it in
your gowithme.club settings.

## Build from source

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # host tests, no console needed
```

## Other platforms

- **Jailbroken consoles:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Official accounts:** PlayStation · Steam · Xbox · Nintendo · Discord, on [gowithme.club](https://gowithme.club)

## Support

[Telegram support](https://t.me/gowithme_club_support) ·
[GitHub issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
pull requests are welcome.

## License

[MIT](LICENSE).

Unofficial homebrew, not affiliated with or endorsed by Sony Interactive
Entertainment. PlayStation and PS5 are trademarks of their respective owners.
