<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 playtime tracker. gowithme.club: toàn bộ lịch sử chơi game trong một hồ sơ, từ các máy PS5, PS3 và Switch đã mod và các tài khoản PlayStation, Steam, Xbox và Nintendo chính thức" width="100%"></a>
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
  <b>Tiếng Việt</b> ·
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Bản phát hành mới nhất" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 đã jailbreak" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Giấy phép MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 playtime tracker

Trình theo dõi thời gian chơi homebrew mã nguồn mở dành cho PS5 đã jailbreak.
Ghi lại thời gian chơi, các phiên chơi, số giờ đã chơi và danh hiệu trong game
PS5 và PS4, rồi đồng bộ lên hồ sơ [gowithme.club](https://gowithme.club) của
bạn. Không cần tài khoản PSN.

**Yêu cầu:** PS5 đã jailbreak có trình nạp ELF (Payload Manager hoặc elfldr) và một tài khoản gowithme.club miễn phí.<br>
**Đã thử trên:** firmware PS5 13.40.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Một hồ sơ gowithme.club hiển thị các game PS5: 208 giờ chơi và số giờ đã chơi ở từng game" width="100%">
</p>

## Tính năng

- Mọi phiên chơi, kèm thời điểm bắt đầu, kết thúc và thời lượng.
- Danh hiệu của game PS5, đọc từ các tệp danh hiệu trên máy.
- Danh hiệu của game PS4, đọc từ các thông báo danh hiệu của máy.
- Các phiên chơi trong lúc payload không chạy được khôi phục từ nhật ký hệ thống.
- Số giờ đã chơi trước khi cài payload, với những game vẫn còn trên máy.
- Trạng thái “đang chơi” trực tiếp trên hồ sơ của bạn khi payload đang chạy.
- Khi máy không có mạng, dữ liệu nằm chờ trong hàng đợi ngay trên máy.
- Ứng dụng gowithme.club trong mục Phương tiện (Media): mã liên kết kèm mã QR
  để quét bằng điện thoại, sau khi liên kết thì hiện lần đồng bộ gần nhất và
  hồ sơ của bạn.
- Thông báo và ứng dụng có 28 ngôn ngữ, theo ngôn ngữ của máy.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Thống kê PS5 của cùng hồ sơ đó: số giờ, game, danh hiệu và danh hiệu bạch kim, lịch hoạt động, kỷ lục và số giờ theo tháng" width="100%">
</p>

## Cài đặt

1. Tải `gowithme.club_v<version>.elf` từ
   [bản phát hành mới nhất](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Chạy tệp bằng Payload Manager. Máy hiện một mã gồm sáu chữ số, và ứng dụng
   gowithme.club xuất hiện trong mục Phương tiện (Media).
3. Mở ứng dụng và quét mã QR bằng điện thoại, hoặc nhập mã tại
   [gowithme.club/ps5](https://gowithme.club/ps5). Đăng nhập bằng Google,
   Telegram hoặc Discord; tài khoản mới được tạo ở lần đăng nhập đầu tiên.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Ứng dụng gowithme.club trên máy: “Liên kết PS5 này với hồ sơ của bạn”, mã QR và mã gồm sáu chữ số" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Ứng dụng sau khi liên kết: tên hồ sơ, số giờ, game và danh hiệu đã ghi trên PS5 này" width="49%">
</p>

Không cần tệp cấu hình.

## Câu hỏi thường gặp

**Làm sao theo dõi thời gian chơi trên PS5 đã jailbreak?**
Chạy payload này và liên kết nó với một hồ sơ gowithme.club bằng mã hiện trên
màn hình. Sau đó các phiên chơi, số giờ và danh hiệu sẽ xuất hiện trên hồ sơ.

**Có cần tài khoản PSN không?**
Không. Payload đọc hoạt động trên máy và gửi thẳng lên gowithme.club.

**Nó có jailbreak máy không?**
Không. Bạn cần một máy đã được jailbreak sẵn và chạy được payload ELF.

**Có phải để nó chạy liên tục không?**
Không. Các phiên chơi vẫn nằm trong nhật ký hệ thống và được lấy ở lần chạy
tiếp theo. Thông báo danh hiệu PS4 sẽ biến mất sau một thời gian, nên nếu bạn
chơi game PS4, hãy chạy payload thường xuyên.

**Nhiều người chơi chung một máy. Game được ghi vào hồ sơ của ai?**
Game của mỗi hồ sơ trên máy được ghi vào hồ sơ gowithme.club mà hồ sơ đó đã
liên kết. Người đã liên kết máy nhận game vào hồ sơ của chính mình. Người khác
thì mở ứng dụng khi đang đăng nhập bằng hồ sơ của họ trên máy, quét mã hiện ra
và đăng nhập vào tài khoản của mình. Khi chơi co-op tại chỗ, mọi hồ sơ đang
đăng nhập trên máy đều được ghi game đó.

**Có tắt thông báo được không?**
Có, bằng công tắc Thông báo trong phần Cài đặt của ứng dụng. Mã liên kết và các
thông báo cho biết máy hoặc một hồ sơ chưa được liên kết vẫn hiện.

**Dùng elfldr được không?**
Được, hãy gửi tệp tới cổng 9021. Khi chạy qua elfldr, máy có thể không cung cấp
tên hồ sơ cho payload, lúc đó trang web hiển thị hồ sơ theo id.

**Nó có còn chạy sau khi khởi động lại máy không?**
Với Payload Manager thì có: lần đầu chạy, payload tự thêm mình vào danh sách tự
khởi chạy của Payload Manager và chạy sau mỗi lần jailbreak. Công tắc Tự khởi
chạy trong phần Cài đặt của ứng dụng sẽ tắt việc đó. Với trình nạp khác, hãy
chạy lại sau mỗi lần jailbreak, hoặc thêm nó vào danh sách tự chạy (autoload)
của trình nạp đó.

**Có cần Internet không?**
Để liên kết máy thì có: máy phải kết nối được tới gowithme.club qua HTTP. Nếu
bạn chặn cập nhật bằng DNS, hãy cho phép gowithme.club. Sau khi liên kết, lúc
máy không có mạng, dữ liệu nằm chờ trong hàng đợi và được gửi đi khi có mạng
trở lại.

**Nó gửi những gì?**
Title ID và tên game, thời gian các phiên chơi, danh hiệu đã mở khóa, tên hồ sơ
trên máy, tên máy trong phần cài đặt, phiên bản firmware và một mã định danh
máy ẩn danh, là mã băm từ ID phần cứng của máy.

**Gỡ bỏ thế nào?**
Ngừng chạy payload, xóa ứng dụng gowithme.club trong mục Phương tiện (Media)
bằng nút Options rồi chọn Xóa (Delete), sau đó xóa `/data/gowithme.club` trên
máy. Để hủy liên kết máy, hãy gỡ máy trong phần cài đặt gowithme.club của bạn.

## Biên dịch từ mã nguồn

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # kiểm thử trên máy tính, không cần máy chơi game
```

## Nền tảng khác

- **Máy đã mod:** [PS3 playtime tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch playtime tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Tài khoản chính thức:** PlayStation · Steam · Xbox · Nintendo · Discord, trên [gowithme.club](https://gowithme.club)

## Hỗ trợ

[Hỗ trợ qua Telegram](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
luôn hoan nghênh pull request.

## Giấy phép

[MIT](../../LICENSE).

Homebrew không chính thức, không trực thuộc và không được Sony Interactive
Entertainment chứng thực. PlayStation và PS5 là nhãn hiệu của các chủ sở hữu
tương ứng.
