# Dancing Ladders — 통합 펌웨어 (2027 Busan MOCA)

춤추는 사다리(Dancing Ladders) 로봇 5대를 위한 **PlatformIO 통합 펌웨어** 프로젝트입니다.
원래는 `Previous_code/DancingLadders/Dancing_Ladders_linear_actuator_Fin_*` 아래에 로봇별로
따로 존재하던 5개의 Arduino 스케치를 하나의 소스로 통합했습니다. 제어 로직은 5대 모두
동일하며, 로봇마다 다른 것은 브레이크 서보 펄스 값 / IMU 기립·수축 임계값 / 액추에이터
속도 같은 **캘리브레이션 수치**뿐입니다.

## 목차
- [하드웨어 개요](#하드웨어-개요)
- [폴더 구조](#폴더-구조)
- [빌드 & 업로드 방법](#빌드--업로드-방법)
- [소스 코드 구조 (파일별 역할)](#소스-코드-구조-파일별-역할)
- [핵심 동작 원리](#핵심-동작-원리)
- [Xbee 무선 제어 프로토콜](#xbee-무선-제어-프로토콜)
- [NeoKey 버튼 (수동 조작)](#neokey-버튼-수동-조작)
- [OLED 디스플레이](#oled-디스플레이)
- [안전장치](#안전장치)
- [로봇별 캘리브레이션 값](#로봇별-캘리브레이션-값)
- [라이브러리 (lib/)](#라이브러리-lib)
- [개발 시 주의사항](#개발-시-주의사항)

## 하드웨어 개요
- **보드**: Teensy MicroMod (Teensy 4.0 기반), PlatformIO `board = teensymm`
- **구동부**: 선형 액추에이터(Linear Actuator) 1개 + 좌/우 브레이크 서보 2개
  (PCA9685 PWM 드라이버, I2C 주소 `0x7E`)
- **센서**:
  - BMI270 IMU (가속도계) — 사다리가 "기립/수축/중간" 중 어느 상태인지 판단
  - 리밋 스위치 2개(좌/우 끝단 감지) + 포지션 센스 스위치 1개
- **입력 장치**: Adafruit NeoKey 1x4 (4버튼 키패드, I2C 주소 `0x30`) — Left / Right / Stop / Home
- **디스플레이**: SSD1306 OLED (128x64, I2C, `Wire1`), 커스텀 `RCB_Display` 라이브러리 사용
- **무선 통신**: Xbee 모듈 (Serial2, 9600bps) — 3바이트 원시 프로토콜로 중앙 제어 신호 수신

## 폴더 구조
```
Dancing_ladders/
├── platformio.ini          # 로봇 5대 공용 설정 + LADDER_ID 빌드 환경 5개
├── include/
│   ├── Ladder.h             # 공용 #define(핀맵/상태/명령어) + LadderCalibration 구조체
│   └── Globals.h            # 여러 .cpp 파일이 공유하는 전역 변수/객체/함수 extern 선언
├── src/
│   ├── main.cpp             # 하드웨어 인스턴스 + setup() / loop()
│   ├── Ladder.cpp           # ladderCalibration(): 로봇 5대의 보정값 테이블
│   ├── IMU.cpp              # setIMU(): BMI270 가속도/자이로 설정
│   ├── Actuator.cpp         # 액추에이터 push/pull/stop, 브레이크 해제
│   ├── GoLeft.cpp           # "왼쪽으로 서기/눕기" 상태 머신 (goLeft)
│   ├── GoRight.cpp          # "오른쪽으로 서기/눕기" 상태 머신 (goRight)
│   ├── NeoKey.cpp           # 4버튼 키패드 디바운스 + 처리 (neoKey)
│   ├── Xbee.cpp             # Xbee 시리얼 명령 수신 (checkXbee)
│   ├── Debug.cpp            # DEBUG=1일 때 시리얼 디버그 출력
│   └── Display.cpp          # OLED 화면 (상태/에러 화면 4종)
└── lib/                     # 로봇 제어에 필요한 벤더 라이브러리 (아래 표 참고)
```

> 원본 Arduino IDE 스케치는 `.ino` 탭 여러 개(`debug.ino`, `display.ino`, `goLeft.ino`,
> `goRight.ino`, `IMU.ino`, `neoKey.ino`, `xbee.ino`)로 나뉘어 있었는데(`Previous_code/`
> 참고), 이번에 `src/` 아래를 같은 구조로 다시 여러 파일로 분리했습니다. 다만 IDE가 자동으로
> 탭을 하나로 합쳐주던 Arduino 방식과 달리, PlatformIO에서는 각 `.cpp` 파일이 독립적인
> **번역 단위(translation unit)** 이기 때문에, 여러 파일이 공유하는 전역 변수·객체·함수는
> `include/Globals.h`에 `extern`으로 선언하고 실제 정의는 한 곳(주로 `main.cpp`)에만
> 두는 방식으로 구현했습니다.

## 빌드 & 업로드 방법
`platformio.ini`에 로봇별 환경이 `ladder1` ~ `ladder5`로 정의되어 있습니다. 각 환경은
`build_flags = -D LADDER_ID=<n>` 하나만 다르고 나머지 설정(보드/프레임워크/업로드 방식)은
모두 공용입니다.

```bash
# 특정 로봇용으로만 빌드 (예: 3번 로봇)
pio run -e ladder3

# 5대 전부 빌드 검증
pio run -e ladder1 -e ladder2 -e ladder3 -e ladder4 -e ladder5

# 업로드 (실제 로봇에 연결된 상태에서)
pio run -e ladder3 -t upload
```

VS Code에서는 하단 상태 바 또는 PlatformIO 사이드바에서 업로드할 로봇의 환경
(`ladder1`~`ladder5`)을 선택한 뒤 빌드/업로드하면 됩니다. **소스 코드를 직접 수정할
필요는 없습니다.** `LADDER_ID`가 정의되지 않은 채로 빌드하면 `Ladder.h`의
`#error`에 걸려 컴파일이 실패하도록 만들어 두었습니다(잘못된 기본 환경으로 빌드하는
실수를 방지).

## 소스 코드 구조 (파일별 역할)
| 파일 | 역할 |
|---|---|
| `src/main.cpp` | 하드웨어 객체(`pwm`, `neokey`, `imu`) 및 모든 전역 상태 변수 정의, `setup()`(초기화), `loop()`(메인 루프 — 각 서브모듈 호출 + 상태 머신 디스패치) |
| `src/Ladder.cpp` | `ladderCalibration()` — `LADDER_ID`에 따라 로봇별 보정값 반환 |
| `src/IMU.cpp` | `setIMU()` — BMI270 가속도계/자이로스코프 ODR·필터·레인지 설정 |
| `src/Actuator.cpp` | `pushActuator()` / `pullActuator()` / `stopActuator()` / `releaseBrakes()` — 액추에이터 방향 제어 및 브레이크 서보 해제 |
| `src/GoLeft.cpp` | `goLeft()` — 왼쪽 기준 기립→수축 상태 머신 |
| `src/GoRight.cpp` | `goRight()` — 오른쪽 기준 기립→수축 상태 머신 |
| `src/NeoKey.cpp` | 4개 버튼 예측 함수(`key_A~D_predicate`) + `debouncers[4]` + `neoKey()`(디바운스 후 Left/Right/Stop/Home 처리) |
| `src/Xbee.cpp` | `checkXbee()` — Serial2로 들어오는 3바이트 명령 패킷 파싱 |
| `src/Debug.cpp` | `debug()` — `Ladder.h`의 `DEBUG` 매크로가 1일 때만 0.5초 간격으로 시리얼 출력 |
| `src/Display.cpp` | `displayInit()` / `displaySensorData()` / `displayError01~03()` — OLED 화면 4종 |
| `include/Ladder.h` | 로봇 공용 `#define`(핀맵, Xbee 명령 코드, 상태 머신 상수, `RUN_DURATION` 등), `LadderCalibration` 구조체 |
| `include/Globals.h` | 여러 `.cpp` 파일이 공유하는 전역 변수/하드웨어 객체의 `extern` 선언 + 각 모듈 함수 프로토타입 |

### `Globals.h`가 필요한 이유
`lib/RCB_Display`(OLED 라이브러리)는 원래 `display` 객체를 헤더 파일 안에서 직접 정의하고
있었는데, 이 헤더가 두 개 이상의 `.cpp`에서 include되면 "multiple definition" 링커 에러가
발생합니다. 그래서 원래는 `main.cpp` 하나에만 전체 로직을 몰아넣어 이 문제를 피했습니다.
이번 리팩터링에서 `lib/RCB_Display/config.h`는 `extern Adafruit_SSD1306 display;`로,
실제 정의는 새로 만든 `lib/RCB_Display/config.cpp` 한 곳에만 두도록 고쳐서, 이제는 여러
파일로 안전하게 나눌 수 있게 되었습니다. 같은 원리로 다른 모든 공유 전역 상태도
`Globals.h`에서 `extern` 선언 후 `main.cpp`(또는 `NeoKey.cpp`의 `debouncers[4]`처럼
소유권이 명확한 파일)에서 딱 한 번만 정의합니다.

## 핵심 동작 원리
`loop()`는 여러 `Metro`(주기적 타이머) 객체를 이용해 각 서브 기능을 원하는 주기로만
실행합니다.

1. `neoKeyMetro`(100ms) — `neoKey()` 호출, 버튼 입력 처리
2. `xbeeMetro`(100ms) — `checkXbee()` 호출, 무선 명령 수신 및 처리
3. 안전 타이머 검사 — `robotRunning`이 켜진 채로 `RUN_DURATION`(5분) 이상 지나면 자동 정지
4. `imuMetro`(100ms) — IMU 각도(`angle`)를 읽어 `ladder_state`(ERRECTED/INBETWEEN/COLLAPSED) 갱신
5. `switchMetro`(로봇별 보정값, 보통 10ms) — 리밋 스위치 2개 + 포지션 센스 스위치 디바운스 갱신
6. `behaviour == MOVE`일 때만 리밋 스위치를 보고 좌우 반전(`direction`) 처리
7. `switch (behaviour)` — 현재 동작 모드에 따라 `goLeft()`/`goRight()`/정지/홈 복귀 실행
8. `displayMetro`(500ms) — OLED에 현재 상태 표시
9. `debug()` — `DEBUG=1`일 때만 시리얼 디버그 출력

### 동작 모드 (`behaviour`)
- `MOVE` — Left/Right 버튼 또는 Xbee "재생" 명령으로 진입, 좌우 리밋 스위치에 닿을 때마다
  반대 방향으로 계속 왕복하며 춤추는 기본 동작
- `MOVE_STOP` — 정지 상태, 브레이크 해제 + 액추에이터 정지 유지
- `MOVE_HOME` — 왼쪽으로 기립시킨 뒤 왼쪽 리밋 스위치에 닿으면 `homeHoldMetro`(10초)
  타이머 동안 그 자리를 유지하다가 자동으로 `MOVE_STOP`으로 전환 (예전엔 `delay(10000)`으로
  전체 루프를 멈추는 방식이었으나, Stop 입력이 무시되는 문제가 있어 논블로킹 방식으로 수정함)
- `STOP_AT_SENSOR_POSITION` — (정의만 되어 있고 현재 `switch`에서 별도 분기는 없음.
  `postion_sense_check_flag`를 통해 `MOVE`/`MOVE_HOME` 도중 포지션 센서가 닿으면 자동으로
  `MOVE_STOP`으로 전환되는 형태로 구현되어 있습니다.)
- `MOVE_COLLAPSE` — Xbee `COMMAND_COLLAPSE`로 진입, 양쪽 브레이크를 해제한 채 액추에이터를
  계속 눕는 방향(`pushActuator()`)으로 구동하다가 IMU가 계산한 `ladder_state`가
  `COLLAPSED`가 되는 순간 액추에이터를 멈추고 `robotRunning = false` 후 `MOVE_STOP`으로
  자동 전환
- `MOVE_STAND_UP` — Xbee `COMMAND_STAND_UP`으로 진입, 양쪽 브레이크를 해제한 채 액추에이터를
  계속 서는 방향(`pullActuator()`)으로 구동하다가 `ladder_state`가 `ERRECTED`가 되는 순간
  멈추고 `MOVE_STOP`으로 자동 전환
  (두 상태 모두 진입 시 `robotRunning = true` + `startTime = millis()`로 설정되므로, IMU
  이상 등으로 목표 상태를 영원히 감지하지 못해도 5분 `RUN_DURATION` 안전 타이머가 그대로
  보호막 역할을 합니다.)

## Xbee 무선 제어 프로토콜
API 프레임 오버헤드 없이, 3바이트 원시 시리얼 패킷으로 통신합니다(Serial2, 9600bps).

| 바이트 | 의미 |
|---|---|
| 1 | 시작 바이트, 항상 `255` |
| 2 | 대상 로봇 ID (1~5) — 이 값이 빌드된 `LADDER_ID`와 다르면 명령 무시 |
| 3 | 명령 코드 (0~9, 아래 표) |

| 명령 코드 (`Ladder.h`) | 값 | 동작 |
|---|---|---|
| `COMMAND_HOMEPOSITION` | 0 | 홈 포지션으로 복귀 (`MOVE_HOME`) |
| `COMMAND_PLAY_NORMAL_SPEED` | 1 | 기본 속도로 왕복 시작 |
| `COMMAND_STOP` | 2 | 정지 |
| `COMMAND_PLAY_SLOW_SPEED` | 3 | 저속으로 왕복 시작 |
| `COMMAND_NORMAL_PROFILE` | 4 | IMU 임계값을 로봇 기본값으로 설정 |
| `COMMAND_LOW_PROFILE` | 5 | IMU 임계값을 더 낮게(민감하게) 설정 |
| `COMMAND_HIGH_PROFILE` | 6 | IMU 임계값을 더 높게 설정 |
| `COMMAND_STOP_AT_SENSOR_POSITION` | 7 | 포지션 센서에 닿으면 자동 정지하도록 플래그 설정 |
| `COMMAND_COLLAPSE` | 8 | 양쪽 브레이크 해제 + 액추에이터를 눕는 방향으로 구동, IMU가 `COLLAPSED` 상태를 감지할 때까지 계속 유지(`MOVE_COLLAPSE`) 후 자동 정지 |
| `COMMAND_STAND_UP` | 9 | 양쪽 브레이크 해제 + 액추에이터를 서는 방향으로 구동, IMU가 `ERRECTED` 상태를 감지할 때까지 계속 유지(`MOVE_STAND_UP`) 후 자동 정지 |

시작 바이트가 255가 아닌 잘못된 패킷이 들어오면 남은 버퍼를 비우고 `xbee_error`
카운터를 증가시킵니다(디스플레이 상단에 `Xbee Command(e<N>)` 형태로 표시됨).

## NeoKey 버튼 (수동 조작)
4버튼 키패드는 각각 다음과 같이 동작합니다(`src/NeoKey.cpp`).

| 버튼 | 기능 |
|---|---|
| A (버튼 1) | Left — 왼쪽 기준으로 `MOVE` 시작 |
| B (버튼 2) | Right — 오른쪽 기준으로 `MOVE` 시작 |
| C (버튼 3) | Stop — `MOVE_STOP`으로 전환, 안전 타이머 비활성화 |
| D (버튼 4) | Home — `MOVE_HOME`으로 전환 (왼쪽으로 기립 후 왼쪽 리밋 스위치까지 이동, 10초 대기 후 정지) |

## OLED 디스플레이
`Display.cpp`에서 4가지 화면을 제공합니다.
- `displayInit()` — 부팅 시 1회, 펌웨어/소프트웨어 버전과 `LADDER_ID` 표시
- `displaySensorData()` — 평상시 0.5초 간격으로 갱신되는 메인 화면: 마지막 Xbee 명령,
  Xbee 에러 카운트, 사다리 상태(ERRECTED/COLLAPSED/INBETWEEN), IMU 각도, 리밋 스위치 2개
  및 포지션 센서 상태
- `displayError01()` — BMI270(IMU) 미검출 시
- `displayError02()` — NeoKey 미검출 시
- `displayError03()` — 5분 안전 타이머로 자동 정지된 경우("Restart Me Please!")

## 안전장치
- **RUN_DURATION 자동 정지**: `robotRunning`이 켜진 상태로 5분(`RUN_DURATION`, `Ladder.h`)이
  지나면 브레이크 해제 + 액추에이터 정지 후 `displayError03()`을 띄우고 `while(1);`로
  멈춥니다. Xbee Stop 명령이 유실되는 등의 상황에서도 로봇이 계속 움직이는 것을 막기 위한
  최후의 방어선이며, 의도적으로 **전원을 껐다 켜야만(수동 재시작)** 다시 동작하도록
  설계되어 있습니다.
- **논블로킹 MOVE_HOME 대기**: 예전엔 홈 포지션에서 `delay(10000)`으로 10초간 루프 전체를
  멈췄으나, 그동안 Stop 버튼/Xbee Stop 명령이 응답하지 않는 문제가 있어 `homeHoldMetro` +
  `homeHoldActive` 플래그를 이용한 논블로킹 방식으로 교체했습니다.
- **리밋 스위치 처리 범위 제한**: 좌우 리밋 스위치에 의한 자동 반전 로직은
  `behaviour == MOVE`일 때만 적용되도록 가드를 추가했습니다(`MOVE_HOME`/`MOVE_STOP`이
  자체 상태 머신과 충돌하지 않도록).

## 로봇별 캘리브레이션 값 (`src/Ladder.cpp`)
| LADDER_ID | 출처 (Previous_code) | 왼쪽 브레이크 펄스 | 오른쪽 브레이크 펄스 | IMU 기립 임계값 | IMU 수축 임계값 | 기본 속도 PWM | 저속 PWM | 스위치 디바운스(ms) |
|---|---|---|---|---|---|---|---|---|
| 1 | Fin_1_2 (최신 개정판) | 250 | 430 | 0.135 | 0.51 | 200 | 120 | 10 |
| 2 | Fin_2_1 | 320 | 420 | 0.21 | 0.56 | 150 | 120 | 10 |
| 3 | Fin_3_1 | 550 | 480 | 0.10 | 0.58 | 170 | 120 | 1 |
| 4 | Fin_4_1 | 450 | 400 | 0.10 | 0.53 | 150 | 150 | 10 |
| 5 | Fin_5_1 | 480 | 320 | 0.20 | 0.47 | 150 | 120 | 10 |

값을 바꾸고 싶다면 `src/Ladder.cpp`의 해당 로봇 줄만 수정하면 됩니다(로직 코드는
공통이므로 건드릴 필요 없음).

## 라이브러리 (`lib/`)
PlatformIO 레지스트리 대신 **직접 소스를 복사(vendoring)**해서 포함하고 있습니다.

| 라이브러리 | 용도 |
|---|---|
| `RCB_Display` | 자체 제작 OLED 헬퍼 (`config.h`/`config.cpp`/`functions.h`) — SSD1306 `display` 전역 객체 관리 |
| `Adafruit_SSD1306`, `Adafruit_GFX_Library`, `Adafruit_BusIO`, `Adafruit_Unified_Sensor` | OLED 디스플레이 드라이버 스택 |
| `Adafruit_PWM_Servo_Driver_Library` | PCA9685 PWM 드라이버 (브레이크 서보 제어) |
| `Adafruit_seesaw_Library`, `Adafruit_NeoKey_1x4`(하드웨어 지원) | NeoKey 1x4 키패드 |
| `SparkFun_BMI270_Arduino_Library` | BMI270 IMU 드라이버 |
| `Bounce2` | 버튼/스위치 디바운스 (`PredicateDebouncer` 포함) |
| `Metro` | 자체 제작 초경량 주기 타이머 (`check()`/`reset()`/`interval()`), Previous_code에는 없던 클래스라 새로 작성 |

## 개발 시 주의사항
- **`Globals.h`를 거치지 않은 전역 공유 금지**: 새 전역 변수를 여러 `.cpp`에서 써야 한다면
  반드시 `include/Globals.h`에 `extern` 선언을 추가하고, 정의는 한 파일(보통 `main.cpp`)에만
  둘 것. 두 파일에서 동시에 정의하면 링커 에러(`multiple definition`)가 발생합니다.
- **`Ladder.h`는 `<Arduino.h>`만 의존**: 순수 상수/구조체 전용 헤더로 유지하고, 센서·디스플레이
  등 하드웨어 라이브러리 include는 `Globals.h` 쪽에서 담당하도록 역할을 분리했습니다.
- **업로드 전 5개 환경 전체 빌드 권장**:
  ```bash
  pio run -e ladder1 -e ladder2 -e ladder3 -e ladder4 -e ladder5
  ```
  코드 수정 후에는 실제 로봇에 업로드하기 전에 5개 환경이 모두 문제없이 컴파일/링크되는지
  확인하는 것이 좋습니다.
