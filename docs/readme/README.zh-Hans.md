<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker。gowithme.club：一份个人资料，记录全部游戏历程，涵盖已越狱或装有自制系统的PS5、PS3和Switch主机，以及PlayStation、Steam、Xbox和Nintendo官方账号" width="100%"></a>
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

# PS5 Playtime Tracker

一款开源的自制游戏时长追踪器，适用于已越狱的PS5。它会记录PS5、PS4和自制（homebrew）游戏的游戏时长、游玩记录和游玩小时数，以及你的奖杯，并同步到你在[gowithme.club](https://gowithme.club)上的个人资料。无需PSN账号。

**运行要求**：已越狱并装有ELF加载器（Payload Manager或elfldr）的PS5，以及一个免费的gowithme.club账号。<br>
**测试环境**：PS5固件8.40、9.60、10.01、11.60、13.40、13.60、14.42。

<p align="center">
  <img src="../../.github/assets/profile.png" alt="gowithme.club个人资料中的PS5游戏：共208小时游戏时长，以及每款游戏的游玩时长" width="100%">
</p>

## 功能

- 每次游玩的开始时间、结束时间和时长。
- PS5和PS4游戏的奖杯。
- payload停止期间的游玩记录，从系统日志中恢复。
- 安装payload之前的游玩时长，仅限仍在主机上的游戏。
- payload运行时，个人资料上会实时显示“正在游玩”状态。
- 离线也能用：主机恢复联网后会发送游玩记录。

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="同一份个人资料的PS5统计数据：游玩时长、游戏数、奖杯和白金奖杯、活动日历、个人纪录和每月游玩时长" width="100%">
</p>

## 安装

1. 从[最新版本](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest)下载`gowithme.club_v<version>.elf`。
2. 用Payload Manager加载该文件。“媒体”中会出现gowithme.club图标。
3. 打开图标，用手机扫描其中的二维码，或在[gowithme.club/ps5](https://gowithme.club/ps5)输入验证码。使用Google、Telegram或Discord登录；首次登录时会自动创建新账号。

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="主机上的gowithme.club图标页面：“将这台PS5关联到个人资料”、二维码和六位验证码" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="关联后的图标页面：个人资料名称，以及这台PS5记录的游玩时长、游戏数和奖杯数" width="49%">
</p>

无需配置文件。

## 常见问题

**如何查看已越狱PS5上的游戏时长？**
运行payload，并将主机关联到你的gowithme.club个人资料。个人资料会显示每款游戏的时长和每次游玩记录。

**也会记录自制（homebrew）游戏吗？**
会。以应用形式运行的自制游戏和移植版，会像其他游戏一样记录游玩和时长。使用模拟器时，时间计入模拟器，而不是其中的每款游戏。大多数自制游戏没有奖杯。

**已越狱的PS5上能获得奖杯吗？**
如果游戏在你的主机上解锁了奖杯，payload会把它们添加到你的gowithme.club个人资料。payload本身不会解锁奖杯，也不会向PSN发送任何内容。

**需要PSN账号吗？**
不需要。payload会读取主机上的游玩活动，并直接发送到gowithme.club。

**它能让主机越狱吗？**
不能。它需要一台已经越狱、可以加载ELF payload的主机。

**必须一直运行吗？**
不必。游玩记录会保留在系统日志中，下次启动时会被读取。奖杯也是如此。

**一台主机有好几个人玩，游戏会记到谁的个人资料上？**
主机上每个用户的游戏，会记到该用户关联的gowithme.club个人资料上。关联主机的人，游戏会记到自己的个人资料上。其他人需要先用自己的用户登录主机，再打开图标，扫描页面上显示的二维码，然后登录自己的账号。本地合作游玩时，所有登录在主机上的用户都会记录这款游戏。

**可以关闭通知吗？**
可以，使用图标页面“设置”中的通知开关即可。验证码，以及主机或个人资料未关联的提示，仍会照常显示。

**可以用elfldr吗？**
可以，将文件发送到9021端口即可。使用elfldr时，主机可能不会向payload提供用户名，此时网站会以ID显示这些用户。

**重启后还会运行吗？**
使用 Payload Manager 时会。只要图标页面“设置”中的自动加载已开启，每次越狱后都会启动。使用其他加载器时，每次越狱后都需要重新加载，或者将它添加到该加载器的自动加载列表中。

**需要联网吗？**
关联主机时需要：主机必须能通过HTTP访问gowithme.club。如果你通过DNS屏蔽了更新，请放行gowithme.club。关联后，主机离线期间的记录会排队等待，恢复联网后再发送。

**会发送哪些数据？**
游戏的Title ID和名称、每次游玩的起止时间、已解锁的奖杯、主机用户名、主机设置中的主机名称、固件版本，以及匿名的主机标识符（硬件ID的哈希值）。

**如何更新？**
用新文件代替旧文件加载即可。主机会保持关联。

**如何卸载？**
在Payload Manager中移除payload，或不再加载它，然后重启主机。之后删除“媒体”中的gowithme.club图标（按选项键，然后选择“删除”），再删除主机上的`/data/gowithme.club`。如需解除主机关联，请前往gowithme.club的设置，断开这台主机的连接。

## 从源码构建

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # 在电脑上运行测试，无需主机
```

## 其他平台

- **已越狱或装有自制系统的主机**：[PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **官方账号**：PlayStation · Steam · Xbox · Nintendo · Discord，可在[gowithme.club](https://gowithme.club)上关联

## 支持

[Telegram支持](https://t.me/gowithme_club_support) · [GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) · 欢迎提交Pull Request。

## 许可证

[MIT](../../LICENSE).

非官方自制软件，与Sony Interactive Entertainment无关联，也未获得其认可。PlayStation和PS5是其各自所有者的商标。
