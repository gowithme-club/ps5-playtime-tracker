<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker。gowithme.club：脱獄・CFW導入済みのPS5、PS3、Switchと、PlayStation、Steam、Xbox、Nintendoの公式アカウントから、すべてのゲーム履歴をひとつのプロフィールに" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <b>日本語</b> ·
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
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="最新リリース" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="脱獄済みのPS5" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MITライセンス" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

脱獄済みのPS5向けの、オープンソースのhomebrewプレイ時間トラッカーです。PS5、PS4、homebrewのゲームのプレイ時間、プレイ履歴、総プレイ時間に加え、トロフィーも記録し、[gowithme.club](https://gowithme.club)のプロフィールに同期します。PSNアカウントは不要です。

**必要なもの**：ELFローダー（Payload Managerまたはelfldr）が使える脱獄済みのPS5と、gowithme.clubの無料アカウント。<br>
**動作確認環境**：PS5ファームウェア8.40、9.60、10.01、11.60、13.40、13.60、14.42。

<p align="center">
  <img src="../../.github/assets/profile.png" alt="PS5のゲームを表示したgowithme.clubのプロフィール：総プレイ時間208時間と、ゲームごとのプレイ時間" width="100%">
</p>

## 機能

- 1回ごとのプレイの開始・終了時刻と長さ。
- PS5とPS4のゲームのトロフィー。
- ペイロードを停止していた間のプレイも、システムログから復元。
- ペイロード導入前のプレイ時間も、本体に残っているゲームの分を取得。
- ペイロードの実行中は、プロフィールに「プレイ中」をリアルタイムで表示。
- オフラインでも動作：プレイの記録は、本体がオンラインに戻ると送信。

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="同じプロフィールのPS5の統計：プレイ時間、ゲーム数、トロフィーとプラチナトロフィー、アクティビティカレンダー、自己ベスト、月別のプレイ時間" width="100%">
</p>

## インストール

1. [最新リリース](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest)から`gowithme.club_v<version>.elf`をダウンロードします。
2. Payload Managerで実行します。「メディア」にgowithme.clubのタイルが追加されます。
3. タイルを開いてスマートフォンでQRコードを読み取るか、[gowithme.club/ps5](https://gowithme.club/ps5)でコードを入力します。Google、Telegram、Discordのいずれかでサインインしてください。初回のサインイン時に新しいアカウントが作成されます。

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="本体のgowithme.clubのタイル：「このPS5をプロフィールにリンク」、QRコード、6桁のコード" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="リンク後のタイル：プロフィール名と、このPS5で記録したプレイ時間、ゲーム数、トロフィー数" width="49%">
</p>

設定ファイルは不要です。

## よくある質問

**脱獄済みのPS5でプレイ時間を確認するには？**
ペイロードを実行し、本体をgowithme.clubのプロフィールにリンクします。ゲームごとのプレイ時間とすべてのプレイ履歴がプロフィールに表示されます。

**homebrewのゲームも記録されますか？**
はい。アプリとして起動するhomebrewのゲームや移植版も、ほかのゲームと同じようにプレイ履歴とプレイ時間が記録されます。エミュレーターの場合、時間は中のゲームごとではなく、エミュレーター自体に加算されます。homebrewのほとんどにはトロフィーがありません。

**脱獄済みのPS5でトロフィーは使えますか？**
本体でトロフィーが獲得されると、ペイロードがgowithme.clubのプロフィールに追加します。ペイロード自体がトロフィーを解除することはなく、PSNには何も送信しません。

**PSNアカウントは必要ですか？**
いいえ。ペイロードが本体上のアクティビティを読み取り、gowithme.clubに直接送信します。

**これで本体を脱獄できますか？**
いいえ。すでに脱獄済みで、ELFペイロードを実行できる本体が必要です。

**常に実行しておく必要がありますか？**
いいえ。プレイの記録はシステムログに残り、次回の起動時に取り込まれます。トロフィーも同様です。

**1台の本体を複数人で使っています。ゲームは誰のプロフィールに記録されますか？**
本体の各ユーザーのゲームは、そのユーザーがリンクしたgowithme.clubのプロフィールに記録されます。本体をリンクした人のゲームは、その人のプロフィールに記録されます。ほかの人は、自分のユーザーで本体にログインした状態でタイルを開き、表示されたコードを読み取って自分のアカウントでサインインしてください。ローカル協力プレイでは、本体にログインしているすべてのユーザーにゲームが記録されます。

**お知らせをオフにできますか？**
はい。タイルの「設定」にある「お知らせ」スイッチでオフにできます。ただし、リンク用のコードと、本体やユーザーがリンクされていないことを伝えるお知らせは引き続き表示されます。

**elfldrでも使えますか？**
はい。ファイルをポート9021に送信してください。elfldrでは本体がペイロードにユーザー名を渡さないことがあり、その場合、サイトではユーザーがIDで表示されます。

**再起動後も動作しますか？**
Payload Managerなら、はい。タイルの「設定」で「自動実行」がオンになっていれば、脱獄のたびに起動します。ほかのローダーでは、脱獄するたびに再度実行するか、ローダーの自動起動に追加してください。

**インターネット接続は必要ですか？**
本体のリンクには必要です。HTTPでgowithme.clubに接続できなければなりません。DNSでアップデートをブロックしている場合は、gowithme.clubへの接続を許可してください。リンク後は、本体がオフラインの間は記録が送信待ちとして保存され、接続が戻ると送信されます。

**何が送信されますか？**
ゲームのタイトルIDと名前、プレイの開始・終了時刻、獲得したトロフィー、本体のユーザー名、本体の設定にある本体名、ファームウェアのバージョン、そしてハードウェアIDのハッシュである匿名の本体識別子です。

**アップデートするには？**
新しいファイルを古いものの代わりに実行してください。リンクはそのまま残ります。

**アンインストールするには？**
Payload Managerでペイロードを削除するか、ペイロードの実行をやめて、本体を再起動します。その後、「メディア」のgowithme.clubのタイルをオプションボタンのメニューから削除し、本体の`/data/gowithme.club`を削除します。本体のリンクを解除するには、gowithme.clubの設定で本体の連携を解除してください。

## ソースからビルド

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # ホスト上のテスト、本体は不要
```

## ほかのプラットフォーム

- **脱獄・CFW導入済みのゲーム機**：[PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **公式アカウント**：PlayStation · Steam · Xbox · Nintendo · Discord（[gowithme.club](https://gowithme.club)でリンク）

## サポート

[Telegramサポート](https://t.me/gowithme_club_support) · [GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) · プルリクエストも歓迎します。

## ライセンス

[MIT](../../LICENSE).

非公式のhomebrewであり、Sony Interactive Entertainmentとは提携しておらず、同社の承認も受けていません。PlayStationおよびPS5は、各権利者の商標です。
