<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="Трекер игрового времени для PS5. gowithme.club: вся игровая история в одном профиле — прошитые PS5, PS3 и Switch и официальные аккаунты PlayStation, Steam, Xbox и Nintendo" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <b>Русский</b> ·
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
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Последний релиз" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 с джейлбрейком" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Лицензия MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# Время в играх и трофеи на прошитой PS5

Программа с открытым кодом для прошитой PS5 (с джейлбрейком): считает, сколько
часов наиграно в играх PS5, PS4 и homebrew, записывает сессии и трофеи и
отправляет всё в ваш профиль на [gowithme.club](https://gowithme.club). Аккаунт
PSN не нужен.

**Нужно:** PS5 с джейлбрейком и загрузчиком ELF (Payload Manager или elfldr) и бесплатный аккаунт gowithme.club.<br>
**Проверено:** PS5 на прошивках 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.ru.png" alt="Профиль на gowithme.club с играми PS5: 208 часов и время в каждой игре" width="100%">
</p>

## Возможности

- Каждая сессия с началом, концом и длительностью.
- Трофеи игр PS5 и PS4.
- Сессии, сыгранные без пейлоада, — из системного журнала.
- Часы, сыгранные до установки пейлоада, — по играм, которые ещё стоят на консоли.
- Статус «сейчас играет» в профиле, пока пейлоад запущен.
- Работает без сети: сессии отправятся, когда консоль снова выйдет в сеть.

<p align="center">
  <img src="../../.github/assets/profile-stats.ru.png" alt="Статистика того же профиля по PS5: часы, игры, трофеи и платины, календарь активности, рекорды и часы по месяцам" width="100%">
</p>

## Установка

1. Скачайте `gowithme.club_v<версия>.elf` из
   [последнего релиза](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Запустите его через Payload Manager. В «Мультимедиа» появится плитка
   gowithme.club.
3. Откройте плитку и отсканируйте QR-код телефоном или введите код на
   [gowithme.club/ps5](https://gowithme.club/ps5). Войдите через Google,
   Telegram или Discord; аккаунт создастся при первом входе.

<p align="center">
  <img src="../../.github/assets/tile-code.ru.png" alt="Плитка gowithme.club на консоли: «Привяжите эту PS5 к профилю», QR-код и шестизначный код" width="49%">
  <img src="../../.github/assets/tile-linked.ru.png" alt="Плитка после привязки: имя профиля, часы, игры и трофеи, записанные с этой PS5" width="49%">
</p>

Конфиг писать не нужно.

## Вопросы

**Как посмотреть наигранные часы на PS5 с джейлбрейком?**
Запустите пейлоад и привяжите консоль к профилю gowithme.club. В нём видны часы
и все сессии каждой игры.

**Homebrew-игры тоже считаются?**
Да. У homebrew-игр и портов, которые запускаются как приложения, сессии и часы
считаются, как у любой другой игры. В эмуляторе время идёт самому эмулятору, а
не каждой игре в нём. У большинства homebrew трофеев нет.

**Работают ли трофеи на PS5 с джейлбрейком?**
Если игра открывает трофеи на вашей консоли, пейлоад добавит их в профиль
gowithme.club. Сам он трофеи не открывает и в PSN ничего не отправляет.

**Нужен ли аккаунт PSN?**
Нет. Пейлоад читает активность на консоли и отправляет её на gowithme.club напрямую.

**Пейлоад взламывает консоль?**
Нет. Нужна консоль, которая уже взломана и умеет загружать ELF-пейлоады.

**Его нужно держать запущенным постоянно?**
Нет. Сессии остаются в системном журнале и подтянутся при следующем запуске.
Трофеи тоже.

**На консоли играют несколько человек. Кому достанутся игры?**
Игры каждого профиля консоли попадают в профиль gowithme.club, к которому он
привязан. Тот, кто привязал консоль, получает свой профиль. Остальные
открывают плитку под своим профилем, сканируют показанный код и входят в свой
аккаунт. В локальном кооперативе игру получают все профили, вошедшие на
консоли.

**Можно выключить уведомления?**
Да, переключателем «Уведомления» в настройках плитки. Код привязки и сообщения
о том, что консоль или профиль не привязаны, всё равно появятся.

**Можно через elfldr?**
Да, отправьте файл на порт 9021. Под elfldr консоль может не отдать пейлоаду
имена профилей, и тогда на сайте они будут видны по id.

**Он переживает перезагрузку?**
С Payload Manager — да: пейлоад сам запускается после каждого джейлбрейка, если
в настройках плитки включена «Автозагрузка». С другим загрузчиком запускайте его
после каждого джейлбрейка или добавьте в автозагрузку этого загрузчика.

**Нужен ли интернет?**
Для привязки — да: консоль должна достучаться до gowithme.club по HTTP. Если
обновления заблокированы через DNS, пропустите gowithme.club. После привязки
без сети отчёты ждут в очереди на консоли и уходят, когда она выйдет в сеть.

**Что он отправляет?**
Title ID и название игры, время сессий, выбитые трофеи, имя профиля, название
консоли из её настроек, версию её прошивки и анонимный идентификатор консоли —
хеш её аппаратного id.

**Как обновить?**
Запустите новый файл вместо старого. Привязка сохранится.

**Как удалить?**
Удалите пейлоад в Payload Manager или перестаньте его запускать, затем
перезагрузите консоль. После этого удалите плитку gowithme.club в «Мультимедиа»
(«Параметры», затем «Удалить») и папку `/data/gowithme.club` на консоли.
Чтобы отвязать консоль, отключите её в настройках gowithme.club.

## Сборка из исходников

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<версия>.elf
make test     # тесты на компьютере, консоль не нужна
```

## Другие платформы

- **Прошитые консоли:** [трекер для PS3](https://github.com/gowithme-club/ps3-playtime-tracker) · [трекер для Switch](https://github.com/gowithme-club/switch-playtime-tracker)
- **Официальные аккаунты:** PlayStation · Steam · Xbox · Nintendo · Discord — на [gowithme.club](https://gowithme.club)

## Поддержка

[Поддержка в Telegram](https://t.me/gowithme_club_support) ·
[issues на GitHub](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
пулреквесты приветствуются.

## Лицензия

[MIT](../../LICENSE).

Неофициальный homebrew, не связан с Sony Interactive Entertainment и не одобрен
ею. PlayStation и PS5 — товарные знаки своих владельцев.
