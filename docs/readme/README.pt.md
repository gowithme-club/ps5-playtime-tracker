<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 playtime tracker. gowithme.club: todo o teu historial de jogos num só perfil, de consolas PS5, PS3 e Switch modificadas e de contas oficiais PlayStation, Steam, Xbox e Nintendo" width="100%"></a>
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
  <b>Português (Portugal)</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Versão mais recente" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 com jailbreak" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licença MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 playtime tracker

Um rastreador de tempo de jogo homebrew, de código aberto, para a PS5 com
jailbreak. Regista o tempo de jogo, as sessões de jogo, as horas jogadas e os
troféus nos jogos de PS5 e PS4 e sincroniza-os com o teu perfil no
[gowithme.club](https://gowithme.club). Não precisas de conta PSN.

**Requisitos:** uma PS5 com jailbreak, um carregador de ELF (Payload Manager ou elfldr) e uma conta gratuita no gowithme.club.<br>
**Testado em:** PS5 com o firmware 13.40.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Um perfil no gowithme.club com jogos de PS5: 208 horas de jogo e as horas jogadas em cada jogo" width="100%">
</p>

## Funcionalidades

- Cada sessão de jogo com o início, o fim e a duração.
- Troféus dos jogos de PS5, lidos dos ficheiros de troféus da consola.
- Troféus dos jogos de PS4, lidos das notificações de troféus da consola.
- Sessões jogadas com o payload parado, recuperadas do registo do sistema.
- Horas jogadas antes de instalar o payload, para os jogos que ainda estão na consola.
- Estado «a jogar agora» em tempo real no teu perfil enquanto o payload está em
  execução.
- Os dados ficam em fila de espera na consola enquanto esta estiver sem ligação.
- Uma aplicação gowithme.club em Multimédia (Media): o código de vinculação com
  um código QR para o telemóvel e, depois de vinculada a consola, a última
  sincronização e o teu perfil.
- Notificações e aplicação em 28 idiomas, no idioma da consola.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="Estatísticas de PS5 do mesmo perfil: horas, jogos, troféus e platinas, um calendário de atividade, recordes e horas por mês" width="100%">
</p>

## Instalação

1. Transfere `gowithme.club_v<version>.elf` da
   [versão mais recente](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Carrega-o com o Payload Manager. A consola mostra um código de seis dígitos e
   a aplicação gowithme.club aparece em Multimédia (Media).
3. Abre a aplicação e lê o código QR com o telemóvel, ou introduz o código em
   [gowithme.club/ps5](https://gowithme.club/ps5). Inicia sessão com Google,
   Telegram ou Discord; no primeiro início de sessão é criada uma conta nova.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="A aplicação gowithme.club na consola: «Vincula esta PS5 ao teu perfil», um código QR e um código de seis dígitos" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="A aplicação depois da vinculação: o nome do perfil e as horas, os jogos e os troféus registados nesta PS5" width="49%">
</p>

Não é preciso nenhum ficheiro de configuração.

## Perguntas frequentes

**Como registar o tempo de jogo numa PS5 com jailbreak?**
Executa este payload e vincula-o a um perfil no gowithme.club com o código
mostrado no ecrã. As sessões, as horas e os troféus aparecem depois no perfil.

**Preciso de uma conta PSN?**
Não. O payload lê a atividade na consola e envia-a diretamente para o
gowithme.club.

**Faz jailbreak à consola?**
Não. Precisa de uma consola que já tenha jailbreak e consiga carregar payloads
ELF.

**Tem de estar sempre em execução?**
Não. As sessões ficam no registo do sistema e são recuperadas no arranque
seguinte. As notificações de troféus de PS4 desaparecem passado algum tempo,
por isso executa o payload com regularidade se jogares jogos de PS4.

**Várias pessoas jogam na mesma consola. Em que perfil ficam os jogos?**
Os jogos de cada perfil da consola vão para o perfil do gowithme.club a que
esse perfil está vinculado. Quem vinculou a consola fica com o seu próprio
perfil. Os restantes abrem a aplicação com sessão iniciada no seu perfil da
consola, leem o código que esta mostra e iniciam sessão na sua própria conta.
No modo cooperativo local, o jogo conta para todos os perfis com sessão
iniciada na consola.

**Posso desativar as notificações?**
Sim, com o interruptor Notificações nas Definições da aplicação. O código de
vinculação e os avisos de que a consola ou um perfil não estão vinculados
continuam a aparecer.

**Posso usar o elfldr?**
Sim, envia o ficheiro para a porta 9021. Com o elfldr, a consola pode não dar ao
payload os nomes dos perfis e, nesse caso, o site mostra os perfis pelo ID.

**Continua a funcionar depois de reiniciar?**
Com o Payload Manager, sim: da primeira vez que é executado, o payload
adiciona-se ao carregamento automático do Payload Manager e inicia depois de
cada jailbreak. O interruptor Início automático nas Definições da aplicação
desativa isso. Com outro carregador, volta a carregá-lo depois de cada
jailbreak ou adiciona-o ao carregamento automático (autoload) desse carregador.

**Precisa de internet?**
Para vincular a consola, sim: tem de conseguir aceder ao gowithme.club por HTTP.
Se bloqueias as atualizações por DNS, permite o acesso ao gowithme.club. Depois
de vinculada, os dados ficam em fila de espera enquanto a consola estiver sem
ligação e são enviados quando a ligação voltar.

**O que é enviado?**
O title ID e o nome do jogo, os horários das sessões, os troféus desbloqueados,
o nome do perfil da consola, o nome da consola nas definições, a versão do
firmware e um identificador anónimo da consola, que é um hash do seu ID de
hardware.

**Como o removo?**
Deixa de carregar o payload, elimina a aplicação gowithme.club em Multimédia
(Media) com o botão Options e a opção Eliminar (Delete) e apaga
`/data/gowithme.club` na consola. Para desvincular a consola, remove-a nas tuas
definições do gowithme.club.

## Compilar a partir do código-fonte

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # testes no computador, sem consola
```

## Outras plataformas

- **Consolas modificadas:** [PS3 playtime tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch playtime tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Contas oficiais:** PlayStation · Steam · Xbox · Nintendo · Discord, no [gowithme.club](https://gowithme.club)

## Suporte

[Suporte no Telegram](https://t.me/gowithme_club_support) ·
[GitHub Issues](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
os pull requests são bem-vindos.

## Licença

[MIT](../../LICENSE).

Homebrew não oficial, sem qualquer afiliação nem aprovação da Sony Interactive
Entertainment. PlayStation e PS5 são marcas comerciais dos respetivos
proprietários.
