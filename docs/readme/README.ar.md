<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 playtime tracker. gowithme.club: تاريخك الكامل في الألعاب ضمن ملف تعريف واحد، من أجهزة PS5 وPS3 وSwitch المعدّلة ومن حسابات PlayStation وSteam وXbox وNintendo الرسمية" width="100%"></a>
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
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <b>العربية</b>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="أحدث إصدار" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="جهاز PS5 مكسور الحماية" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="ترخيص MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 playtime tracker

متتبع homebrew مفتوح المصدر لوقت اللعب على جهاز PS5 مكسور الحماية. يسجل وقت
اللعب وجلسات اللعب وساعات اللعب والكؤوس في ألعاب PS5 وPS4، ويزامنها مع ملف
تعريفك على [gowithme.club](https://gowithme.club). لا حاجة إلى حساب PSN.

**المتطلبات:** جهاز PS5 مكسور الحماية مع أداة لتحميل ملفات ELF (Payload Manager أو elfldr) وحساب مجاني على gowithme.club.<br>
**تم الاختبار على:** برنامج نظام PS5 بالإصدار 13.40.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="ملف تعريف على gowithme.club يعرض ألعاب PS5: 208 ساعات من وقت اللعب وعدد ساعات اللعب في كل لعبة" width="100%">
</p>

## الميزات

- كل جلسة لعب مع وقت بدايتها ونهايتها ومدتها.
- الكؤوس في ألعاب PS5، يقرأها من ملفات الكؤوس على الجهاز.
- الكؤوس في ألعاب PS4، يقرأها من تنبيهات الكؤوس على الجهاز.
- الجلسات التي جرت أثناء توقف payload، يستعيدها من سجل النظام.
- الساعات التي لُعبت قبل تثبيت payload، للألعاب التي ما زالت على الجهاز.
- حالة «يلعب الآن» مباشرة على ملف تعريفك ما دام payload يعمل.
- تنتظر التقارير على الجهاز ما دام غير متصل بالإنترنت.
- أيقونة gowithme.club في الوسائط (Media): رمز الربط مع رمز QR لهاتفك، وبعد
  الربط آخر تقرير وملف تعريفك.
- التنبيهات والأيقونة بـ 28 لغة، بحسب لغة الجهاز.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="إحصاءات ملف التعريف نفسه على PS5: الساعات والألعاب والكؤوس والكؤوس البلاتينية، وتقويم النشاط، والأرقام القياسية، والساعات حسب الشهر" width="100%">
</p>

## التثبيت

1. نزّل `gowithme.club_v<version>.elf` من
   [أحدث إصدار](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. شغّله من Payload Manager. سيعرض الجهاز رمزًا من ستة أرقام، وستظهر أيقونة
   gowithme.club في الوسائط (Media).
3. افتح الأيقونة وامسح رمز QR بهاتفك، أو أدخل الرمز على
   [gowithme.club/ps5](https://gowithme.club/ps5). سجّل الدخول عبر Google أو
   Telegram أو Discord؛ يُنشأ حساب جديد عند أول تسجيل دخول.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="أيقونة gowithme.club على الجهاز: «اربط جهاز PS5 بملف تعريفك»، ورمز QR ورمز من ستة أرقام" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="الأيقونة بعد الربط: اسم ملف التعريف، والساعات والألعاب والكؤوس المسجلة على جهاز PS5 هذا" width="49%">
</p>

لا حاجة إلى ملف إعدادات.

## الأسئلة الشائعة

**كيف أتتبع وقت اللعب على جهاز PS5 مكسور الحماية؟**
شغّل payload واربطه بملف تعريف على gowithme.club بالرمز الظاهر على الشاشة.
ستظهر بعدها الجلسات والساعات والكؤوس في ملف التعريف.

**هل أحتاج إلى حساب PSN؟**
لا. يقرأ payload النشاط على الجهاز ويرسله مباشرة إلى gowithme.club.

**هل يكسر حماية الجهاز؟**
لا. يحتاج إلى جهاز مكسور الحماية بالفعل ويمكنه تشغيل ملفات payload بصيغة ELF.

**هل يجب أن يعمل طوال الوقت؟**
لا. تبقى الجلسات في سجل النظام، ويلتقطها payload عند تشغيله التالي. أما تنبيهات
كؤوس PS4 فتختفي بعد فترة، لذا شغّل payload بانتظام إن كنت تلعب ألعاب PS4.

**يلعب عدة أشخاص على جهاز واحد. إلى أي ملف تعريف تذهب الألعاب؟**
تذهب ألعاب كل ملف تعريف على الجهاز إلى ملف التعريف المرتبط به على gowithme.club.
من ربط الجهاز تذهب ألعابه إلى ملف تعريفه. أما الآخرون فيفتح كل منهم الأيقونة وهو
مسجّل الدخول بملف تعريفه على الجهاز، ثم يمسح الرمز الظاهر فيها ويسجّل الدخول إلى
حسابه. في اللعب التعاوني المحلي تذهب اللعبة إلى كل ملف تعريف مسجّل الدخول على
الجهاز.

**هل يمكنني إيقاف التنبيهات؟**
نعم، بمفتاح التنبيهات في إعدادات صفحة الأيقونة. يبقى رمز الربط ظاهرًا، وكذلك
التنبيهات بأن الجهاز أو ملف التعريف غير مرتبط.

**هل يمكنني استخدام elfldr؟**
نعم، أرسل الملف إلى المنفذ 9021. مع elfldr قد لا يحصل payload على أسماء ملفات
التعريف من الجهاز، فيعرضها الموقع حينها بمعرّفاتها.

**هل يبقى بعد إعادة التشغيل؟**
مع Payload Manager، نعم: عند أول تشغيل يضيف الـ payload نفسه إلى التحميل
التلقائي في Payload Manager ويعمل بعد كل كسر للحماية. مفتاح «التحميل التلقائي»
في إعدادات صفحة الأيقونة يوقف ذلك. مع أداة تحميل أخرى، شغّله من جديد بعد كل كسر
للحماية، أو أضفه إلى التشغيل التلقائي فيها.

**هل يحتاج إلى الإنترنت؟**
لربط الجهاز، نعم: يجب أن يصل إلى gowithme.club عبر HTTP. إذا كنت تحظر التحديثات
عبر DNS، فاسمح بـ gowithme.club. بعد الربط تنتظر التقارير في قائمة الانتظار ما
دام الجهاز غير متصل، وتُرسل فور عودة الاتصال.

**ماذا يرسل؟**
الـ title ID للعبة واسمها، وأوقات الجلسات، والكؤوس المفتوحة، واسم ملف التعريف
على الجهاز، واسم الجهاز من إعداداته، وإصدار برنامج النظام، ومعرّفًا مجهولًا للجهاز هو
تجزئة لمعرّف عتاده.

**كيف أزيله؟**
توقف عن تشغيل payload، واحذف أيقونة gowithme.club من الوسائط (Media) بزر الخيارات
(Options) ثم حذف (Delete)، واحذف `/data/gowithme.club` من الجهاز. لإلغاء ربط الجهاز، أزله
من إعداداتك على gowithme.club.

## البناء من المصدر

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # اختبارات على الحاسوب، دون الحاجة إلى جهاز
```

## منصات أخرى

- **أجهزة معدّلة:** [PS3 playtime tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch playtime tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **حسابات رسمية:** PlayStation · Steam · Xbox · Nintendo · Discord، على [gowithme.club](https://gowithme.club)

## الدعم

راسلنا عبر [دعم Telegram](https://t.me/gowithme_club_support) أو
[المشكلات على GitHub](https://github.com/gowithme-club/ps5-playtime-tracker/issues)،
ونرحب بطلبات pull request.

## الترخيص

‏[MIT](../../LICENSE).

برنامج homebrew غير رسمي، غير تابع لشركة Sony Interactive Entertainment ولا
معتمد منها. PlayStation وPS5 علامتان تجاريتان لمالكيهما.
