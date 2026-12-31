<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: todo o seu histórico de jogos em um só perfil, de consoles PS5, PS3 e Switch modificados e de contas oficiais PlayStation, Steam, Xbox e Nintendo" width="100%"></a>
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
  <b>Português (Brasil)</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="Última versão" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="PS5 com jailbreak" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="Licença MIT" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

Rastreador de tempo de jogo homebrew e de código aberto para PS5 com jailbreak.
Ele registra o tempo de jogo, as sessões de jogo e as horas jogadas nos jogos de
PS5, PS4 e homebrew, além dos seus troféus, e sincroniza tudo com o seu perfil
no [gowithme.club](https://gowithme.club). Não é preciso ter conta na PSN.

**Requisitos:** um PS5 com jailbreak e um carregador de ELF (Payload Manager ou elfldr), além de uma conta gratuita no gowithme.club.<br>
**Testado em:** PS5 com firmware 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="Um perfil no gowithme.club com os jogos de PS5: 208 horas de tempo de jogo e as horas jogadas em cada jogo" width="100%">
</p>

## Recursos

- Cada sessão de jogo com início, fim e duração.
- Troféus dos jogos de PS5 e PS4.
- Sessões jogadas com o payload parado, recuperadas do registro do sistema.
- Horas jogadas antes de instalar o payload, para os jogos que ainda estão no console.
- Status “jogando agora” em tempo real no seu perfil enquanto o payload está em execução.
- Funciona sem conexão: as sessões são enviadas quando o console volta a ficar online.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="As estatísticas do mesmo perfil no PS5: horas, jogos, troféus e platinas, um calendário de atividade, recordes e horas por mês" width="100%">
</p>

## Instalação

1. Baixe `gowithme.club_v<version>.elf` da
   [versão mais recente](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest).
2. Carregue o arquivo pelo Payload Manager. O app do gowithme.club aparece em
   Mídia.
3. Abra o app e escaneie o código QR com o celular ou digite o código em
   [gowithme.club/ps5](https://gowithme.club/ps5). Entre com Google, Telegram
   ou Discord; a conta é criada no primeiro acesso.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="O app do gowithme.club no console: “Vincule este PS5 ao seu perfil”, um código QR e um código de seis dígitos" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="O app depois da vinculação: o nome do perfil, as horas, os jogos e os troféus registrados neste PS5" width="49%">
</p>

Não é preciso nenhum arquivo de configuração.

## Perguntas frequentes

**Como ver as horas jogadas em um PS5 com jailbreak?**
Carregue o payload e vincule o console ao seu perfil do gowithme.club. O perfil
mostra as horas e todas as sessões de cada jogo.

**Ele também registra jogos homebrew?**
Sim. Jogos homebrew e ports que rodam como aplicativos têm sessões e horas como
qualquer outro jogo. Em um emulador, o tempo conta para o emulador, não para
cada jogo dentro dele. A maioria dos jogos homebrew não tem troféus.

**Os troféus funcionam em um PS5 com jailbreak?**
Se um jogo desbloquear troféus no seu console, o payload os adiciona ao seu
perfil do gowithme.club. Ele não desbloqueia troféus por conta própria e não
envia nada para a PSN.

**Preciso de uma conta PSN?**
Não. O payload lê a atividade no console e envia tudo direto para o gowithme.club.

**Ele faz o jailbreak do console?**
Não. É preciso um console que já tenha jailbreak e consiga carregar payloads ELF.

**Ele precisa ficar rodando o tempo todo?**
Não. As sessões ficam no registro do sistema e são lidas na próxima vez que ele
for iniciado. O mesmo vale para os troféus.

**Várias pessoas jogam no mesmo console. Para qual perfil vão os jogos?**
Os jogos de cada perfil do console vão para o perfil do gowithme.club ao qual
ele está vinculado. Quem vinculou o console fica com o próprio perfil. Os demais
abrem o app com o próprio perfil do console, escaneiam o código exibido e entram
na própria conta. No cooperativo local, o jogo vai para todos os perfis
conectados no console.

**Posso desativar as notificações?**
Sim, com a opção Notificações nas Configurações do app. O código de vinculação
e os avisos de que o console ou um perfil não está vinculado continuam
aparecendo.

**Posso usar o elfldr?**
Sim, envie o arquivo para a porta 9021. Com o elfldr, o console pode não passar
os nomes dos perfis para o payload, e, nesse caso, o site mostra os perfis pelo
id.

**Ele continua funcionando depois de reiniciar?**
Com o Payload Manager, sim: ele inicia depois de cada jailbreak se a opção
Início automático nas Configurações do app do gowithme.club estiver ativada. Com
outro carregador, carregue-o de novo depois de cada jailbreak ou coloque-o no
autoload dele.

**Precisa de internet?**
Para vincular o console, sim: ele precisa acessar o gowithme.club por HTTP. Se
você bloqueia as atualizações via DNS, libere o acesso ao gowithme.club. Depois
de vinculado, os dados ficam em fila enquanto o console está offline e são
enviados quando a conexão volta.

**O que ele envia?**
O title ID e o nome do jogo, os horários das sessões, os troféus desbloqueados, o
nome do perfil do console, o nome do console nas configurações, a versão do
firmware e um identificador anônimo do console, que é um hash do ID de hardware.

**Como atualizo?**
Carregue o arquivo novo no lugar do antigo. O console continua vinculado.

**Como removo?**
Remova o payload no Payload Manager, ou pare de carregá-lo, e reinicie o
console. Depois exclua o app do gowithme.club em Mídia (botão de opções, depois
Excluir) e apague `/data/gowithme.club` no console. Para desvincular o console,
desconecte-o nas suas configurações do gowithme.club.

## Compilar a partir do código-fonte

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # testes no computador, sem console
```

## Outras plataformas

- **Consoles modificados:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **Contas oficiais:** PlayStation · Steam · Xbox · Nintendo · Discord, no [gowithme.club](https://gowithme.club)

## Suporte

[Suporte no Telegram](https://t.me/gowithme_club_support) ·
[Issues no GitHub](https://github.com/gowithme-club/ps5-playtime-tracker/issues) ·
pull requests são bem-vindos.

## Licença

[MIT](../../LICENSE).

Homebrew não oficial, não afiliado à Sony Interactive Entertainment nem endossado
por ela. PlayStation e PS5 são marcas comerciais de seus respectivos
proprietários.
