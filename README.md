# 2027 Ghost Theater Hong Kong

2027 홍콩 공연의 로봇 코드를 모으는 저장소입니다. 아래 폴더는 2026-12-30에 이전 작업의 저장소에서 복사했습니다. 펌웨어 소스는 원본 그대로이고, 아직 홍콩용으로 고치지 않았습니다. 아해의 PD 파일만 더 새것으로 바꿨습니다(아래).

| 폴더 | 로봇 | 원본 | 원본의 마지막 수정 |
|---|---|---|---|
| `Ahae/` | 아해 | `2026_SeMA_North_Ahae` (북서울시립미술관 전시), 커밋 89a2e15 | 2026-07-15 |
| `Nael/` | 나엘 | `2027_BusanMOCA/Nael_performingFanDance` | 2026-09-30 |
| `Dancing_ladders/` | 춤추는 사다리 (코드는 5대용, 홍콩에서는 3대 사용) | `2027_BusanMOCA/Dancing_ladders` | 2026-09-29 |
| `GF3/` | GF3 | 희범이 최종본을 올릴 자리. 아직 코드 없음 | |
| `Ochetuji/` | 오체투지 사다리봇 | `2026_NJP/Robot/OcheTuji_ladderbot/OcheTuji_ladderbot10_NJP01` | 2026-08-10 |

## 여는 방법
- `Ahae`, `Nael`, `Dancing_ladders`: 폴더를 VS Code의 PlatformIO로 엽니다.
- `Ochetuji`: Arduino IDE로 `OcheTuji_ladderbot10_NJP01.ino`를 엽니다. 스케치북 위치를 `Ochetuji` 폴더로 정하면 `libraries`를 함께 읽습니다. `Metro`, `SD` 등은 Teensyduino에 들어 있는 것을 씁니다.

## SD 카드
- 나엘: `Nael/data/`의 두 파일을 카드 맨 위에 넣습니다.
- 오체투지: `Ochetuji/sd-data/`의 네 파일을 카드 맨 위에 넣습니다. 2024-04-01에 올린 데이터이며 최신입니다.

## 지금 코드의 무선 설정
| 로봇 | 속도 | 로봇 번호 | 받는 형식 |
|---|---|---|---|
| 아해 | 115200 | 1~13 (`Ahae/src/config.h`) | `255 255` + 26바이트 |
| 나엘 | 9600 | 6 (`Nael/platformio.ini`) | `255 번호 명령` + 25바이트 |
| 춤추는 사다리 | 9600 | 1~5 (`Dancing_ladders/platformio.ini`) | `255 번호 명령` |
| 오체투지 | 9600 | 8 (`Xbee.ino`) | `255 번호 명령` + 25바이트 |

홍콩 무선 초안의 번호와 속도는 이와 다릅니다. 홍콩용으로 맞추는 일은 남아 있습니다.

- [무선통신 가이드라인](docs/wireless/README.md): 무선망, XBee 설정, 로봇 번호, 패킷, 안전 규칙
- [로봇별 코드 수정 목록](docs/wireless/robot-code-changes.md): 각 로봇의 코드에서 고칠 파일과 줄

## 알아 둘 것
- `Ahae/README.md`에는 부산 워크숍 때 설명이 남아 있습니다. "XBee 비활성화"라고 적혀 있지만 실제 코드는 XBee(Serial4)로 받습니다. 거기 적힌 다운로드 주소도 옛 저장소입니다.
- 아해 PD 시퀀서 `Ahae/Host/Sequencer/SemaNorth.pd`와 `SemaNorth01.pd`는 `2026_NJP/PD/SemaNorth`의 2026-08-03 판입니다. 함께 쓰는 `PresetManager.pd`와 아해 프리셋 1, 2, 3, 11, 12번도 같은 곳의 것으로 바꿨습니다. 프리셋은 `NJP05-0121.pd` 같은 다른 패치도 함께 씁니다. 바꾸기 전 파일은 커밋 30f7581에 있습니다.
- 아해 PD 패치가 부르는 `Sound` 폴더는 용량(약 675MB) 때문에 넣지 않았습니다. 비공개 저장소 `2026_NJP`의 `PD/SemaNorth/Sound`에 있습니다.
- 이 저장소는 공개입니다. 비밀번호나 키가 든 파일은 올리지 마세요.
