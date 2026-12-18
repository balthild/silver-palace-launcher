# 실버 팰리스 맥 런처 (비공식, 실험)

[English](../README.md) · **한국어** · [日本語](README.ja.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [ไทย](README.th.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [Русский](README.ru.md) · [Português (Brasil)](README.pt-BR.md) · [Bahasa Indonesia](README.id.md)

질문과 문제 해결: [디스코드 커뮤니티](https://discord.gg/y9mxJv2ctT)에 들어와 주세요.

애플 실리콘 맥에서 실버 팰리스 PC판을 Wine과 D3DMetal(Apple GPTK)로 실행하는 런처예요.
Elementa Games, Apple, CodeWeavers와 관련 없는 비공식 프로젝트예요. 게임 계정에 생기는 문제는 본인 책임이에요.

## 필요한 것

| | |
|---|---|
| 칩 | 애플 실리콘 (M1 이상). 인텔 맥은 지원하지 않아요 |
| macOS | 27 권장. 26.6 이상에서 게임이 켜지는 걸 확인했어요. macOS 26.2에서는 게임 창이 뜨지 않고 메모리만 늘어요 ([#6](https://github.com/SELCORE/silver-palace-launcher/issues/6)). 같은 맥을 macOS 27로 올리면 켜져요. 26.3~26.5는 아직 확인 못 했어요. 런처는 14 Sonoma부터 열리고, 27보다 낮으면 게임시작 전에 한 번 업데이트를 권해요 |
| Rosetta 2 | 필요해요. 터미널에서 `softwareupdate --install-rosetta --agree-to-license` |
| 저장 공간 | 게임에 115GB (공식 PC 요구 사양, macOS 기준으로는 약 124GB), Wine에 약 1GB. 게임을 받기 전에 런처가 남은 공간을 확인해요 |
| Apple GPTK | 권장해요 (아래 [D3DMetal](#d3dmetal-apple-gptk) 참고) |

### 맥 예상 사양 (추정)

테스트로 확인한 한계가 아니라 추정치예요. 아래 [맥 호환성](#맥-호환성-지금까지-받은-보고) 표의 보고를 바탕으로 했고, 필드와 전투 수치는 보고가 오는 대로 채워요. 윈도우 PC 게임을 Wine과 Rosetta 2로 돌리기 때문에 공식 윈도우 사양(최소 GTX 1060과 RAM 12GB, 권장 RTX 3060과 16GB)보다 넉넉해야 해요.

| | 최소 (추정) | 권장 (추정) | 테스트한 맥 |
|---|---|---|---|
| 칩 | M1 Pro, M2 Pro, M3, M4 | M3 Max, M4 Pro, M5 Pro 이상 | M5 Pro (GPU 16코어) |
| 메모리 | 16GB (8GB 맥은 원활하지 않을 거예요) | 24GB 이상 | |
| macOS | 26.6 | 27 이상 | 27 |
| 남은 공간 | 게임 115GB + Wine 약 1GB | 같음, 패치 받을 여유까지 | |
| 실버 와인 | 저사양 (받기 약 56MB, 디스크 약 1GB 절약, 더 빨라지지는 않아요) | 기본 | 둘 다 |
| 게임 설정 | 낮은 품질, 업스케일러 켜기, 30 FPS 제한 | 높은 품질, DLSS (MetalFX), 60 FPS | 타이틀 화면, 3600x2338, 높은 품질: 60Hz에서 60 FPS (GPU 프레임당 약 12ms), 120Hz에서 DLSS (MetalFX)로 107-120 FPS. 60 FPS일 때 게임이 메모리 약 2.2-2.8GB, CPU 코어 1.5-2.5개를 썼어요 |

### 맥 호환성 (지금까지 받은 보고)

플레이어와 개발자가 자기 맥에서 직접 본 결과예요. 한 줄이 보고 하나예요. 표에 없는 맥도 될 수 있어요.

| 맥 | 칩 | 메모리 | macOS | 그래픽 | 결과 | 내용 | 출처 |
|---|---|---|---|---|---|---|---|
| MacBook Pro (Mac17,9) | M5 Pro, 16-core GPU | 24 GB | 27.0.1 | DXMT | ✅ 플레이 가능 | 12/14 플레이, Metal HUD로 측정 (장면은 기록 안 함, 60 FPS로 묶임): 평균 50-58 FPS, 긴 판에서 가장 낮은 1초는 10-36 FPS. Metal HUD의 프로세스 메모리는 최고 약 16GB | 개발자 |
| Mac17,2 | M5 | 16 GB | 27.2.1 | D3DMetal 4.0 beta 4 | ✅ 플레이 가능 | 26.2 줄과 같은 맥이에요. macOS를 올린 뒤 켜졌어요. 게임 안 웹 페이지(유저 센터)가 DX11에서 게임을 꺼 버렸는데 v0.3.32에서 고쳤어요 | [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6), [#12](https://github.com/SELCORE/silver-palace-launcher/issues/12) |
| Mac mini | M6 (as reported) | 16 GB | 27.2 | D3DMetal 4.0 beta 4 | ✅ 플레이 가능 | 4K 화면 1배: v0.3.21부터 MetalFX와 함께 3840x2160으로 그려요 | [#8](https://github.com/SELCORE/silver-palace-launcher/issues/8) |
| Mac16,9 | M4 Max | 64 GB | 27.2.1, 26.6.2 | DXMT, D3DMetal 3.0 | ⚠️ 플레이 가능, 문제 있음 | 두 버전 모두 게임 창이 떠요. 기본 브라우저를 사파리에서 크롬으로 바꾼 뒤에야 로그인됐어요 | [#7](https://github.com/SELCORE/silver-palace-launcher/issues/7) |
| MacBook Pro | M5 Max, 32-core GPU | — | 27.2.1 | D3DMetal 3.0 | ⚠️ 플레이 가능, 문제 있음 | 4K 아주 높음 + DLSS 품질: 15분쯤 지나 대화 장면에서 GPU가 멈췄어요. MetalFX를 끄고 볼류메트릭 안개와 조명을 중간으로 낮추니 괜찮았어요 | Reddit |
| — | M4 Pro | — | 27.2.1 | D3DMetal, DX11 | ⚠️ 플레이 가능, 문제 있음 | DX11에서 게임 안 로그인 창이 까맣게 나왔어요. DirectX를 자동이나 DX12로 두니 괜찮았어요 | Discord |
| Mac17,3 | M5 | 16 GB | 26.6.2 | DXMT | ✅ 플레이 가능 | 보고한 분이 플레이했고 부드럽게 돌았다고 했어요 | [#11](https://github.com/SELCORE/silver-palace-launcher/issues/11) |
| Mac17,2 | M5 | 16 GB | 26.2 | DXMT, D3DMetal | ❌ 게임 창이 안 떠요 | 두 엔진 모두 메모리가 1초에 약 125MB씩 늘고 창이 끝내 안 떠요 | [#5](https://github.com/SELCORE/silver-palace-launcher/issues/5), [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6) |
| Mac16,6 | M4 Max | 36 GB | 15.5 | D3DMetal 3.0 | ❌ 게임 창이 안 떠요 | 메모리가 1초에 약 100MB씩 27GB까지 늘고 창이 안 떠요 | [#9](https://github.com/SELCORE/silver-palace-launcher/issues/9) |

아직 보고가 없는 것: macOS 26.3~26.5, 메모리 8GB 맥, M1·M2 칩, 그리고 필드와 전투의 FPS와 메모리예요. **내 맥 추가하기:** **설정 > 그래픽 > Metal HUD**를 켜고 게임을 맨 앞에 둔 채 한동안 플레이한 다음, **문제 보고 > 잘 돼요: 내 맥 결과 공유**를 골라 주세요. 보고서에 맥, macOS, 설정과 함께 마지막 판의 1분마다 메모리, CPU, FPS가 들어가요 (창이 뜬 뒤 처음 5분, 보통 타이틀과 로그인은 따로 세요). Metal HUD를 끄면 메모리와 CPU만 들어가요.

## 설치

1. [Releases](https://github.com/SELCORE/silver-palace-launcher/releases/latest)에서 `SilverPalaceLauncher.dmg`를 받아요.
2. 디스크 이미지를 열고 **Silver Palace Launcher**를 **응용 프로그램** 폴더로 끌어다 놓아요.
3. 응용 프로그램에서 열어요. 공증받지 않은 앱이라 처음 한 번은 macOS가 막아요. **시스템 설정 > 개인정보 보호 및 보안**에서 **그래도 열기**를 한 번 눌러 주세요.

## 시작하기

처음 열면 런처 언어를 물어요. 게임이 지원하는 12개 언어 중에서 고르고, 나중에 **설정 > 런처**에서 바꿀 수 있어요.

오른쪽 아래 큰 단추가 다음 할 일을 보여 줘요. 차례대로 누르면 돼요.

1. **준비 시작**: 실버 팰리스용으로 빌드한 Wine(실버 와인)을 받고 Windows 환경을 만들어요.
2. **다운로드**: [공식 사이트](https://silverpalace.elementagames.com)의 PC 설치 파일을 받아 Wine에서 실행해 공식 실행기를 설치하고, 바로 3단계로 이어져요. 설치 창의 안내와 약관 동의는 직접 진행해 주세요.
3. **게임 받기**: 공식 실행기가 창을 숨긴 채 뒤에서 게임(약 42GB)을 받아요. 진행은 왼쪽 카드에 보여요.
4. **게임시작**: 숨겨 둔 공식 실행기가 게임을 켜요. 게임은 공식 실행기가 켜야만 실행돼서, 런처가 공식 실행기의 시작 단추를 대신 눌러요. 계정 로그인은 게임 안에서 해요.

게임 업데이트도 공식 실행기가 뒤에서 해요. 공식 실행기 화면을 직접 보려면 **실행기 보기**를 눌러요.

## D3DMetal (Apple GPTK)

실버 팰리스는 언리얼 엔진 5 게임이라 DirectX 12를 쓸 수 있는 D3DMetal이 기본 그래픽 엔진이에요. D3DMetal은 재배포할 수 없어서 직접 받아야 해요. [developer.apple.com](https://developer.apple.com/download/all/?q=Evaluation%20environment%20for%20Windows%20games)에서 Apple 계정으로 "Evaluation environment for Windows games"를 받아 **설정 > 그래픽**에서 가져와요. 없으면 DXMT로 DirectX 11 모드로 켜요.

## 설정 (⌘,)

- **게임**: 설치된 게임과 공식 실행기, 게임 폴더 검사, DirectX(자동/DX11/DX12), 게임 인자
- **Wine**: 쓰고 있는 Wine, winecfg, Wine 터미널, C 드라이브
- **그래픽**: D3DMetal/DXMT, MetalFX, D3DMetal 가져오기, 레티나, Metal HUD, macOS 게임 모드
- **런처**: 언어, 게임이 끝난 뒤 동작, 메뉴 막대 아이콘과 단축키, 플레이 시간, 배경, 업데이트
- **고급**: 입력, 문제 해결, 안티치트, 데이터 폴더, 정리, 지우기

**고급 > 안티치트**의 **tpshell 호환 처리**는 새로 설치하면 꺼진 채로 시작해요 (0.3.27부터, 이미 쓰던 설정은 그대로). 텐센트 보호 셸이 찾는 ntdll 함수 두 개 대신 쓸 함수를 넘겨주는 기능이라, 안티치트가 이를 변조로 보면 계정이 정지될 수 있어요.

## 편의 기능

- **메뉴 막대 아이콘**: 상태와 오늘 플레이 시간, 게임시작, 스크린샷, 강제 종료, 문제 보고
- **단축키**: ⌘⇧9 게임 창 스크린샷(사진 > Silver Palace에 저장), ⌃⌥⌘G 게임·공식 실행기·Wine 강제 종료
- **게임하는 동안**: 런처 창은 Dock으로 내려가고, 게임이 끝나면 다시 나타나요(바꿀 수 있어요)
- **플레이 시간**: 오늘, 최근 7일, 모두. 이 맥에만 기록해요
- **멈춤 감지**: 게임 창이 30초 넘게 반응이 없으면 알려 주고, 원하면 1분 더 기다린 뒤 꺼요
- **메모리 지킴이**: 게임 창이 뜨기 전까지 런처가 켠 Wine 프로세스 전체(게임, 공식 실행기, Wine 서비스)의 메모리를 Activity Monitor와 같은 기준으로 더해요. 창이 없는 채로 맥 메모리의 70%(macOS 메모리 압박이 ‘위험’이면 40%)를 넘으면 게임을 멈추고, 문제 보고에 넣을 메모리 기록을 남긴 뒤, macOS가 앱을 멈추기 전에 게임을 꺼요. 창이 한 번 뜬 게임은 메모리 때문에 끄지 않아요
- **진단 기록과 그래픽 점검**: 게임 창이 끝내 뜨지 않으면 설정 > 고급에서 ‘진단 기록’을 켜고 게임시작을 한 번 눌러 보세요. Wine과 그래픽 엔진이 하던 일(오류, 빠진 기능, 올린 DLL, 예외)을 크기를 묶은 로그에 적어요. 문제 보고를 만들 때마다 게임 없이 짧은 그래픽 점검(GPU 시계가 답하는지, 그래픽 엔진이 알려 주는 값)도 돌리고, 보고서 맨 앞에 가장 중요한 줄만 모은 요약을 넣어서 GitHub 주소 길이 때문에 뒤가 잘려도 남게 해요. 게임 파일은 건드리지 않아요.
- **문제 보고**: 개인 정보를 가린 영어 보고서를 만들어 GitHub 이슈로 보낼 수 있어요. 설명은 한국어로 써도 돼요
- **글자 입력 보정**: 게임 안에서 한글·일본어·중국어가 자모로 풀리지 않게 해요
- **저장 공간**: 데이터 폴더(Wine, Windows 환경, 게임)를 외장 SSD로 옮기거나, 정리하거나, 지울 수 있어요

## 런처 업데이트

런처를 켤 때와 3시간마다 새 버전을 확인해요. **설정 > 런처 > 새 버전을 알아서 설치**가 켜져 있으면(기본) 런처 창을 열 때 바로 바꿔요. 게임 중이거나 게임시작, 받기 중이면 기다리고, 배너의 **업데이트** 단추로 직접 할 수도 있어요. 받은 파일의 체크섬과 서명을 확인하고, 바꾸기 전 버전은 남겨 둬서 **설정 > 런처**에서 되돌릴 수 있어요.

## 문제가 생기면

- 게임 화면이 검거나 멈춘 것처럼 보이면 게임 창을 클릭해 맨 앞으로 가져와 주세요. 다른 창에 가려지면 게임이 그리기를 멈춰요.
- 그래도 안 되면 **설정 > 고급 > 문제 보고…**로 보고서를 보내 주세요.
- 명령줄, 빌드, Wine 런타임 같은 기술 내용은 [영어 README](../README.md)에 있어요.
