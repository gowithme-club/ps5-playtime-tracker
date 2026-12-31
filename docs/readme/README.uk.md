<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: уся ігрова історія в одному профілі — з модифікованих консолей PS5, PS3 і Switch та офіційних акаунтів PlayStation, Steam, Xbox і Nintendo" width="100%"></a>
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
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <b>Українська</b> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Остання версія" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 з джейлбрейком" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Ліцензія MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

Homebrew-трекер часу гри з відкритим вихідним кодом для PS5 з джейлбрейком. Він
записує час гри, ігрові сесії та зіграні години в іграх для PS5, PS4 і homebrew,
а також трофеї, і синхронізує їх із вашим профілем на
[gowithme.club](https://gowithme.club). Акаунт PSN не потрібен.

**Що потрібно:** PS5 з джейлбрейком і завантажувачем ELF (Payload Manager або elfldr) та безкоштовний акаунт на gowithme.club.<br>
**Перевірено на:** PS5 із прошивками 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Профіль на gowithme.club з іграми для PS5: 208 годин гри та кількість годин у кожній грі" width="100%">
</p>

## Можливості

- Кожна ігрова сесія з часом початку, завершення й тривалістю.
- Трофеї в іграх для PS5 і PS4.
- Сесії, зіграні, поки payload був зупинений, відновлюються із системного
  журналу.
- Години, зіграні до встановлення payload, — для ігор, які ще є на консолі.
- Статус «грає зараз» у вашому профілі в реальному часі, поки працює payload.
- Працює без мережі: сесії надішлються, коли консоль знову буде в мережі.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Статистика того самого профілю для PS5: години, ігри, трофеї й платини, календар активності, рекорди та години за місяцями" width="100%">
</p>

## Встановлення

1. Завантажте `gowithme.club_v<version>.elf` з
   [останнього релізу](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Запустіть його в Payload Manager. У розділі «Мультимедіа» з’явиться плитка
   gowithme.club.
3. Відкрийте плитку й відскануйте її QR-код телефоном або введіть код на
   [gowithme.club/ps5](https://gowithme.club/ps5). Увійдіть через Google,
   Telegram або Discord; під час першого входу буде створено новий акаунт.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Плитка gowithme.club на консолі: «Прив’яжіть PS5 до профілю», QR-код і шестизначний код" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Плитка після прив’язки: ім’я профілю, години, ігри й трофеї, записані з цієї PS5" width="49%">
</p>

Файл конфігурації не потрібен.

## Часті запитання

**Як подивитися зіграні години на PS5 з джейлбрейком?**
Запустіть payload і прив’яжіть консоль до свого профілю gowithme.club. У ньому
видно години й усі сесії кожної гри.

**Homebrew-ігри теж враховуються?**
Так. Homebrew-ігри та порти, які запускаються як застосунки, мають сесії й
години, як і будь-яка інша гра. В емуляторі час зараховується емулятору, а не
кожній грі в ньому. Більшість homebrew-ігор не має трофеїв.

**Чи працюють трофеї на PS5 з джейлбрейком?**
Якщо гра відкриває трофеї на вашій консолі, payload додає їх у ваш профіль
gowithme.club. Сам він трофеїв не відкриває і нічого не надсилає в PSN.

**Чи потрібен акаунт PSN?**
Ні. Payload зчитує активність на консолі й надсилає її прямо на gowithme.club.

**Чи робить він джейлбрейк консолі?**
Ні. Потрібна консоль, на якій уже є джейлбрейк і яка вміє запускати payload
у форматі ELF.

**Чи має він працювати постійно?**
Ні. Сесії зберігаються в системному журналі, і payload підхопить їх під час
наступного запуску. Те саме стосується трофеїв.

**На одній консолі грають кілька людей. У чий профіль потрапляють ігри?**
Ігри кожного профілю консолі потрапляють у той профіль на gowithme.club, до
якого його прив’язано. Той, хто прив’язав консоль, отримує ігри у власний
профіль. Інші відкривають плитку під своїм профілем на консолі, сканують код,
який вона показує, і входять у власний акаунт. У локальному кооперативі гра
зараховується кожному профілю, що ввійшов у систему на консолі.

**Чи можна вимкнути сповіщення?**
Так, перемикачем «Сповіщення» у налаштуваннях плитки. Код прив’язки та
повідомлення про те, що консоль або профіль не прив’язано, однаково
з’являтимуться.

**Чи можна використовувати elfldr?**
Так, надішліть файл на порт 9021. З elfldr payload може не отримати від
консолі імена профілів, і тоді сайт показує профілі за їхнім id.

**Чи працює він після перезавантаження?**
З Payload Manager — так: payload сам запускається після кожного джейлбрейку,
якщо в налаштуваннях плитки ввімкнено «Автозавантаження». З іншим
завантажувачем запускайте його знову після кожного джейлбрейку або додайте його
до автозавантаження цього завантажувача.

**Чи потрібен інтернет?**
Для прив’язки консолі — так: їй потрібен доступ до gowithme.club через HTTP.
Якщо ви блокуєте оновлення через DNS, дозвольте gowithme.club. Після прив’язки
звіти чекають у черзі, поки консоль без мережі, і надсилаються, щойно зв’язок
відновиться.

**Що він надсилає?**
Title ID і назву гри, час сесій, здобуті трофеї, ім’я профілю консолі, назву
консолі з її налаштувань, версію прошивки та анонімний ідентифікатор консолі —
хеш її апаратного ідентифікатора.

**Як його оновити?**
Запустіть новий файл замість старого. Прив’язка збережеться.

**Як його видалити?**
Видаліть payload у Payload Manager або перестаньте його запускати, а потім
перезавантажте консоль. Після цього видаліть плитку gowithme.club у розділі
«Мультимедіа» кнопкою Options і пунктом «Видалити» (Delete), а також теку
`/data/gowithme.club` на консолі. Щоб відв’язати консоль, відключіть її в
налаштуваннях на gowithme.club.

## Збірка з вихідного коду

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # тести на хості, консоль не потрібна
```

## Інші платформи

- **Модифіковані консолі:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Офіційні акаунти:** PlayStation · Steam · Xbox · Nintendo · Discord — на [gowithme.club](https://gowithme.club)

## Підтримка

[Підтримка в Telegram](https://t.me/gowithme_club_support) ·
[Issues на GitHub](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
пул-реквести вітаються.

## Ліцензія

[MIT](../../LICENSE).

Неофіційний homebrew, не пов’язаний із Sony Interactive Entertainment і не
схвалений нею. PlayStation і PS5 — торговельні марки відповідних власників.
