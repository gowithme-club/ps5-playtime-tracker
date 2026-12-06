<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 playtime tracker. gowithme.club: todo tu historial de juego en un solo perfil, de consolas PS5, PS3 y Switch modificadas y de cuentas oficiales de PlayStation, Steam, Xbox y Nintendo" width="100%"></a>
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.ru.md" lang="ru">Русский</a> ·
  <a href="README.ja.md" lang="ja">日本語</a> ·
  <a href="README.fr.md" lang="fr">Français</a> ·
  <b>Español</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Última versión" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 con jailbreak" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licencia MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 playtime tracker

Tracker homebrew de código abierto para PS5 con jailbreak. Registra el tiempo
de juego, las sesiones de juego, las horas jugadas y los trofeos de tus juegos
de PS5 y PS4, y los sincroniza con tu perfil de
[gowithme.club](https://gowithme.club). No necesitas cuenta de PSN.

**Requisitos:** una PS5 con jailbreak que tenga un cargador de ELF (Payload Manager o elfldr) y una cuenta gratuita de gowithme.club.<br>
**Probado en:** PS5 con firmware 13.40.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Un perfil de gowithme.club con sus juegos de PS5: 208 horas de juego y las horas jugadas en cada juego" width="100%">
</p>

## Funciones

- Cada sesión de juego con su inicio, su fin y su duración.
- Trofeos de los juegos de PS5, leídos de los archivos de trofeos de la consola.
- Trofeos de los juegos de PS4, leídos de las notificaciones de trofeos de la
  consola.
- Sesiones jugadas mientras el payload estaba detenido, recuperadas del
  registro del sistema.
- Horas jugadas antes de instalar el payload, para los juegos que siguen en la consola.
- Estado «jugando ahora» en directo en tu perfil mientras el payload está en
  ejecución.
- Los datos esperan en cola en la consola mientras está sin conexión.
- La aplicación gowithme.club en Multimedia: el código de vinculación con un
  código QR para tu teléfono y, una vez vinculada la consola, la última
  sincronización y tu perfil.
- Notificaciones y aplicación en 28 idiomas, en el idioma de la consola.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Estadísticas de PS5 del mismo perfil: horas, juegos, trofeos y platinos, un calendario de actividad, récords y horas por mes" width="100%">
</p>

## Instalación

1. Descarga `gowithme.club_v<version>.elf` de la
   [última versión](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Cárgalo con Payload Manager. La consola muestra un código de seis dígitos
   y en Multimedia aparece la aplicación gowithme.club.
3. Abre la aplicación y escanea su código QR con tu teléfono, o escribe el
   código en [gowithme.club/ps5](https://gowithme.club/ps5). Inicia sesión con
   Google, Telegram o Discord; la cuenta se crea al iniciar sesión por primera
   vez.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="La aplicación gowithme.club en la consola: «Vincula esta PS5 con tu perfil», un código QR y un código de seis dígitos" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="La aplicación tras la vinculación: el nombre del perfil y las horas, los juegos y los trofeos registrados en esta PS5" width="49%">
</p>

No hace falta ningún archivo de configuración.

## Preguntas frecuentes

**¿Cómo registro el tiempo de juego en una PS5 con jailbreak?**
Carga este payload y vincula la consola con un perfil de gowithme.club mediante
el código que aparece en pantalla. A partir de ahí, las sesiones, las horas y
los trofeos aparecen en el perfil.

**¿Necesito una cuenta de PSN?**
No. El payload lee la actividad de la consola y la envía directamente a
gowithme.club.

**¿Sirve para hacer jailbreak a la consola?**
No. Necesita una consola que ya tenga jailbreak y pueda cargar payloads ELF.

**¿Tiene que estar siempre en ejecución?**
No. Las sesiones se quedan en el registro del sistema y el payload las recoge
la próxima vez que se inicia. Las notificaciones de trofeos de PS4 desaparecen
pasado un tiempo, así que, si juegas a juegos de PS4, carga el payload con
regularidad.

**Varias personas juegan en una misma consola. ¿A qué perfil van los juegos?**
Los juegos de cada perfil de la consola van al perfil de gowithme.club con el
que está vinculado. Quien vinculó la consola ya tiene vinculado su propio
perfil. Los demás abren la aplicación con la sesión iniciada en su perfil,
escanean el código que muestra e inician sesión en su propia cuenta. En el
cooperativo local, el juego se suma a todos los perfiles con la sesión iniciada
en la consola.

**¿Puedo desactivar las notificaciones?**
Sí, con el interruptor Notificaciones de los Ajustes de la aplicación. El
código de vinculación y los avisos de que la consola o un perfil no están
vinculados se siguen mostrando.

**¿Puedo usar elfldr?**
Sí, envía el archivo al puerto 9021. Con elfldr, puede que la consola no le dé
al payload los nombres de los perfiles, y entonces el sitio muestra cada perfil
por su ID.

**¿Sigue funcionando después de reiniciar?**
Con Payload Manager, sí: la primera vez que se ejecuta, el payload se añade
solo a la carga automática de Payload Manager y se inicia después de cada
jailbreak. El interruptor Inicio automático de los Ajustes de la aplicación lo
desactiva. Con otro cargador, vuelve a cargarlo después de cada jailbreak o
añádelo a su carga automática.

**¿Necesita internet?**
Para vincular la consola, sí: tiene que poder conectarse a gowithme.club por
HTTP. Si bloqueas las actualizaciones por DNS, permite el acceso a
gowithme.club. Una vez vinculada, los datos esperan en cola mientras la consola
está sin conexión y se envían en cuanto vuelve a conectarse.

**¿Qué envía?**
El title ID y el nombre del juego, los horarios de las sesiones, los trofeos
desbloqueados, el nombre del perfil de la consola, el nombre de la consola que
figura en sus ajustes, la versión de su firmware y un identificador anónimo de
la consola, un hash de su ID de hardware.

**¿Cómo lo desinstalo?**
Deja de cargar el payload, elimina la aplicación gowithme.club de Multimedia
(botón OPTIONS y luego Eliminar) y borra `/data/gowithme.club` de la consola.
Para desvincular la consola, quítala en tus ajustes de gowithme.club.

## Compilar desde el código fuente

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # pruebas en el host, sin consola
```

## Otras plataformas

- **Consolas modificadas:** [PS3 playtime tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch playtime tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Cuentas oficiales:** PlayStation · Steam · Xbox · Nintendo · Discord, en [gowithme.club](https://gowithme.club)

## Soporte

[Soporte en Telegram](https://t.me/gowithme_club_support) ·
[Incidencias en GitHub](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
se aceptan pull requests.

## Licencia

[MIT](../../LICENSE).

Homebrew no oficial, no afiliado a Sony Interactive Entertainment ni
respaldado por ella. PlayStation y PS5 son marcas comerciales de sus
respectivos propietarios.
