<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: όλο το ιστορικό παιχνιδιού σας σε ένα προφίλ, από τροποποιημένες κονσόλες PS5, PS3 και Switch και επίσημους λογαριασμούς PlayStation, Steam, Xbox και Nintendo" width="100%"></a>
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
  <b>Ελληνικά</b> ·
  <a href="README.ro.md" lang="ro">Română</a> ·
  <a href="README.th.md" lang="th">ไทย</a> ·
  <a href="README.vi.md" lang="vi">Tiếng Việt</a> ·
  <a href="README.id.md" lang="id">Bahasa Indonesia</a> ·
  <a href="README.uk.md" lang="uk">Українська</a> ·
  <a href="README.ar.md" lang="ar">العربية</a>
</p>

<p align="center">
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Τελευταία έκδοση" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 με jailbreak" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Άδεια MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

Homebrew ανοιχτού κώδικα για PS5 με jailbreak που μετράει τον χρόνο παιχνιδιού.
Καταγράφει συνεδρίες και ώρες παιχνιδιού σε παιχνίδια PS5, PS4 και homebrew,
καθώς και τα τρόπαιά σας, και τα συγχρονίζει με το προφίλ σας στο
[gowithme.club](https://gowithme.club). Δεν χρειάζεται λογαριασμός PSN.

**Απαιτούνται:** PS5 με jailbreak και ELF loader (Payload Manager ή elfldr), καθώς και δωρεάν λογαριασμός gowithme.club.<br>
**Δοκιμάστηκε σε:** PS5 με firmware 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Προφίλ στο gowithme.club με τα παιχνίδια PS5: 208 ώρες παιχνιδιού και οι ώρες σε κάθε παιχνίδι" width="100%">
</p>

## Δυνατότητες

- Κάθε συνεδρία παιχνιδιού με την έναρξη, τη λήξη και τη διάρκειά της.
- Τρόπαια παιχνιδιών PS5 και PS4.
- Συνεδρίες που παίχτηκαν όσο το payload ήταν σταματημένο, ανακτημένες από το
  αρχείο καταγραφής του συστήματος.
- Ώρες που παίχτηκαν πριν εγκατασταθεί το payload, για τα παιχνίδια που βρίσκονται ακόμη στην κονσόλα.
- Ζωντανή κατάσταση «παίζει τώρα» στο προφίλ σας όσο τρέχει το payload.
- Λειτουργεί και χωρίς σύνδεση: οι συνεδρίες στέλνονται μόλις η κονσόλα συνδεθεί ξανά.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Στατιστικά του ίδιου προφίλ για το PS5: ώρες, παιχνίδια, τρόπαια και πλατινένια, ημερολόγιο δραστηριότητας, ρεκόρ και ώρες ανά μήνα" width="100%">
</p>

## Εγκατάσταση

1. Κατεβάστε το `gowithme.club_v<version>.elf` από την
   [τελευταία έκδοση](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Φορτώστε το με το Payload Manager. Στα Πολυμέσα (Media) προστίθεται η
   εφαρμογή gowithme.club.
3. Ανοίξτε την εφαρμογή και σαρώστε τον κωδικό QR με το τηλέφωνό σας ή
   εισαγάγετε τον κωδικό στο [gowithme.club/ps5](https://gowithme.club/ps5).
   Συνδεθείτε με Google, Telegram ή Discord. Την πρώτη φορά δημιουργείται νέος
   λογαριασμός.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Η εφαρμογή gowithme.club στην κονσόλα: «Συνδέστε αυτό το PS5 με το προφίλ σας», κωδικός QR και εξαψήφιος κωδικός" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Η εφαρμογή μετά τη σύνδεση: το όνομα του προφίλ, οι ώρες, τα παιχνίδια και τα τρόπαια που καταγράφηκαν σε αυτό το PS5" width="49%">
</p>

Δεν χρειάζεται αρχείο ρυθμίσεων.

## Συχνές ερωτήσεις

**Πώς βλέπω τις ώρες παιχνιδιού σε PS5 με jailbreak;**
Εκτελέστε το payload και συνδέστε την κονσόλα με το προφίλ σας στο
gowithme.club. Εκεί θα δείτε τις ώρες και όλες τις συνεδρίες κάθε παιχνιδιού.

**Καταγράφει και παιχνίδια homebrew;**
Ναι. Τα παιχνίδια homebrew και τα ports που εκτελούνται ως εφαρμογές έχουν
συνεδρίες και ώρες όπως κάθε άλλο παιχνίδι. Σε εξομοιωτή, ο χρόνος μετράει για
τον εξομοιωτή και όχι για κάθε παιχνίδι μέσα σε αυτόν. Τα περισσότερα παιχνίδια
homebrew δεν έχουν τρόπαια.

**Λειτουργούν τα τρόπαια σε PS5 με jailbreak;**
Αν ένα παιχνίδι ξεκλειδώσει τρόπαια στην κονσόλα σας, το payload τα προσθέτει
στο προφίλ σας στο gowithme.club. Το ίδιο δεν ξεκλειδώνει τρόπαια και δεν
στέλνει τίποτα στο PSN.

**Χρειάζομαι λογαριασμό PSN;**
Όχι. Το payload διαβάζει τη δραστηριότητα στην κονσόλα και τη στέλνει απευθείας
στο gowithme.club.

**Κάνει jailbreak στην κονσόλα;**
Όχι. Χρειάζεται κονσόλα που έχει ήδη jailbreak και μπορεί να φορτώνει payload
ELF.

**Πρέπει να τρέχει συνέχεια;**
Όχι. Οι συνεδρίες μένουν στο αρχείο καταγραφής του συστήματος και διαβάζονται
στην επόμενη εκκίνηση. Το ίδιο ισχύει και για τα τρόπαια.

**Στην ίδια κονσόλα παίζουν πολλά άτομα. Σε ποιο προφίλ πηγαίνουν τα παιχνίδια;**
Τα παιχνίδια κάθε προφίλ της κονσόλας πηγαίνουν στο προφίλ gowithme.club με το
οποίο είναι συνδεδεμένο. Όποιος συνέδεσε την κονσόλα έχει ήδη συνδεδεμένο το
δικό του προφίλ. Οι υπόλοιποι ανοίγουν την εφαρμογή από το δικό τους προφίλ
στην κονσόλα, σαρώνουν τον κωδικό που εμφανίζει και συνδέονται στον δικό τους
λογαριασμό. Στο τοπικό co-op το παιχνίδι καταγράφεται σε κάθε προφίλ που είναι
ενεργό στην κονσόλα.

**Μπορώ να απενεργοποιήσω τις ειδοποιήσεις;**
Ναι, με τον διακόπτη Ειδοποιήσεις στις Ρυθμίσεις της εφαρμογής. Ο κωδικός
σύνδεσης και τα μηνύματα ότι η κονσόλα ή κάποιο προφίλ δεν είναι συνδεδεμένα
εμφανίζονται κανονικά.

**Μπορώ να χρησιμοποιήσω το elfldr;**
Ναι, στείλτε το αρχείο στη θύρα 9021. Με το elfldr η κονσόλα μπορεί να μη δίνει
στο payload τα ονόματα των προφίλ, οπότε ο ιστότοπος δείχνει τα προφίλ με το id
τους.

**Συνεχίζει να λειτουργεί μετά από επανεκκίνηση;**
Με το Payload Manager, ναι: ξεκινά μετά από κάθε jailbreak, αν η Αυτόματη
εκκίνηση είναι ενεργοποιημένη στις Ρυθμίσεις της εφαρμογής gowithme.club. Με
άλλον loader, φορτώστε το ξανά μετά από κάθε jailbreak ή προσθέστε το στην
αυτόματη φόρτωση (autoload) του.

**Χρειάζεται σύνδεση στο Internet;**
Για να συνδέσετε την κονσόλα με το προφίλ, ναι: πρέπει να έχει πρόσβαση στο
gowithme.club μέσω HTTP. Αν αποκλείετε τις ενημερώσεις μέσω DNS, επιτρέψτε το
gowithme.club. Μετά τη σύνδεση, όσο η κονσόλα είναι εκτός δικτύου, τα δεδομένα
περιμένουν σε ουρά και στέλνονται μόλις επανέλθει η σύνδεση.

**Τι στέλνει;**
Το title ID και το όνομα του παιχνιδιού, τους χρόνους των συνεδριών, τα
τρόπαια που ξεκλειδώθηκαν, το όνομα του προφίλ της κονσόλας, το όνομα της
κονσόλας από τις ρυθμίσεις της, την έκδοση του firmware και ένα ανώνυμο
αναγνωριστικό κονσόλας, το hash του αναγνωριστικού υλικού της.

**Πώς το ενημερώνω;**
Φορτώστε το νέο αρχείο αντί για το παλιό. Η κονσόλα παραμένει συνδεδεμένη.

**Πώς το απεγκαθιστώ;**
Αφαιρέστε το payload από το Payload Manager ή σταματήστε να το φορτώνετε, και
επανεκκινήστε την κονσόλα. Στη συνέχεια διαγράψτε την εφαρμογή gowithme.club από
τα Πολυμέσα (Media) με OPTIONS και μετά Διαγραφή (Delete) και διαγράψτε το
`/data/gowithme.club` από την κονσόλα. Μπορείτε να αποσυνδέσετε την κονσόλα στις
ρυθμίσεις σας στο gowithme.club.

## Μεταγλώττιση από τον πηγαίο κώδικα

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # τεστ στον υπολογιστή, χωρίς κονσόλα
```

## Άλλες πλατφόρμες

- **Τροποποιημένες κονσόλες:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Επίσημοι λογαριασμοί:** PlayStation · Steam · Xbox · Nintendo · Discord, στο [gowithme.club](https://gowithme.club)

## Υποστήριξη

[Υποστήριξη στο Telegram](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
τα pull requests είναι ευπρόσδεκτα.

## Άδεια χρήσης

[MIT](../../LICENSE).

Ανεπίσημο homebrew, χωρίς σχέση με τη Sony Interactive Entertainment και χωρίς
την έγκρισή της. Τα PlayStation και PS5 είναι εμπορικά σήματα των αντίστοιχων
κατόχων τους.
