<p align="center">
  <a href="https://gowithme.club"><img src="../../.github/assets/banner.png" alt="PS5 Playtime Tracker. gowithme.club: 모든 게임 기록을 하나의 프로필에. 탈옥하거나 CFW를 설치한 PS5, PS3, Switch 콘솔부터 PlayStation, Steam, Xbox, Nintendo 공식 계정까지" width="100%"></a>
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
  <b>한국어</b> ·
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
  <a href="https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest"><img alt="최신 릴리스" src="https://img.shields.io/github/v/release/gowithme-club/ps5-playtime-tracker?style=flat-square&labelColor=131C16&color=C7F547&label=release"></a>
  <img alt="탈옥한 PS5" src="https://img.shields.io/badge/PS5-jailbroken-C7F547?style=flat-square&labelColor=131C16">
  <a href="../../LICENSE"><img alt="MIT 라이선스" src="https://img.shields.io/badge/license-MIT-C7F547?style=flat-square&labelColor=131C16"></a>
</p>

# PS5 Playtime Tracker

탈옥한 PS5용 오픈 소스 홈브류 플레이 시간 트래커입니다. PS5, PS4, 홈브류 게임의 플레이 시간, 플레이 기록, 누적 플레이 시간과 트로피를 기록해 [gowithme.club](https://gowithme.club) 프로필에 동기화합니다. PSN 계정은 필요 없습니다.

**필요 사항:** ELF 로더(Payload Manager 또는 elfldr)를 쓸 수 있는 탈옥한 PS5, 무료 gowithme.club 계정.<br>
**테스트 환경:** PS5 펌웨어 8.40, 9.60, 10.01, 11.60, 13.40, 13.60, 14.42.

<p align="center">
  <img src="../../.github/assets/profile.png" alt="PS5 게임이 표시된 gowithme.club 프로필: 총 플레이 시간 208시간과 게임별 플레이 시간" width="100%">
</p>

## 기능

- 플레이할 때마다 시작 시각, 종료 시각, 플레이 시간을 기록합니다.
- PS5와 PS4 게임의 트로피를 기록합니다.
- 페이로드가 꺼져 있던 동안의 플레이도 시스템 로그에서 복구합니다.
- 페이로드 설치 전에 플레이한 시간도 콘솔에 남아 있는 게임에 한해 가져옵니다.
- 페이로드가 실행 중일 때 프로필에 실시간으로 “플레이 중” 상태가 표시됩니다.
- 오프라인에서도 작동합니다. 플레이 기록은 콘솔이 다시 온라인이 되면 전송됩니다.

<p align="center">
  <img src="../../.github/assets/profile-stats.png" alt="같은 프로필의 PS5 통계: 플레이 시간, 게임 수, 트로피와 플래티넘 트로피, 활동 캘린더, 최고 기록, 월별 플레이 시간" width="100%">
</p>

## 설치

1. [최신 릴리스](https://github.com/gowithme-club/ps5-playtime-tracker/releases/latest)에서 `gowithme.club_v<version>.elf`를 다운로드하세요.
2. Payload Manager로 실행하세요. 미디어에 gowithme.club 타일이 나타납니다.
3. 타일을 열어 스마트폰으로 QR 코드를 스캔하거나 [gowithme.club/ps5](https://gowithme.club/ps5)에서 코드를 입력하세요. Google, Telegram, Discord 중 하나로 로그인하면 됩니다. 처음 로그인하면 새 계정이 만들어집니다.

<p align="center">
  <img src="../../.github/assets/tile-code.png" alt="콘솔의 gowithme.club 타일: “이 PS5를 프로필에 연결하세요”, QR 코드, 6자리 코드" width="49%">
  <img src="../../.github/assets/tile-linked.png" alt="연결 후의 타일: 프로필 이름과 이 PS5에서 기록된 플레이 시간, 게임 수, 트로피 수" width="49%">
</p>

설정 파일은 필요 없습니다.

## 자주 묻는 질문

**탈옥한 PS5에서 플레이 시간을 어떻게 확인하나요?**
페이로드를 실행하고 콘솔을 gowithme.club 프로필에 연결하세요. 프로필에서 게임별 플레이 시간과 모든 플레이 기록을 볼 수 있습니다.

**홈브류 게임도 기록되나요?**
네. 앱으로 실행되는 홈브류 게임과 포팅 게임도 다른 게임과 똑같이 플레이 기록과 플레이 시간이 남습니다. 에뮬레이터에서는 시간이 그 안의 게임별로가 아니라 에뮬레이터에 기록됩니다. 홈브류 게임에는 대부분 트로피가 없습니다.

**탈옥한 PS5에서도 트로피가 작동하나요?**
콘솔에서 트로피를 획득하면 페이로드가 이를 gowithme.club 프로필에 추가합니다. 페이로드가 직접 트로피를 해제하지는 않으며, PSN으로는 아무것도 보내지 않습니다.

**PSN 계정이 필요한가요?**
아니요. 페이로드가 콘솔의 활동을 읽어 gowithme.club으로 직접 보냅니다.

**이 페이로드로 콘솔을 탈옥할 수 있나요?**
아니요. 이미 탈옥되어 ELF 페이로드를 실행할 수 있는 콘솔이 필요합니다.

**항상 실행해 두어야 하나요?**
아니요. 플레이 기록은 시스템 로그에 남아 있다가 다음에 실행할 때 반영됩니다. 트로피도 마찬가지입니다.

**콘솔 한 대를 여러 명이 씁니다. 게임은 누구의 프로필에 기록되나요?**
게임은 콘솔 사용자별로, 그 사용자와 연결된 gowithme.club 프로필에 기록됩니다. 콘솔을 연결한 사람의 게임은 그 사람의 프로필에 기록됩니다. 다른 사람은 자신의 사용자로 콘솔에 로그인한 상태에서 타일을 열고, 표시된 코드를 스캔해 자신의 계정으로 로그인하세요. 로컬 협동 플레이에서는 콘솔에 로그인한 모든 사용자에게 게임이 기록됩니다.

**알림을 끌 수 있나요?**
네. 타일의 설정에 있는 알림 스위치로 끌 수 있습니다. 단, 연결 코드와 콘솔이나 프로필이 연결되지 않았다는 알림은 계속 표시됩니다.

**elfldr로도 쓸 수 있나요?**
네. 파일을 9021번 포트로 보내세요. elfldr로 실행하면 콘솔이 페이로드에 사용자 이름을 넘겨주지 않을 수 있으며, 이때 사이트에는 프로필이 ID로 표시됩니다.

**재부팅한 뒤에도 실행되나요?**
Payload Manager를 쓰면 네. 타일의 설정에서 자동 실행이 켜져 있으면 탈옥할 때마다 실행됩니다. 다른 로더에서는 탈옥할 때마다 다시 실행하거나, 로더의 자동 실행 목록에 추가하세요.

**인터넷 연결이 필요한가요?**
콘솔을 연결할 때는 필요합니다. HTTP로 gowithme.club에 접속할 수 있어야 합니다. DNS로 업데이트를 차단했다면 gowithme.club은 허용하세요. 연결한 뒤에는 콘솔이 오프라인인 동안 기록이 대기열에 쌓였다가, 다시 온라인이 되면 전송됩니다.

**무엇을 전송하나요?**
게임의 타이틀 ID와 이름, 플레이 시작·종료 시각, 획득한 트로피, 콘솔 사용자 이름, 콘솔 설정에 있는 콘솔 이름, 펌웨어 버전, 그리고 하드웨어 ID의 해시인 익명 콘솔 식별자입니다.

**어떻게 업데이트하나요?**
기존 파일 대신 새 파일을 실행하세요. 콘솔 연결은 유지됩니다.

**어떻게 삭제하나요?**
Payload Manager에서 페이로드를 삭제하거나 페이로드 실행을 멈춘 뒤 콘솔을 다시 시작하세요. 그런 다음 미디어에서 gowithme.club 타일을 삭제하고(OPTIONS 버튼을 누르고 삭제 선택), 콘솔에서 `/data/gowithme.club`을 지우세요. 콘솔 연결은 gowithme.club 설정에서 해제할 수 있습니다.

## 소스에서 빌드

```bash
brew install llvm@18
curl -LO https://github.com/ps5-payload-dev/sdk/releases/latest/download/ps5-payload-sdk.zip
unzip ps5-payload-sdk.zip -d ~
make          # dist/gowithme.club_v<version>.elf
make test     # 호스트 테스트, 콘솔 불필요
```

## 다른 플랫폼

- **탈옥·CFW 콘솔:** [PS3 Playtime Tracker](https://github.com/gowithme-club/ps3-playtime-tracker) · [Switch Playtime Tracker](https://github.com/gowithme-club/switch-playtime-tracker)
- **공식 계정:** PlayStation · Steam · Xbox · Nintendo · Discord ([gowithme.club](https://gowithme.club)에서 연결)

## 지원

[Telegram 지원](https://t.me/gowithme_club_support) · [GitHub 이슈](https://github.com/gowithme-club/ps5-playtime-tracker/issues) · 풀 리퀘스트도 환영합니다.

## 라이선스

[MIT](../../LICENSE).

비공식 홈브류이며 Sony Interactive Entertainment와 제휴하거나 그 승인을 받지 않았습니다. PlayStation 및 PS5는 각 소유자의 상표입니다.
