<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: tutta la tua storia di gioco in un unico profilo, da console PS5, PS3 e Switch modificate e dagli account ufficiali PlayStation, Steam, Xbox e Nintendo" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <a href="README.ja.md" lang="ja">日本語</a> ·
  <a href="README.fr.md" lang="fr">Français</a> ·
  <a href="README.es.md" lang="es">Español</a> ·
  <a href="README.de.md" lang="de">Deutsch</a> ·
  <b>Italiano</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Ultima versione" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 con jailbreak" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licenza MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

Un tracker del tempo di gioco homebrew e open source per PS5 con jailbreak.
Registra tempo di gioco, sessioni di gioco e ore giocate nei giochi PS5, PS4 e
homebrew, oltre ai tuoi trofei, e sincronizza tutto con il tuo profilo su
[gowithme.club](https://gowithme.club). Non serve un account PSN.

**Requisiti:** una PS5 con jailbreak e ELF loader (Payload Manager o elfldr), e un account gowithme.club gratuito.<br>
**Testato su:** firmware PS5 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Un profilo gowithme.club con i suoi giochi PS5: 208 ore di gioco e le ore giocate in ciascun gioco" width="100%">
</p>

## Funzionalità

- Ogni sessione di gioco con inizio, fine e durata.
- Trofei dei giochi PS5 e PS4.
- Le sessioni giocate mentre il payload era fermo, recuperate dal registro di sistema.
- Le ore giocate prima dell'installazione del payload, per i giochi ancora presenti sulla console.
- Stato «sta giocando» in tempo reale sul tuo profilo mentre il payload è in esecuzione.
- Funziona offline: le sessioni vengono inviate quando la console torna online.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Le statistiche PS5 dello stesso profilo: ore, giochi, trofei e platini, un calendario delle attività, record e ore per mese" width="100%">
</p>

## Installazione

1. Scarica `gowithme.club_v<version>.elf` dall’[ultima
   versione](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Caricalo con Payload Manager. In Contenuti multimediali compare il riquadro
   gowithme.club.
3. Apri il riquadro e scansiona il suo codice QR con il telefono, oppure
   inserisci il codice su [gowithme.club/ps5](https://gowithme.club/ps5).
   Accedi con Google, Telegram o Discord; al primo accesso viene creato un
   nuovo account.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Il riquadro gowithme.club sulla console: «Collega questa PS5 al tuo profilo», un codice QR e un codice a sei cifre" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Il riquadro dopo il collegamento: il nome del profilo, le ore, i giochi e i trofei registrati su questa PS5" width="49%">
</p>

Non serve alcun file di configurazione.

## Domande frequenti

**Come vedo le ore giocate su una PS5 con jailbreak?**
Avvia il payload e collega la console al tuo profilo gowithme.club. Il profilo
mostra le ore e tutte le sessioni di ogni gioco.

**Registra anche i giochi homebrew?**
Sì. I giochi homebrew e i port che si avviano come app hanno sessioni e ore come
qualsiasi altro gioco. In un emulatore il tempo viene assegnato all’emulatore,
non ai singoli giochi al suo interno. La maggior parte degli homebrew non ha
trofei.

**I trofei funzionano su una PS5 con jailbreak?**
Se un gioco sblocca trofei sulla tua console, il payload li aggiunge al tuo
profilo gowithme.club. Non sblocca trofei da solo e non invia nulla al PSN.

**Serve un account PSN?**
No. Il payload legge l’attività sulla console e la invia direttamente a
gowithme.club.

**Esegue il jailbreak della console?**
No. Serve una console che abbia già il jailbreak e possa caricare payload ELF.

**Deve restare sempre in esecuzione?**
No. Le sessioni restano nel registro di sistema e vengono recuperate all’avvio
successivo. Lo stesso vale per i trofei.

**Sulla stessa console giocano più persone. A quale profilo vanno i giochi?**
I giochi di ogni profilo della console vanno al profilo gowithme.club a cui è
collegato. Chi ha collegato la console riceve i giochi sul proprio profilo. Gli
altri aprono il riquadro dal proprio profilo della console, scansionano il
codice che compare e accedono al proprio account. In co-op locale il gioco va a
ogni profilo che ha effettuato l’accesso sulla console.

**Posso disattivare le notifiche?**
Sì, con l’interruttore Notifiche nelle Impostazioni del riquadro. Il codice di
collegamento e gli avvisi che la console o un profilo non sono collegati
compaiono comunque.

**Posso usare elfldr?**
Sì, invia il file alla porta 9021. Con elfldr la console potrebbe non fornire
al payload i nomi dei profili; in quel caso il sito mostra i profili con il
loro ID.

**Resta attivo dopo un riavvio?**
Con Payload Manager, sì: parte dopo ogni jailbreak se Avvio automatico è attivo
nelle Impostazioni del riquadro. Con un altro loader, caricalo di nuovo dopo
ogni jailbreak, oppure aggiungilo al suo caricamento automatico.

**Serve Internet?**
Per collegare la console sì: deve raggiungere gowithme.club via HTTP. Se
blocchi gli aggiornamenti tramite DNS, consenti l’accesso a gowithme.club. Dopo
il collegamento, i dati restano in coda finché la console è offline e vengono
inviati appena torna online.

**Cosa invia?**
Il title ID e il nome del gioco, gli orari delle sessioni, i trofei sbloccati,
il nome del profilo della console, il nome della console preso dalle sue
impostazioni, la versione del firmware e un identificativo anonimo della
console, cioè un hash del suo ID hardware.

**Come lo aggiorno?**
Carica il nuovo file al posto del vecchio. La console resta collegata.

**Come lo rimuovo?**
Rimuovi il payload in Payload Manager, o smetti di caricarlo, e riavvia la
console. Poi elimina il riquadro gowithme.club in Contenuti multimediali (tasto
Options, poi Elimina) e `/data/gowithme.club` sulla console. Puoi scollegare la
console nelle impostazioni del tuo profilo su gowithme.club.

## Compilazione dal codice sorgente

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # test sul computer, senza console
```

## Altre piattaforme

- **Console modificate:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Account ufficiali:** PlayStation · Steam · Xbox · Nintendo · Discord, su [gowithme.club](https://gowithme.club)

## Supporto

[Supporto su Telegram](https://t.me/gowithme_club_support) ·
[Issue su GitHub](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
le pull request sono benvenute.

## Licenza

[MIT](../../LICENSE).

Homebrew non ufficiale, non affiliato a Sony Interactive Entertainment né
approvato da essa. PlayStation e PS5 sono marchi dei rispettivi proprietari.
