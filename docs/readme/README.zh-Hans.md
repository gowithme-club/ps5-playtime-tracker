<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 playtime tracker。gowithme.club：一份个人资料，记录全部游戏历程，涵盖已越狱或装有自制系统的PS5、PS3和Switch主机，以及PlayStation、Steam、Xbox和Nintendo官方账号" width="100%"></a>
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
  <b>简体中文</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="最新版本" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="已越狱的PS5" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT许可证" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 playtime tracker

一款开源的自制游戏时长追踪器，适用于已越狱的PS5。它会记录PS5和PS4游戏的游戏时长、游玩记录、游玩小时数和奖杯，并同步到你在[gowithme.club](https://gowithme.club)上的个人资料。无需PSN账号。

**运行要求**：已越狱并装有ELF加载器（Payload Manager或elfldr）的PS5，以及一个免费的gowithme.club账号。<br>
**测试环境**：PS5固件13.40。

<p align="center">
  <img src="../../.github/assets/profile.png" alt="gowithme.club个人资料中的PS5游戏：共208小时游戏时长，以及每款游戏的游玩时长" width="100%">
</p>

## 功能

- 每次游玩的开始时间、结束时间和时长。
- PS5游戏的奖杯，从主机的奖杯文件中读取。
- PS4游戏的奖杯，从主机的奖杯通知中读取。
- payload停止期间的游玩记录，从系统日志中恢复。
- 安装payload之前的游玩时长，仅限仍在主机上的游戏。
- payload运行时，个人资料上会实时显示“正在游玩”状态。
- 主机离线时，记录会在主机上排队等待发送。
- “媒体”中的gowithme.club图标：显示验证码和供手机扫描的二维码；关联后显示最近一次同步和你的个人资料。
- 通知和图标页面支持28种语言，跟随主机的语言设置。

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="同一份个人资料的PS5统计数据：游玩时长、游戏数、奖杯和白金奖杯、活动日历、个人纪录和每月游玩时长" width="100%">
</p>

## 安装

1. 从[最新版本](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest)下载`gowithme.club_v<version>.elf`。
2. 用Payload Manager加载该文件。主机会显示六位验证码，“媒体”中也会出现gowithme.club图标。
3. 打开图标，用手机扫描其中的二维码，或在[gowithme.club/ps5](https://gowithme.club/ps5)输入验证码。使用Google、Telegram或Discord登录；首次登录时会自动创建新账号。

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="主机上的gowithme.club图标页面：“将这台PS5关联到个人资料”、二维码和六位验证码" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="关联后的图标页面：个人资料名称，以及这台PS5记录的游玩时长、游戏数和奖杯数" width="49%">
</p>

无需配置文件。

## 常见问题

**如何在已越狱的PS5上记录游戏时长？**
运行这个payload，并用屏幕上显示的验证码将它关联到gowithme.club个人资料。之后，游玩记录、游玩时长和奖杯就会显示在该个人资料上。

**需要PSN账号吗？**
不需要。payload会读取主机上的游玩活动，并直接发送到gowithme.club。

**它能让主机越狱吗？**
不能。它需要一台已经越狱、可以加载ELF payload的主机。

**必须一直运行吗？**
不必。游玩记录会保留在系统日志中，下次启动时会被读取。PS4奖杯通知过一段时间就会消失，所以如果你玩PS4游戏，请定期运行payload。

**一台主机有好几个人玩，游戏会记到谁的个人资料上？**
主机上每个用户的游戏，会记到该用户关联的gowithme.club个人资料上。关联主机的人，游戏会记到自己的个人资料上。其他人需要先用自己的用户登录主机，再打开图标，扫描页面上显示的二维码，然后登录自己的账号。本地合作游玩时，所有登录在主机上的用户都会记录这款游戏。

**可以关闭通知吗？**
可以，使用图标页面“设置”中的通知开关即可。验证码，以及主机或个人资料未关联的提示，仍会照常显示。

**可以用elfldr吗？**
可以，将文件发送到9021端口即可。使用elfldr时，主机可能不会向payload提供用户名，此时网站会以ID显示这些用户。

**重启后还会运行吗？**
使用 Payload Manager 时会。首次运行时，payload 会把自己加入 Payload Manager 的自动加载列表，每次越狱后都会启动。图标页面“设置”中的自动加载开关可以关闭它。使用其他加载器时，每次越狱后都需要重新加载，或者将它添加到该加载器的自动加载列表中。

**需要联网吗？**
关联主机时需要：主机必须能通过HTTP访问gowithme.club。如果你通过DNS屏蔽了更新，请放行gowithme.club。关联后，主机离线期间的记录会排队等待，恢复联网后再发送。

**会发送哪些数据？**
游戏的Title ID和名称、每次游玩的起止时间、已解锁的奖杯、主机用户名、主机设置中的主机名称、固件版本，以及匿名的主机标识符（硬件ID的哈希值）。

**如何卸载？**
不再加载payload，删除“媒体”中的gowithme.club图标（按选项键，然后选择“删除”），再删除主机上的`/data/gowithme.club`。如需解除主机关联，请在gowithme.club的设置中移除这台主机。

## 从源码构建

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # 在电脑上运行测试，无需主机
```

## 其他平台

- **已越狱或装有自制系统的主机**：[PS3 playtime tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch playtime tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **官方账号**：PlayStation · Steam · Xbox · Nintendo · Discord，可在[gowithme.club](https://gowithme.club)上关联

## 支持

[Telegram支持](https://t.me/gowithme_club_support) · [GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) · 欢迎提交Pull Request。

## 许可证

[MIT](../../LICENSE).

非官方自制软件，与Sony Interactive Entertainment无关联，也未获得其认可。PlayStation和PS5是其各自所有者的商标。
