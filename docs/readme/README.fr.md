<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club : tout votre historique de jeu dans un seul profil, depuis des consoles PS5, PS3 et Switch modifiées et des comptes officiels PlayStation, Steam, Xbox et Nintendo" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <a href="README.ja.md" lang="ja">日本語</a> ·
  <b>Français</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Dernière version" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 jailbreakée" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licence MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

Un outil homebrew open source de suivi du temps de jeu pour PS5 jailbreakée. Il
enregistre le temps de jeu, les sessions de jeu et les heures jouées dans les
jeux PS5, PS4 et homebrew, ainsi que vos trophées, et les synchronise avec votre
profil sur [gowithme.club](https://gowithme.club). Aucun compte PSN requis.

**Prérequis :** une PS5 jailbreakée avec un chargeur ELF (Payload Manager ou elfldr) et un compte gowithme.club gratuit.<br>
**Testé sur :** PS5 en firmware 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Un profil gowithme.club avec ses jeux PS5 : 208 heures de jeu et les heures jouées dans chaque jeu" width="100%">
</p>

## Fonctionnalités

- Chaque session de jeu avec son début, sa fin et sa durée.
- Les trophées des jeux PS5 et PS4.
- Les sessions jouées pendant que le payload était arrêté, récupérées dans le journal système.
- Les heures jouées avant l'installation du payload, pour les jeux encore présents sur la console.
- Statut « en jeu » en direct sur votre profil tant que le payload tourne.
- Fonctionne hors ligne : les sessions sont envoyées dès que la console est de nouveau en ligne.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Les statistiques PS5 du même profil : heures, jeux, trophées et platines, calendrier d’activité, records et heures par mois" width="100%">
</p>

## Installation

1. Téléchargez `gowithme.club_v<version>.elf` depuis la
   [dernière version](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Chargez-le avec Payload Manager. La tuile gowithme.club apparaît dans
   « Contenu multimédia ».
3. Ouvrez la tuile et scannez son code QR avec votre téléphone, ou saisissez le
   code sur [gowithme.club/ps5](https://gowithme.club/ps5). Connectez-vous avec
   Google, Telegram ou Discord ; un compte est créé à la première connexion.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="La tuile gowithme.club sur la console : « Associez cette PS5 à votre profil », un code QR et un code à six chiffres" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="La tuile après l’association : le nom du profil, les heures, les jeux et les trophées enregistrés sur cette PS5" width="49%">
</p>

Aucun fichier de configuration n’est nécessaire.

## Questions fréquentes

**Comment voir les heures jouées sur une PS5 jailbreakée ?**
Lancez le payload et associez la console à votre profil gowithme.club. Vous y
verrez les heures et toutes les sessions de chaque jeu.

**Les jeux homebrew sont-ils pris en compte ?**
Oui. Les jeux homebrew et les portages qui se lancent comme des applications ont
leurs sessions et leurs heures, comme n’importe quel autre jeu. Dans un
émulateur, le temps est attribué à l’émulateur, et non à chaque jeu qu’il fait
tourner. La plupart des homebrews n’ont pas de trophées.

**Les trophées fonctionnent-ils sur une PS5 jailbreakée ?**
Si un jeu débloque des trophées sur votre console, le payload les ajoute à votre
profil gowithme.club. Il ne débloque aucun trophée lui-même et n’envoie rien au
PSN.

**Faut-il un compte PSN ?**
Non. Le payload lit l’activité de la console et l’envoie directement à gowithme.club.

**Le payload sert-il à jailbreaker la console ?**
Non. Il faut une console déjà jailbreakée, capable de charger des payloads ELF.

**Doit-il tourner en permanence ?**
Non. Les sessions restent dans le journal système et sont récupérées au prochain
lancement. Il en va de même pour les trophées.

**Plusieurs personnes jouent sur la même console. À quel profil vont les jeux ?**
Les jeux de chaque profil de la console vont au profil gowithme.club auquel il
est associé. La personne qui a associé la console obtient son propre profil.
Les autres ouvrent la tuile depuis leur profil sur la console, scannent le code
qu’elle affiche et se connectent à leur propre compte. En coop locale, le jeu
est ajouté à chaque profil connecté sur la console.

**Puis-je désactiver les notifications ?**
Oui, avec l’interrupteur Notifications dans les Paramètres de la tuile. Le code
d’association et les messages indiquant que la console ou un profil n’est pas
associé s’affichent toujours.

**Puis-je utiliser elfldr ?**
Oui, envoyez le fichier sur le port 9021. Avec elfldr, la console peut ne pas
transmettre les noms des profils au payload ; le site affiche alors les profils
par leur identifiant.

**Reste-t-il actif après un redémarrage ?**
Avec Payload Manager, oui : il démarre après chaque jailbreak si Lancement auto
est activé dans les Paramètres de la tuile. Avec un autre chargeur, rechargez-le
après chaque jailbreak, ou ajoutez-le à son chargement automatique.

**Faut-il une connexion Internet ?**
Pour associer la console, oui : elle doit pouvoir joindre gowithme.club en HTTP.
Si vous bloquez les mises à jour par DNS, autorisez gowithme.club. Une fois la
console associée, les envois attendent dans une file tant qu’elle est hors ligne
et partent dès son retour en ligne.

**Qu’envoie-t-il ?**
Le title ID et le nom du jeu, les horaires des sessions, les trophées débloqués,
le nom du profil de la console, le nom de la console défini dans ses paramètres,
la version de son firmware et un identifiant anonyme de la console, un hachage
de son identifiant matériel.

**Comment le mettre à jour ?**
Chargez le nouveau fichier à la place de l’ancien. La console reste associée.

**Comment le désinstaller ?**
Supprimez le payload dans Payload Manager, ou arrêtez de le charger, puis
redémarrez la console. Supprimez ensuite la tuile gowithme.club dans « Contenu
multimédia » (touche OPTIONS, puis Supprimer) et `/data/gowithme.club` sur la
console. Pour dissocier la console, déconnectez-la dans vos paramètres sur
gowithme.club.

## Compiler à partir des sources

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # tests sur l’ordinateur, sans console
```

## Autres plateformes

- **Consoles modifiées :** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Comptes officiels :** PlayStation · Steam · Xbox · Nintendo · Discord, sur [gowithme.club](https://gowithme.club)

## Assistance

[Assistance sur Telegram](https://t.me/gowithme_club_support) ·
[Issues sur GitHub](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
les pull requests sont les bienvenues.

## Licence

[MIT](../../LICENSE).

Homebrew non officiel, ni affilié à Sony Interactive Entertainment, ni approuvé
par cette société. PlayStation et PS5 sont des marques de leurs propriétaires
respectifs.
