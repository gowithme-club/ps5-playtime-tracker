<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: koko pelihistoriasi yhdessä profiilissa, modatuilta PS5-, PS3- ja Switch-konsoleilta sekä virallisilta PlayStation-, Steam-, Xbox- ja Nintendo-tileiltä" width="100%"></a>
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
  <b>Suomi</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Uusin julkaisu" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="Jailbreakattu PS5" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT-lisenssi" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

Avoimen lähdekoodin homebrew-sovellus peliajan seurantaan jailbreakatulla
PS5:llä. Se kirjaa PS5-, PS4- ja homebrew-pelien peliajan, pelikerrat ja pelatut
tunnit sekä ansaitsemasi trophyt ja siirtää ne profiiliisi palvelussa
[gowithme.club](https://gowithme.club). PSN-tiliä ei tarvita.

**Vaatimukset:** jailbreakattu PS5, jossa on ELF-lataaja (Payload Manager tai elfldr), ja ilmainen tili palvelussa gowithme.club.<br>
**Testattu:** PS5:n järjestelmäohjelmisto 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Profiili palvelussa gowithme.club ja sen PS5-pelit: 208 tuntia peliaikaa ja kussakin pelissä pelatut tunnit" width="100%">
</p>

## Ominaisuudet

- Jokainen pelikerta alkamis- ja päättymisaikoineen ja kestoineen.
- PS5- ja PS4-pelien trophyt.
- Pelikerrat, joiden aikana payload ei ollut käynnissä, haetaan järjestelmälokista.
- Ennen payloadin asennusta pelatut tunnit niistä peleistä, jotka ovat yhä konsolilla.
- Reaaliaikainen ”pelaa nyt” -tila profiilissasi, kun payload on käynnissä.
- Toimii ilman verkkoyhteyttä: pelikerrat lähetetään, kun konsoli on taas verkossa.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Saman profiilin PS5-tilastot: tunnit, pelit, trophyt ja platinat, aktiivisuuskalenteri, ennätykset ja tunnit kuukausittain" width="100%">
</p>

## Asennus

1. Lataa `gowithme.club_v<version>.elf`
   [uusimmasta julkaisusta](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Käynnistä se Payload Manager -sovelluksessa. Mediasisältö-osioon ilmestyy
   gowithme.club-ruutu.
3. Avaa ruutu ja skannaa sen QR-koodi puhelimellasi tai syötä koodi
   osoitteessa [gowithme.club/ps5](https://gowithme.club/ps5). Kirjaudu sisään
   Google-, Telegram- tai Discord-tilillä; uusi tili luodaan ensimmäisellä
   kirjautumiskerralla.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="Ruutu gowithme.club konsolilla: ”Yhdistä tämä PS5 profiiliisi”, QR-koodi ja kuusinumeroinen koodi" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="Ruutu yhdistämisen jälkeen: profiilin nimi sekä tältä PS5-konsolilta kirjatut tunnit, pelit ja trophyt" width="49%">
</p>

Asetustiedostoa ei tarvita.

## Usein kysyttyä

**Miten näen pelatut tunnit jailbreakatulla PS5:llä?**
Käynnistä payload ja yhdistä konsoli profiiliisi palvelussa gowithme.club.
Profiilissa näkyvät jokaisen pelin tunnit ja kaikki pelikerrat.

**Seuraako se myös homebrew-pelejä?**
Kyllä. Sovelluksina toimivista homebrew-peleistä ja porteista kirjataan
pelikerrat ja tunnit kuten muistakin peleistä. Emulaattorissa aika lasketaan
emulaattorille, ei sen sisällä pelatuille peleille. Useimmissa homebrew-peleissä
ei ole trophyja.

**Toimivatko trophyt jailbreakatulla PS5:llä?**
Jos peli avaa trophyja konsolillasi, payload lisää ne profiiliisi palvelussa
gowithme.club. Se ei itse avaa trophyja eikä lähetä mitään PSN:ään.

**Tarvitsenko PSN-tilin?**
Et. Payload lukee pelaamisen tiedot konsolilta ja lähettää ne suoraan palveluun
gowithme.club.

**Tekeekö se konsolille jailbreakin?**
Ei. Se vaatii konsolin, jossa on jo jailbreak ja joka pystyy lataamaan
ELF-payloadeja.

**Pitääkö sen olla koko ajan käynnissä?**
Ei tarvitse. Pelikerrat säilyvät järjestelmälokissa, ja ne haetaan seuraavalla
käynnistyskerralla. Sama koskee trophyja.

**Samalla konsolilla pelaa useampi ihminen. Kenen profiiliin pelit menevät?**
Kunkin konsoliprofiilin pelit menevät siihen profiiliin palvelussa
gowithme.club, johon se on yhdistetty. Konsolin yhdistäneen henkilön pelit
menevät hänen omaan profiiliinsa. Muut avaavat ruudun omassa
konsoliprofiilissaan, skannaavat sen näyttämän koodin ja kirjautuvat omalle
tililleen. Paikallisessa yhteispelissä peli kirjataan jokaiselle konsoliin
kirjautuneelle profiilille.

**Voinko poistaa ilmoitukset käytöstä?**
Voit, ruudun Asetukset-näkymän Ilmoitukset-kytkimellä. Yhdistämiskoodi sekä
ilmoitukset siitä, ettei konsolia tai profiilia ole yhdistetty, näkyvät silti.

**Toimiiko se elfldr-lataajalla?**
Toimii, lähetä tiedosto porttiin 9021. Kun käytössä on elfldr, konsoli ei
välttämättä anna payloadille profiilien nimiä, ja sivusto näyttää profiilit
silloin niiden tunnisteilla.

**Säilyykö se uudelleenkäynnistyksen yli?**
Payload Managerilla kyllä: se käynnistyy jokaisen jailbreakin jälkeen, kun
ruudun Asetukset-näkymän Automaattikäynnistys-kytkin on päällä. Muulla
lataajalla lataa se uudelleen jokaisen jailbreakin jälkeen tai lisää se
lataajan autoload-listaan.

**Tarvitseeko se internetyhteyden?**
Konsolin yhdistämiseen kyllä: konsolin täytyy saada HTTP-yhteys palveluun
gowithme.club. Jos estät päivitykset DNS-suodattimella, salli gowithme.club.
Yhdistämisen jälkeen tiedot odottavat jonossa, kun konsoli on ilman yhteyttä,
ja lähtevät, kun yhteys palaa.

**Mitä se lähettää?**
Pelin title ID:n ja nimen, pelikertojen ajat, avatut trophyt, konsoliprofiilin
nimen, konsolin asetuksissa näkyvän nimen, järjestelmäohjelmiston version sekä
anonyymin konsolitunnisteen, joka on konsolin laitteistotunnisteen tiiviste.

**Miten päivitän sen?**
Käynnistä uusi tiedosto vanhan tilalla. Konsoli pysyy yhdistettynä.

**Miten poistan sen?**
Poista payload Payload Manager -sovelluksesta tai lopeta sen lataaminen.
Käynnistä sitten konsoli uudelleen, poista gowithme.club-ruutu
Mediasisältö-osiosta (OPTIONS-painike, sitten Poista) ja poista konsolilta
`/data/gowithme.club`. Konsolin yhdistämisen voit poistaa asetuksistasi
palvelussa gowithme.club.

## Kääntäminen lähdekoodista

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # testit tietokoneella, konsolia ei tarvita
```

## Muut alustat

- **Modatut konsolit:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Viralliset tilit:** PlayStation · Steam · Xbox · Nintendo · Discord palvelussa [gowithme.club](https://gowithme.club)

## Tuki

[Tuki Telegramissa](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
pull requestit ovat tervetulleita.

## Lisenssi

[MIT](../../LICENSE).

Epävirallinen homebrew, jolla ei ole yhteyttä Sony Interactive Entertainmentiin
ja jota se ei ole hyväksynyt. PlayStation ja PS5 ovat omistajiensa
tavaramerkkejä.
