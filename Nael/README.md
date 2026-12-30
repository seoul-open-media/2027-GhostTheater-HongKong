# Nael Performing Fan Dance — 펌웨어 (2027 Busan MOCA)

부채춤을 추는 **Nael** 로봇을 위한 **PlatformIO 펌웨어** 프로젝트입니다.
원래는 `Previous_code/Nael/Nael03` (+ `moveRobot`, `textParser`, `xbee` 탭)에 Arduino IDE
스케치로 존재하던 코드를 PlatformIO로 옮기고, `Dancing_ladders`와 같은 구조(`Nael.h` /
`Globals.h` / `main.cpp` / 기능별 `.cpp`)로 다시 정리했습니다. 로봇은 **microSD 카드에 저장된
모션 데이터**를 50ms 간격으로 한 줄씩 읽어 액추에이터·스테퍼·서보를 구동하며, Xbee 명령 또는
재생 버튼으로 시작/정지합니다.

## 목차
- [하드웨어 개요](#하드웨어-개요)
- [폴더 구조](#폴더-구조)
- [빌드 & 업로드 방법](#빌드--업로드-방법)
- [SD 카드 준비](#sd-카드-준비)
- [소스 코드 구조 (파일별 역할)](#소스-코드-구조-파일별-역할)
- [핵심 동작 원리](#핵심-동작-원리)
- [동작 모드 (behaviour)](#동작-모드-behaviour)
- [모션 데이터 패킷 형식](#모션-데이터-패킷-형식)
- [Xbee 무선 제어 프로토콜](#xbee-무선-제어-프로토콜)
- [재생 버튼](#재생-버튼)
- [핀맵](#핀맵)
- [구동부 상세](#구동부-상세)
- [안전장치](#안전장치)
- [Previous_code(Nael03)와 달라진 점](#previous_codenael03와-달라진-점)
- [라이브러리 (lib/)](#라이브러리-lib)
- [디버깅](#디버깅)
- [개발 시 주의사항](#개발-시-주의사항)

## 하드웨어 개요
- **보드**: Pololu A-Star 32U4 Prime LV microSD (ATmega32U4, 16MHz, RAM 2.5KB, Flash 28KB),
  PlatformIO `board = a-star32U4`
- **모션 데이터 저장**: 보드에 내장된 microSD 슬롯 (SD 칩 셀렉트 핀 `4`)
- **구동부**:
  - 선형 액추에이터 2개 (A1, A2) — 릴레이 4개(R1~R4)로 방향 제어
  - 스테퍼 모터 1개 — `BasicStepperDriver` (DIR/STEP 핀), 200스텝 × 32 마이크로스텝, 120 RPM
  - 서보 12개 + 조명(LED) 1채널 — PCA9685 PWM 드라이버(I2C, 60Hz)
- **입력 장치**: 재생 버튼 1개 (`INPUT_PULLUP`, 눌리면 LOW)
- **무선 통신**: Xbee 모듈 (`SoftwareSerial`, 9600bps) — 28바이트 원시 패킷으로 제어 신호 수신
- **USB 시리얼**: 115200bps, 하트비트/상태 로그 출력

## 폴더 구조
```
Nael_performingFanDance/
├── platformio.ini          # 공용 [env] + 로봇별 환경(nael6, NAEL_ROBOT_ID 빌드 플래그)
├── data/
│   ├── r6_start.txt        # 홈 포지션 시퀀스 (1200 패킷) — SD 카드 루트로 복사
│   └── r6_data.txt         # 춤 시퀀스 (5100 패킷)      — SD 카드 루트로 복사
├── include/
│   ├── Nael.h              # 공용 #define(핀맵/명령어/타이밍/패킷 상수)
│   └── Globals.h           # 여러 .cpp 파일이 공유하는 전역 변수/객체/함수 extern 선언
├── src/
│   ├── main.cpp            # 하드웨어 인스턴스 + 전역 상태 + setup() / loop()
│   ├── Behaviour.cpp       # 시퀀스 시작/정지 + 명령 처리 (startBehaviour/stopBehaviour/handleCommand)
│   ├── Xbee.cpp            # Xbee 명령 수신 (checkXbee)
│   ├── PlayButton.cpp      # 재생 버튼 디바운스 (checkPlayButton)
│   ├── TextParser.cpp      # SD 텍스트 한 줄 → 39바이트 패킷 (openSequence/closeSequence/textParser)
│   ├── MoveRobot.cpp       # 패킷 해석 + 구동부 호출 (moveRobot)
│   ├── Actuator.cpp        # 릴레이 액추에이터 제어 (moveActuators/stopActuators)
│   ├── Stepper.cpp         # 스테퍼 모터 이동 (moveStepper)
│   ├── Servo.cpp           # 서보 보간 이동 + 조명 채널 (updateServoIntervals/moveServos)
│   └── Debug.cpp           # 하트비트 + DEBUG용 시리얼 명령 (debug/checkSerialCommand)
└── lib/                    # 벤더 라이브러리 (아래 표 참고)
```

> 원본 Arduino IDE 스케치(`Nael03.ino`, `moveRobot.ino`, `textParser.ino`, `xbee.ino`)의
> 탭 구조를 `src/` 아래에 같은 이름의 `.cpp` 파일로 나눴습니다. PlatformIO에서는 각 `.cpp`가
> 독립적인 **번역 단위**이므로, 여러 파일이 공유하는 전역 변수·객체·함수는
> `include/Globals.h`에 `extern`으로 선언하고 실제 정의는 `main.cpp` 한 곳에만 둡니다.

## 빌드 & 업로드 방법
`platformio.ini`에는 공용 `[env]`(보드/프레임워크/시리얼 모니터 설정)와 로봇별 환경이
정의되어 있습니다. 현재는 `Previous_code/Nael/Nael03`의 로봇(ID 6)용 `nael6` 하나뿐이며,
`build_flags = -D NAEL_ROBOT_ID=6`이 Xbee 대상 ID와 SD 파일 이름(`r6_*.txt`)을 결정합니다.

```bash
# 빌드
pio run -e nael6

# 업로드 (실제 로봇이 USB로 연결된 상태에서)
pio run -e nael6 -t upload

# 시리얼 모니터 (115200bps)
pio device monitor
```

`NAEL_ROBOT_ID`가 정의되지 않은 채로 빌드하면 `Nael.h`의 `#error`에 걸려 컴파일이
실패합니다. 다른 번호의 로봇을 추가하려면 `platformio.ini`에 `[env:nael<N>]`을 추가하고
`build_flags = -D NAEL_ROBOT_ID=<N>`을 지정한 뒤, 해당 로봇의 `r<N>_start.txt` /
`r<N>_data.txt`를 SD 카드에 넣으면 됩니다. 소스 수정은 필요 없습니다.

## SD 카드 준비
1. SD 카드를 FAT16/FAT32로 포맷합니다.
2. `data/r6_start.txt`, `data/r6_data.txt`를 **카드 루트**에 복사합니다 (파일명은 8.3 형식 유지).
3. 카드를 보드의 microSD 슬롯에 넣고 전원을 켭니다.

부팅 시 `SD.begin(4)`가 실패하면 시리얼에 `initialization failed!`를 출력하고 **그 자리에서
멈춥니다**(카드 없이 동작할 수 없기 때문). 파일을 열지 못하면 `error opening <파일명>`을
출력하고 `BEHAVIOUR_IDLE` 상태로 남습니다.

## 소스 코드 구조 (파일별 역할)
| 파일 | 역할 |
|---|---|
| `src/main.cpp` | 하드웨어 객체(`xbeeSerial`, `pwm`, `stepper`), Metro/Bounce, 모든 전역 상태 정의, `setup()`(초기화 후 홈 포지션 시작), `loop()`(각 서브모듈 호출) |
| `src/Behaviour.cpp` | `startBehaviour()` / `stopBehaviour()` / `handleCommand()` — 시퀀스 시작·정지 및 `xbee_command` 디스패치 |
| `src/Xbee.cpp` | `checkXbee()` — 28바이트 패킷을 읽어 로봇 ID가 맞으면 명령 저장 |
| `src/PlayButton.cpp` | `checkPlayButton()` — 버튼이 눌리면(fell) 춤 시퀀스 시작 |
| `src/TextParser.cpp` | `openSequence()` / `closeSequence()` / `textParser()` — SD 파일에서 한 줄씩 읽어 `incomingPacket[]` 채움 |
| `src/MoveRobot.cpp` | `moveRobot()` — 패킷 해석(`decodePacket`) 후 액추에이터/스테퍼/서보 구동 |
| `src/Actuator.cpp` | `moveActuators()` / `stopActuators()` — 릴레이 2쌍으로 액추에이터 상승/정지/하강/브레이크 |
| `src/Stepper.cpp` | `moveStepper()` — 스텝 카운터를 목표 위치로 1ms마다 1스텝 이동 |
| `src/Servo.cpp` | `updateServoIntervals()` / `moveServos()` — 서보 12개 보간 이동 + 조명 채널 직접 출력 |
| `src/Debug.cpp` | `debug()`(1초 하트비트), `checkSerialCommand()`(`DEBUG 1`일 때만 시리얼 테스트 명령) |
| `include/Nael.h` | 공용 `#define`(핀맵, 명령 코드, 타이밍, 패킷 크기 등). `<Arduino.h>`만 의존 |
| `include/Globals.h` | 라이브러리 include, 전역 변수/하드웨어 객체 `extern` 선언, 각 모듈 함수 프로토타입 |

## 핵심 동작 원리
`setup()`은 릴레이를 모두 끄고(`stopActuators()`), 버튼/스테퍼/시리얼/SD/PCA9685를 초기화한 뒤
서보를 기본 펄스 위치로 세팅하고 **홈 포지션 시퀀스를 자동으로 시작**합니다.

`loop()`는 `Metro` 타이머로 각 기능을 원하는 주기로만 실행합니다.

1. `debug()` — 1초마다 `Heartbeat<N>` 출력
2. `checkSerialCommand()` — `DEBUG 1`일 때만 시리얼 테스트 명령 처리
3. `checkPlayButton()` — 버튼 디바운스(100ms) 후 눌림 감지 시 춤 시작
4. `xbeeMetro`(100ms) — `checkXbee()`로 Xbee 명령 수신
5. `gotXbeeCommand`가 켜져 있으면 `handleCommand()`로 명령 실행
6. `behaviour != BEHAVIOUR_IDLE`이면
   - `frameMetro`(50ms) — `textParser()`로 SD에서 다음 패킷 1개를 읽음
   - 매 루프 — `moveRobot()`으로 현재 패킷을 해석하고 구동부 갱신

즉 **SD 패킷은 50ms(20Hz)마다 갱신**되고, 구동부는 그 사이에 루프가 도는 속도로 계속
목표값을 향해 움직입니다.

## 동작 모드 (behaviour)
| 값 (`Nael.h`) | 의미 |
|---|---|
| `BEHAVIOUR_IDLE` | 재생 중이 아님. 릴레이는 정지 상태 |
| `BEHAVIOUR_HOME` | `r<ID>_start.txt`(홈 포지션, 1200 패킷) 재생 중 |
| `BEHAVIOUR_DANCE` | `r<ID>_data.txt`(춤, 5100 패킷) 재생 중 |

- `startBehaviour()`는 이전 파일을 닫고 새 시퀀스를 **처음부터** 다시 엽니다. 파일 열기에
  실패하면 `BEHAVIOUR_IDLE`로 돌아갑니다.
- 시퀀스가 **파일 끝(EOF)에 도달**하면 `--- Completed: <N> packets ---`를 한 번만 출력하고
  파일을 닫습니다. 마지막 패킷은 계속 유지되므로 서보는 최종 위치까지 끝까지 이동합니다.
  (`BEHAVIOUR_IDLE`로 자동 전환되지는 않으며, `STOP` 명령을 받아야 릴레이가 꺼집니다.)
- `stopBehaviour()`는 파일을 닫고 `BEHAVIOUR_IDLE`로 바꾸며 릴레이 4개를 모두 끕니다.

## 모션 데이터 패킷 형식
`data/r6_*.txt`의 각 줄은 **공백으로 구분된 39개의 숫자(0~255)** 입니다. 16비트 값은
`상위 * 255 + 하위`로 인코딩됩니다(256이 아니라 **255** 임에 주의).

| 인덱스 | 이름 | 설명 |
|---|---|---|
| 0 | 시작 마커 | 항상 `255` (아니면 해당 패킷은 해석하지 않고 이전 값 유지) |
| 1 | `mode` | `0`일 때만 구동부 갱신 (그 외에는 패킷만 해석) |
| 2 | 로봇 ID | 사용하지 않음 |
| 3~4 | `frame_time` | 패킷당 시간(ms). 서보 속도 계산에 사용 |
| 5 | `a1` | 액추에이터 1 명령 (0=상승, 1=정지, 2=하강, 그 외=브레이크) |
| 6 | `a2` | 액추에이터 2 명령 (동일) |
| 7~8 | `stepper_target` | 스테퍼 목표 스텝 위치 |
| 9~38 | `servo_destination[0..14]` | 채널 0~14 목표 펄스 (채널당 2바이트). 0~11 = 서보, 13 = 조명 |

`textParser()`는 한 줄을 128바이트 고정 버퍼로 읽어 `strtok`으로 분리합니다(데이터 파일의
가장 긴 줄은 109자). 숫자가 39개보다 적으면 나머지는 0으로 채웁니다.

## Xbee 무선 제어 프로토콜
API 프레임 오버헤드 없이 **28바이트 원시 패킷**으로 통신합니다(`SoftwareSerial`, 9600bps).
수신 버퍼에 28바이트 이상 쌓였을 때만 읽습니다.

| 바이트 | 의미 |
|---|---|
| 1 | 시작 바이트, 항상 `255` |
| 2 | 대상 로봇 ID — 빌드된 `NAEL_ROBOT_ID`(기본 6)와 다르면 명령 무시 |
| 3 | 명령 코드 (아래 표) |
| 4~28 | 사용하지 않음 (읽고 버림) |

| 명령 코드 (`Nael.h`) | 값 | 동작 |
|---|---|---|
| `COMMAND_HOMEPOSITION` | 0 | 홈 포지션 시퀀스를 처음부터 재생 (`BEHAVIOUR_HOME`) |
| `COMMAND_PLAY_SEQUENCE` | 1 | 춤 시퀀스를 처음부터 재생 (`BEHAVIOUR_DANCE`) |
| `COMMAND_STOP` | 2 | 정지 (`BEHAVIOUR_IDLE`, 릴레이 OFF) |

패킷을 읽은 뒤 남은 바이트는 모두 버려 다음 폴링이 항상 패킷 경계에서 시작하도록 합니다.

## 재생 버튼
- 핀 `12`, `INPUT_PULLUP` (눌리면 LOW), `Bounce2` 디바운스 100ms
- 눌리는 순간(`fell()`) `startBehaviour(BEHAVIOUR_DANCE)` 호출 — Xbee `COMMAND_PLAY_SEQUENCE`와
  동일하게 춤 시퀀스를 처음부터 재생

## 핀맵
| 기능 | 핀 (`Nael.h`) |
|---|---|
| 재생 버튼 | `12` (`PLAY_BUTTON`) |
| 릴레이 1 / 2 (액추에이터 A1) | `A0` / `A1` |
| 릴레이 3 / 4 (액추에이터 A2) | `8` / `9` |
| 스테퍼 DIR / STEP | `6` / `5` |
| Xbee RX / TX (`SoftwareSerial`) | `10` / `11` |
| SD 칩 셀렉트 | `4` |
| PCA9685 (서보/조명) | I2C (SDA/SCL), 기본 주소 |

## 구동부 상세

### 액추에이터 (`Actuator.cpp`)
| 명령 | 핀 A | 핀 B |
|---|---|---|
| `ACTUATOR_UP` (0) | LOW | HIGH |
| `ACTUATOR_STOP` (1) | LOW | LOW |
| `ACTUATOR_DOWN` (2) | HIGH | LOW |
| 그 외 | HIGH | HIGH (브레이크) |

A1은 R1/R2, A2는 R3/R4에 연결되어 있습니다.

### 스테퍼 (`Stepper.cpp`)
소프트웨어 스텝 카운터 `stepper_position`(부팅 시 `STEPPER_DEFAULT_POSITION` = 5000)이
패킷의 `stepper_target`보다 크면 -1, 작으면 +1 스텝씩 **1ms마다** 이동합니다.

### 서보 (`Servo.cpp`)
- 채널 0~11은 `pulselen[i]`를 목표 `servo_destination[i]`를 향해 **틱 단위(±1)** 로 이동합니다.
- 틱 사이 간격 `servo_interval[i] = frame_time / |현재 - 목표|` (ms) — 남은 거리가 짧아질수록
  간격이 길어져 목표 근처에서 부드럽게 감속합니다.
- 현재값과 목표의 차이가 `SERVO_MOVE_THRESHOLD`(300)를 넘으면 그 목표는 무시하고 서보는
  제자리에 머뭅니다(데이터 오류로 인한 급격한 움직임 방지).
- 채널 13(조명)은 보간 없이 `servo_destination[13]`을 그대로 출력합니다.
- 부팅 시 서보 기본 펄스: `311, 380, 345, 395, 410, 380, 375, 484, 354, 375, 375, 375` (채널 0~11).

## 안전장치
- **STOP 시 릴레이 OFF**: `stopBehaviour()`가 `stopActuators()`를 호출해 액추에이터가 마지막
  패킷 값으로 계속 구동되는 것을 막습니다. (서보/스테퍼는 갱신이 멈추며 현재 위치 유지)
- **부팅 시 릴레이 OFF**: `setup()` 첫 단계에서 릴레이 4개를 모두 정지 상태로 만듭니다.
- **서보 점프 제한**: `SERVO_MOVE_THRESHOLD`(300) 이상의 목표 변화는 무시합니다.
- **로봇 ID 확인**: Xbee 패킷의 ID가 `NAEL_ROBOT_ID`와 다르면 무시합니다.
- **파일 핸들 관리**: 시퀀스를 다시 열 때 항상 이전 파일을 먼저 닫아 SD 파일 핸들이
  누적되지 않도록 합니다.
- **주의**: 시퀀스가 끝난 뒤에도 마지막 패킷의 액추에이터 명령은 `STOP` 명령을 받을 때까지
  유지됩니다(Nael03과 동일한 동작).

## Previous_code(Nael03)와 달라진 점
| 항목 | Nael03 | 이 프로젝트 |
|---|---|---|
| 구조 | `.ino` 탭 여러 개, 전역 변수 공유 | `Nael.h`/`Globals.h` + 기능별 `.cpp`, `extern` 공유 |
| 재생 상태 | `play_flag` + `xbee_command`를 시퀀스 선택에도 재사용 | `behaviour`(IDLE/HOME/DANCE) 하나로 통합 |
| STOP | 릴레이가 마지막 상태 그대로 유지 | 릴레이 4개 OFF |
| 시퀀스 종료 | 패킷 수(1200/5100) 상수 + 종료 메시지 반복 출력 | EOF 기준, 메시지 한 번만 출력 |
| SD 파일 | 재시작 시 이전 핸들을 닫지 않음 | 항상 닫고 다시 열기, 열기 실패 시 IDLE |
| 줄 읽기 | `String` + 가변 길이 배열 (힙 사용) | 고정 128바이트 버퍼 |
| 타이밍 | `millis()` 직접 비교 | `Metro` |
| 버튼 | 직접 구현한 디바운스 | `Bounce2` |
| 시리얼 명령 `1/2/3` | `serialEvent()` (32U4에서는 자동 호출되지 않음) | `DEBUG 1`일 때만 `checkSerialCommand()` |
| 로봇 ID | 코드에 `6` 하드코딩 | `NAEL_ROBOT_ID` 빌드 플래그 |
| 미사용 코드 | `AStar32U4Buzzer`, `servonum`, `e1/e2` 등 | 제거 (Flash 86% → 83%) |

## 라이브러리 (`lib/`)
PlatformIO 레지스트리 대신 **직접 소스를 복사(vendoring)** 해서 포함하고 있습니다.

| 라이브러리 | 용도 |
|---|---|
| `Adafruit_PWM_Servo_Driver_Library` | PCA9685 PWM 드라이버 (서보 12개 + 조명) |
| `StepperDriver` | `BasicStepperDriver` — 스테퍼 모터 제어 |
| `SD` | microSD 파일 읽기 (`arduino-libraries/SD` 1.3.0) |
| `Bounce2` | 재생 버튼 디바운스 (`Dancing_ladders`에서 복사) |
| `Metro` | 초경량 주기 타이머 (`check()`/`reset()`/`interval()`) (`Dancing_ladders`에서 복사) |

`SoftwareSerial`, `SPI`, `Wire`는 Arduino 프레임워크에 포함된 것을 사용합니다.

## 디버깅
`include/Nael.h`에서 `#define DEBUG 1`로 바꾸면 시리얼 모니터(115200bps)에서 Xbee 없이
테스트할 수 있습니다.

| 입력 | 동작 |
|---|---|
| `1` | 홈 포지션 시퀀스 재생 |
| `2` | 춤 시퀀스 재생 |
| `3` | 정지 |

평상시에도 다음 로그가 시리얼로 출력됩니다.
- 부팅: `Initializing SD card...` → `initialization done.` → `success opening r6_start.txt` → `end setup` → `COMMAND_HOMEPOSITION`
- Xbee 수신: `xbee_command= <값>`
- 재생 시작/정지: `COMMAND_HOMEPOSITION` / `COMMAND_PLAY_SEQUENCE` / `STOP`
- 시퀀스 종료: `--- Completed: <N> packets ---`
- 1초마다: `Heartbeat<N>`

## 개발 시 주의사항
- **Flash 여유가 적음**: 현재 약 83%(23.7KB / 28KB)입니다. 무거운 라이브러리(예: `String`을
  많이 쓰는 코드, 디스플레이 스택)를 추가할 때는 빌드 후 용량을 꼭 확인하세요.
- **RAM 여유가 적음**: 약 69%(1.77KB / 2.5KB)입니다. 큰 지역 배열이나 `String` 사용은
  피하고, 스택에 큰 버퍼를 잡을 때는 `PACKET_LINE_MAX`처럼 상한을 정해 두세요.
- **`Globals.h`를 거치지 않은 전역 공유 금지**: 새 전역 변수를 여러 `.cpp`에서 써야 한다면
  `include/Globals.h`에 `extern` 선언을 추가하고, 정의는 `main.cpp`에만 두세요.
- **`Nael.h`는 `<Arduino.h>`만 의존**: 순수 상수 전용 헤더로 유지하고, 라이브러리 include는
  `Globals.h`에서 담당합니다.
- **데이터 파일을 바꿀 때**: 줄마다 정확히 39개의 숫자, 16비트 값은 `상위 * 255 + 하위`
  인코딩을 지켜야 합니다. 패킷 수는 코드에 상수로 없으므로 줄 수는 자유롭게 바꿀 수 있습니다.
- **코드 수정 후 빌드 확인**:
  ```bash
  pio run -e nael6
  ```
