<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker。gowithme.club：一份個人檔案，記錄所有遊戲歷程，來源包括已越獄或改機的PS5、PS3和Switch主機，以及PlayStation、Steam、Xbox和Nintendo官方帳號" width="100%"></a>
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
  <b>繁體中文</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="最新版本" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="已越獄的PS5" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT授權條款" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

開源的自製遊玩時間追蹤器，適用於已越獄的PS5。它會記錄PS5、PS4和自製（homebrew）遊戲的遊玩時間、每次遊玩紀錄和遊玩時數，以及你的獎盃，並同步至你在[gowithme.club](https://gowithme.club)的個人檔案。不需要PSN帳號。

**需求**：已越獄並可使用ELF載入器（Payload Manager或elfldr）的PS5，以及免費的gowithme.club帳號。<br>
**測試環境**：PS5韌體8.40、9.60、10.01、11.60、13.40、13.60、14.42。

<p align="center">
  <img src="../../.github/assets/profile.png" alt="顯示PS5遊戲的gowithme.club個人檔案：總遊玩時間208小時，以及每款遊戲的遊玩時數" width="100%">
</p>

## 功能

- 每次遊玩的開始時間、結束時間和時長。
- PS5和PS4遊戲的獎盃。
- payload停止期間的遊玩紀錄，可從系統日誌中找回。
- 安裝payload之前的遊玩時數，僅限仍在主機上的遊戲。
- payload執行時，個人檔案上會即時顯示「正在遊玩」狀態。
- 離線也能用：主機恢復連線後會傳送遊玩紀錄。

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="同一份個人檔案的PS5統計資料：時數、遊戲數、獎盃和白金獎盃、活動日曆、個人紀錄，以及每月時數" width="100%">
</p>

## 安裝

1. 從[最新版本](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest)下載`gowithme.club_v<version>.elf`。
2. 用Payload Manager載入。「媒體」中會出現gowithme.club圖示。
3. 開啟圖示，用手機掃描QR碼，或在[gowithme.club/ps5](https://gowithme.club/ps5)輸入驗證碼。使用Google、Telegram或Discord登入；首次登入時會自動建立新帳號。

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="主機上的gowithme.club圖示頁面：「將這台PS5連結至個人檔案」、QR碼和6位數驗證碼" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="連結後的圖示頁面：個人檔案名稱，以及這台PS5記錄的遊玩時數、遊戲數和獎盃數" width="49%">
</p>

不需要設定檔。

## 常見問題

**如何查看已越獄PS5上的遊玩時數？**
執行payload，並將主機連結到你的gowithme.club個人檔案。個人檔案會顯示每款遊戲的時數和每次遊玩紀錄。

**也會記錄自製（homebrew）遊戲嗎？**
會。以應用程式形式執行的自製遊戲和移植版，會和其他遊戲一樣記錄遊玩紀錄與時數。使用模擬器時，時間會算在模擬器上，而不是其中的每款遊戲。大多數自製遊戲沒有獎盃。

**已越獄的PS5上能獲得獎盃嗎？**
如果遊戲在你的主機上解鎖獎盃，payload會把獎盃加到你的gowithme.club個人檔案。payload本身不會解鎖獎盃，也不會向PSN傳送任何資料。

**需要PSN帳號嗎？**
不需要。payload會讀取主機上的遊玩活動，直接傳送至gowithme.club。

**它能幫主機越獄嗎？**
不能。主機必須已經越獄，並且能載入ELF payload。

**需要一直執行嗎？**
不需要。遊玩紀錄會保留在系統日誌中，下次啟動時會一併讀取。獎盃也是如此。

**多人共用一台主機，遊戲會記錄到誰的個人檔案？**
主機上每位使用者的遊戲，會記錄到該使用者連結的gowithme.club個人檔案。連結主機的人，遊戲會記錄到自己的個人檔案。其他人請先以自己的使用者登入主機，再開啟圖示，掃描上面顯示的驗證碼，並登入自己的帳號。本機合作遊玩時，所有已登入主機的使用者都會記錄這款遊戲。

**可以關閉通知嗎？**
可以，使用圖示頁面「設定」中的通知開關即可。不過驗證碼，以及主機或使用者尚未連結的通知仍會顯示。

**可以使用elfldr嗎？**
可以，將檔案傳送至連接埠9021。使用elfldr時，主機可能不會向payload提供使用者名稱，此時網站會以ID顯示使用者。

**重新開機後還會繼續執行嗎？**
使用 Payload Manager 時會。只要圖示頁面「設定」中的自動載入已開啟，每次越獄後都會啟動。使用其他載入器時，每次越獄後都要重新載入，或將它加入該載入器的自動載入清單。

**需要網路嗎？**
連結主機時需要：主機必須能透過HTTP連線至gowithme.club。若透過DNS封鎖了更新，請允許存取gowithme.club。連結後，主機離線時紀錄會排隊等候，恢復連線後再傳送。

**會傳送哪些資料？**
遊戲的Title ID和名稱、每次遊玩的時間、已解鎖的獎盃、主機使用者名稱、主機設定中的主機名稱、韌體版本，以及匿名的主機識別碼（硬體ID的雜湊值）。

**如何更新？**
用新檔案取代舊檔案載入即可。主機會保持連結。

**如何移除？**
在Payload Manager中移除payload，或停止載入它，然後重新啟動主機。接著在「媒體」中刪除gowithme.club圖示（按OPTIONS按鈕，再選擇「刪除」），並刪除主機上的`/data/gowithme.club`。若要取消連結主機，請前往gowithme.club的設定，中斷與這台主機的連結。

## 從原始碼建置

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # 在電腦上執行的測試，不需要主機
```

## 其他平台

- **已越獄或改機的主機**：[PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **官方帳號**：PlayStation · Steam · Xbox · Nintendo · Discord，請在[gowithme.club](https://gowithme.club)上連結

## 支援

[Telegram支援](https://t.me/gowithme_club_support) · [GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) · 歡迎提交Pull Request。

## 授權條款

[MIT](../../LICENSE).

非官方自製軟體，與Sony Interactive Entertainment無關，亦未獲其認可。PlayStation和PS5為其各自所有者的商標。
