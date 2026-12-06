<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 playtime tracker. gowithme.club: tüm oyun geçmişiniz tek profilde, modlu PS5, PS3 ve Switch konsollarından ve resmî PlayStation, Steam, Xbox ve Nintendo hesaplarından" width="100%"></a>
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
  <b>Türkçe</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Son sürüm" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Jailbreak yapılmış PS5" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT lisansı" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 playtime tracker

Jailbreak yapılmış PS5 için açık kaynaklı homebrew oynama süresi takip aracı.
PS5 ve PS4 oyunlarındaki oynama süresini, oyun oturumlarını, oynanan saatleri
ve kupaları kaydeder ve [gowithme.club](https://gowithme.club) profilinize
aktarır. PSN hesabı gerekmez.

**Gerekenler:** ELF yükleyicisi (Payload Manager veya elfldr) olan jailbreak yapılmış bir PS5 ve ücretsiz bir gowithme.club hesabı.<br>
**Test edilen sürüm:** PS5 sistem yazılımı 13.40.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="PS5 oyunlarını gösteren bir gowithme.club profili: 208 saat oynama süresi ve her oyunda oynanan saatler" width="100%">
</p>

## Özellikler

- Her oyun oturumunun başlangıcı, bitişi ve süresi.
- PS5 oyunlarının kupaları, konsoldaki kupa dosyalarından okunur.
- PS4 oyunlarının kupaları, konsolun kupa bildirimlerinden okunur.
- Payload çalışmıyorken oynanan oturumlar sistem günlüğünden kurtarılır.
- Payload kurulmadan önce oynanan saatler, konsolda hâlâ duran oyunlar için.
- Payload çalışırken profilinizde canlı “şu an oynuyor” durumu.
- Konsol çevrimdışıyken raporlar konsolda sırada bekler.
- Medya (Media) sekmesinde gowithme.club uygulaması: telefonunuz için QR kodlu
  ilişkilendirme kodu, ilişkilendirmeden sonra ise son senkronizasyon ve
  profiliniz.
- Bildirimler ve uygulama 28 dilde, konsolun diline göre.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Aynı profilin PS5 istatistikleri: saatler, oyunlar, kupalar ve platinler, etkinlik takvimi, rekorlar ve aylara göre saatler" width="100%">
</p>

## Kurulum

1. [Son sürüm](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest)
   sayfasından `gowithme.club_v<version>.elf` dosyasını indirin.
2. Dosyayı Payload Manager ile yükleyin. Konsol altı haneli bir kod gösterir
   ve Medya (Media) sekmesinde gowithme.club uygulaması belirir.
3. Uygulamayı açın ve QR kodunu telefonunuzla tarayın ya da kodu
   [gowithme.club/ps5](https://gowithme.club/ps5) adresinde girin. Google,
   Telegram veya Discord ile giriş yapın; ilk girişte yeni bir hesap oluşturulur.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Konsoldaki gowithme.club uygulaması: “Bu PS5'i profilinizle ilişkilendirin”, QR kodu ve altı haneli kod" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="İlişkilendirmeden sonra uygulama: profil adı ve bu PS5'te kaydedilen saatler, oyunlar ve kupalar" width="49%">
</p>

Yapılandırma dosyası gerekmez.

## Sık sorulan sorular

**Jailbreak yapılmış PS5'te oynama süresi nasıl takip edilir?**
Bu payload'u çalıştırın ve ekrandaki kodla konsolu bir gowithme.club profiliyle
ilişkilendirin. Ardından oturumlar, saatler ve kupalar profilde görünür.

**PSN hesabı gerekir mi?**
Hayır. Payload konsoldaki etkinliği okur ve doğrudan gowithme.club sunucusuna
gönderir.

**Konsola jailbreak yapar mı?**
Hayır. Önceden jailbreak yapılmış ve ELF payload'ları yükleyebilen bir konsol
gerekir.

**Sürekli çalışması gerekir mi?**
Hayır. Oturumlar sistem günlüğünde kalır ve bir sonraki başlatmada alınır.
PS4 kupa bildirimleri bir süre sonra silinir; PS4 oyunları oynuyorsanız
payload'u düzenli olarak çalıştırın.

**Bir konsolda birkaç kişi oynuyor. Oyunlar kimin profiline gider?**
Her konsol profilinin oyunları, ilişkilendirildiği gowithme.club profiline
gider. Konsolu ilişkilendiren kişinin konsol profili kendi profiliyle
ilişkilendirilir. Diğerleri kendi konsol profilleriyle oturum açmışken
uygulamayı açar, gösterdiği kodu tarar ve kendi hesaplarıyla giriş yapar.
Yerel co-op'ta oyun, konsolda oturum açmış her profile yazılır.

**Bildirimleri kapatabilir miyim?**
Evet, uygulamanın Ayarlar ekranındaki Bildirimler anahtarıyla. İlişkilendirme
kodu ve konsolun ya da bir profilin ilişkilendirilmediğine dair uyarılar yine
de gösterilir.

**elfldr kullanabilir miyim?**
Evet, dosyayı 9021 numaralı porta gönderin. elfldr ile konsol, payload'a profil
adlarını vermeyebilir; bu durumda site profilleri kimlikleriyle (id) gösterir.

**Yeniden başlatmadan sonra çalışmaya devam eder mi?**
Payload Manager ile evet: ilk çalıştırıldığında payload kendini Payload
Manager'ın otomatik yükleme listesine ekler ve her jailbreak'ten sonra başlar.
Uygulamanın Ayarlar ekranındaki Otomatik başlatma anahtarı bunu kapatır. Başka
bir yükleyiciyle her jailbreak'ten sonra yeniden yükleyin ya da o yükleyicinin
otomatik yükleme (autoload) listesine ekleyin.

**İnternet gerekir mi?**
Konsolu ilişkilendirmek için evet: konsolun HTTP üzerinden gowithme.club
adresine erişebilmesi gerekir. Güncellemeleri DNS ile engelliyorsanız
gowithme.club adresine izin verin. İlişkilendirmeden sonra konsol
çevrimdışıyken raporlar sırada bekler ve bağlantı geri gelince gönderilir.

**Neler gönderiliyor?**
Oyunun title ID'si ve adı, oturum zamanları, kazanılan kupalar, konsol profil
adı, konsolun ayarlardaki adı, sistem yazılımı sürümü ve anonim bir konsol
tanımlayıcısı (donanım kimliğinin hash'i).

**Nasıl kaldırılır?**
Payload'u yüklemeyi bırakın, Medya (Media) sekmesindeki gowithme.club
uygulamasını OPTIONS tuşuna, ardından Sil (Delete) seçeneğine basarak silin ve
konsoldaki `/data/gowithme.club` klasörünü silin. Konsolun ilişkisini kesmek için onu
gowithme.club ayarlarınızdan kaldırın.

## Kaynaktan derleme

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # bilgisayarda çalışan testler, konsol gerekmez
```

## Diğer platformlar

- **Modlu konsollar:** [PS3 playtime tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch playtime tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Resmî hesaplar:** PlayStation · Steam · Xbox · Nintendo · Discord, [gowithme.club](https://gowithme.club) sitesinde

## Destek

[Telegram'da destek](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
pull request'lere açığız.

## Lisans

[MIT](../../LICENSE).

Resmî olmayan homebrew; Sony Interactive Entertainment ile bağlantılı değildir
ve onun tarafından onaylanmamıştır. PlayStation ve PS5, ilgili sahiplerinin
ticari markalarıdır.
