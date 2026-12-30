# 로봇별 코드 수정 목록

2026-12-30에 이 저장소의 코드를 읽고 적었습니다. **아직 고친 코드는 없습니다.** 줄 번호는 이날의 파일 기준입니다. 패킷 형식은 [가이드라인](README.md)에 있습니다.

## 한눈에 보기

| 로봇 | 꼭 고칠 것 | 지금 그대로 쓰면 |
|---|---|---|
| GF3 | 공연용 빌드, HOME 버튼, 비상정지 뒤 다시 켜는 방법 | PD의 HOME 버튼이 듣지 않음 |
| 아해 | 번호 1~12, 속도 9600, 무선 STOP, 움직이는 동안의 수신 | 무선으로 멈출 수 없고 명령을 놓칠 수 있음 |
| 나엘 | 새 수신 코드, 명령 번호 바꿔 읽기, 번호 18 | PD의 새 버튼에 반응하지 않음 |
| 오체투지 | 새 수신 코드, 명령 번호 바꿔 읽기, 번호 17, 송신 코드 빼기 | PD의 새 버튼에 반응하지 않음 |
| 춤추는 사다리 (3대) | 새 수신 코드, 명령 번호 바꿔 읽기, 번호 23~25 | 번호가 GF3, 아해와 겹치고 PD의 새 명령에 반응하지 않음 |
| 크리처 | 펌웨어를 새로 만듦 | 코드가 없음 |

## ⚠️ 명령 번호의 뜻이 로봇마다 다릅니다

| 번호 | 새 CMD | 나엘, 사다리 코드 | 오체투지 코드 |
|---|---|---|---|
| 0 | **STOP** | 홈으로 이동 | **출발** |
| 1 | PLAY | 재생 | **멈춤** |
| 2 | HOME | **멈춤** | 바위섬 노래 |

받은 번호를 그대로 넣으면 STOP을 눌렀을 때 오체투지가 출발합니다. 반드시 아래의 대응표대로 바꿔서 넣어야 합니다.

## 공통: 새 명령을 받는 코드

나엘, 오체투지, 사다리, 아해가 함께 쓸 수 있는 예시입니다. PC에서 바이트 순서만 시험했고 로봇에서는 시험하지 않았습니다.

```cpp
// CMD: 129 129 SEQ TARGET CMD PRESET CHK
struct HkCmd { uint8_t seq, target, cmd, preset; };

// 받은 바이트를 하나씩 넣는다. 명령 하나가 온전히 들어오면 true.
bool hkFeed(uint8_t b, HkCmd& out) {
  static uint8_t buf[7];
  static uint8_t n = 0;
  if (b >= 128) {                       // 시작 바이트 또는 다른 로봇의 데이터
    if (b == 129) n = (n == 1 || n == 2) ? 2 : 1;
    else n = 0;
    return false;
  }
  if (n < 2) { n = 0; return false; }
  buf[n++] = b;
  if (n < 7) return false;
  n = 0;
  if ((129 + buf[2] + buf[3] + buf[4] + buf[5]) % 128 != buf[6]) return false;
  out.seq = buf[2]; out.target = buf[3]; out.cmd = buf[4]; out.preset = buf[5];
  return true;
}

// 나에게 온 것인지, 3번 보낸 것 중 처음인지 확인한다.
bool hkAccept(const HkCmd& c, uint8_t myId, uint8_t myGroup, uint32_t now) {
  static bool have = false;
  static uint8_t lastSeq = 0;
  static uint32_t lastMs = 0;
  if (c.target != 0 && c.target != myId && c.target != myGroup) return false;
  if (have && c.seq == lastSeq && now - lastMs < 1000) return false;
  have = true; lastSeq = c.seq; lastMs = now;
  return true;
}
```

쓰는 법: `while (포트.available()) { if (hkFeed(포트.read(), c) && hkAccept(c, 번호, 그룹, millis())) { … } }`

**옛 방식을 남겨 두면 안 되는 까닭:** 나엘과 오체투지는 28바이트가 모이면 통째로 읽고 나머지를 버립니다. 공연용 망에는 5, 7, 11바이트 신호도 함께 다니므로, 옛 코드는 자기 명령의 시작 위치를 놓칩니다.

---

## GF3

최종 코드는 희범이 `GF3/`에 올립니다. 아래는 작업 브랜치 [`261210_shb`](https://github.com/shb9869-a11y/GF3/tree/261210_shb)의 커밋 235ca01을 읽은 것입니다. LIVE, CMD, POLL, STATUS, SD 재생은 이미 들어 있습니다. 작업 기록에는 PC 시험을 통과했고 로봇 시험은 남았다고 적혀 있습니다.

1. **공연용 빌드.** 공연 때는 `-DGF3_SHOW_NETWORK`로 올립니다. 기본 빌드는 연습용 망으로 들어가므로 PD의 명령을 받지 못합니다.
2. **HOME 버튼.** PD는 HOME을 프리셋 0으로 보냅니다(`hk_control.pd` 38, 60, 82행 등). 펌웨어는 프리셋 0을 "파일 없음"으로 처리하고 움직이지 않습니다(`src/live_xbee.cpp` 229행). PD가 프리셋 번호를 함께 보내거나, 펌웨어가 0일 때 갈 자세를 정해야 합니다.
3. **비상정지 뒤 다시 켜기.** NeoKey로 멈추면 연습용 LIVE의 HOLD나 RELEASE를 받아야 풀립니다(`src/live_frame.h` 53, 393행). PD에는 이 신호가 없습니다. 공연 중에는 전원을 껐다 켤지, 다른 방법을 둘지 정합니다.
4. **SD 파일 이름.** 펌웨어는 `P001.GF3`~`P127.GF3`를 읽습니다. 처음 바이트 표에 적힌 `P001.TXT`는 쓰지 않습니다.
5. **저전압 기준.** `STATUS_LOW_VOLT`가 0이라 저전압 경고가 꺼져 있습니다(`src/config.h`). 배터리에 맞는 값을 넣습니다.
6. **모터 드라이버의 시간 제한.** 보드가 멈췄을 때 모터도 멈추는지 moteus의 `servo.default_timeout_s`를 확인합니다.
7. `TARGET`은 초안과 같습니다. 0은 모든 로봇, 1~4는 한 대, 101은 GF3 전체입니다.

## 아해 (`Ahae/`)

동작 패킷의 형식은 그대로 쓰고, STOP만 새로 받습니다.

1. **번호.** `src/config.h` 24행의 `ROBOT_ID`를 로봇마다 **1~12**로 바꿔 올립니다. 지금은 6입니다. 5~16으로 바꾸지 않습니다. 코드는 1~13만 받으므로 14~16은 움직이지 않고, 5~13도 다른 아해의 자리를 읽습니다. 5~16은 XBee의 `MY`에만 씁니다.
2. **속도.** `src/xbee.h` 7행의 `XBEE_BAUD`를 115200에서 9600으로 바꾸고, 모듈도 BD 3으로 맞춥니다. `src/xbee.cpp` 38행의 "115200" 출력 문구도 고칩니다.
3. **움직이는 동안의 수신.** `src/motor_control.cpp` 388행의 반복문은 동작이 끝날 때까지(최대 15초) 무선을 읽지 않습니다. 그동안 GF3 상태 질문이 1초에 약 60바이트씩 쌓여 수신 버퍼가 차고, 아해 명령이 버려질 수 있습니다.
   - `initXBee()`에서 `Serial4.addMemoryForRead()`로 버퍼를 늘립니다. 예를 들어 2048바이트입니다.
   - `src/xbee.cpp` 53행은 다른 신호를 한 번에 1바이트씩만 버려서 느립니다. 4번의 `readRadio()`로 바꾸면 해결됩니다.
   - 4번처럼 반복문 안에서도 무선을 읽으면 이 문제가 함께 풀립니다.
4. **무선 STOP (2026-12-30 결정, 꼭 넣을 것).** PD의 STOP(`129 129 SEQ TARGET 0 0 CHK`)을 받아 움직이는 도중에도 멈추게 합니다. TARGET은 0(모든 로봇), 102(아해 전체), 무선 번호(`ROBOT_ID + 4`)를 받습니다.
   - 위의 공통 코드(`hkFeed`, `hkAccept`)를 넣고, 무선은 아래 `readRadio()` 한곳에서만 읽습니다. PC에서 바이트 순서만 시험한 예시입니다.

   ```cpp
   // 아해 패킷: 255 255 + 26바이트. 온전히 들어오면 true.
   bool ahaeFeed(uint8_t b, uint8_t (&data)[26]) {
     static uint8_t n = 0, prev = 0;
     bool header = (b == 255 && prev == 255);
     prev = b;
     if (header) { n = 1; return false; }   // 255 255는 시작에만 나온다
     if (n == 0) return false;
     data[n - 1] = b;
     if (++n <= 26) return false;
     n = 0;
     return true;
   }

   uint16_t pendingValue = 0;               // 아직 실행하지 않은 아해 값

   // loop()와 388행의 반복문에서 모두 부른다.
   void readRadio() {
     static uint8_t data[26];
     HkCmd c;
     while (Serial4.available()) {
       uint8_t b = Serial4.read();
       if (hkFeed(b, c) && hkAccept(c, ROBOT_ID + 4, 102, millis()) && c.cmd == 0) {
         pendingValue = 0;                  // 쌓인 동작도 지운다
         interruptCommand = true;           // 움직이는 중이면 멈춘다
       }
       if (ahaeFeed(b, data)) {
         int i = (ROBOT_ID - 1) * 2;
         uint16_t v = ((uint16_t)data[i] << 8) | data[i + 1];
         if (v) pendingValue = v;           // 가장 최근 값만 남긴다
       }
     }
   }
   ```

   - `src/motor_control.cpp` 405행의 `if (interruptCommand)` 바로 앞에서 `readRadio()`를 부릅니다. 그러면 이미 있는 정지 코드(405~414행)가 두 모터를 멈춥니다.
   - `updateXBee()`는 먼저 `readRadio()`를 부르고, `pendingValue`가 0이 아니면 그 값을 꺼내 0으로 지운 뒤 85행(`digit1` 계산)부터 실행하게 바꿉니다. 지금 52~82행에 있는 읽기 코드는 뺍니다.
   - 이 예시는 움직이는 동안 온 값 중 마지막 것만 실행합니다. 그 사이의 작동기 신호는 건너뜁니다.
   - 정지는 모터의 힘을 빼는 `SetStop()`입니다. 멈출 때 팔이 처지는지 로봇에서 확인합니다.
   - **PD도 함께 고칩니다.** STOP 뒤에도 시퀀서가 다음 값을 보내면 아해가 다시 움직입니다. STOP을 누르면 시퀀서도 멈추게 합니다. 아해 전체 STOP(`129 102 0 0`) 버튼을 더하고, `hk_control.pd` 845행의 "ALL STOP은 아해에게 적용되지 않음" 문구는 시험이 끝난 뒤 고칩니다.
   - 이것이 있어도 전원 비상정지는 그대로 둡니다.
5. **작동기 3번.** `src/config.h`의 설명에는 3이 "모두 작동"이지만 `src/xbee.cpp` 107~108행은 1과 2만 처리합니다. 3을 쓸 계획이면 추가합니다.
6. **PD.** `Host/Sequencer/SemaNorth.pd`(743행)와 `SemaNorth01.pd`(744행)의 `comport 32 115200`을 9600으로 바꿉니다. 다른 로봇도 같은 XBee로 보내야 하므로, 두 패치를 따로 열지 말고 `hk_send` 등을 시퀀서 안에 넣습니다. 슬랙의 `NJP05-HK.pd`가 그렇게 만든 예입니다.

## 나엘 (`Nael/`)

1. **무선 번호를 파일 이름과 나눕니다.** `platformio.ini` 31행의 `NAEL_ROBOT_ID=6`은 **그대로 둡니다.** 이 값으로 SD 파일 이름(`r6_start.txt`)도 만들기 때문입니다. 18로 바꾸면 `r18_start.txt`를 찾는데, 카드에 없고 8글자 이름 제한도 넘습니다. `include/Nael.h`에 `#define HK_ID 18`과 `#define HK_GROUP 104`를 따로 둡니다.
2. **수신 코드.** `src/Xbee.cpp`의 `checkXbee()`를 위의 공통 코드로 바꿉니다.
3. **명령 바꿔 읽기.**

   | 받은 CMD | 넣을 값 |
   |---|---|
   | 0 STOP | `COMMAND_STOP` (2) |
   | 1 PLAY | `COMMAND_PLAY_SEQUENCE` (1) |
   | 2 HOME | `COMMAND_HOMEPOSITION` (0) |
   | 3, 4, 5 | 해당 동작이 없으므로 무시 |

4. **읽는 간격.** `src/main.cpp` 114~116행은 100ms마다 읽습니다. 수신 버퍼는 64바이트이고 9600에서는 약 67ms면 찹니다. `loop()`마다 읽게 바꿉니다.
5. 속도 9600은 이미 맞습니다. 모듈만 BD 3으로 맞춥니다.
6. STOP은 액추에이터를 끄고 서보는 그 자리에 둡니다. 원하는 정지인지 로봇에서 확인합니다.

## 오체투지 (`Ochetuji/OcheTuji_ladderbot10_NJP01/`)

1. **수신 코드.** `Xbee.ino` 1~21행의 `checkXbee()`를 공통 코드로 바꿉니다. 번호는 12행의 8 대신 **17**, 그룹은 103입니다.
2. **명령 바꿔 읽기 (제안).**

   | 받은 CMD | 넣을 값 |
   |---|---|
   | 0 STOP | `COMMAND_STOP` (1) |
   | 1 PLAY, 프리셋 1 | `COMMAND_START_JOURNEY` (0) |
   | 1 PLAY, 프리셋 2 | `COMMAND_SING_BAWISEOM` (2) |
   | 1 PLAY, 프리셋 3 | `COMMAND_START_JOURNEY_BACKWARDS` (4) |
   | 그 밖 | 무시 |

3. **STOP이 1초 늦습니다.** 본체 `.ino` 602~612행은 `delay(1000)` 뒤에야 실제로 멈춥니다. STOP에서는 이 `delay`를 빼거나, 그 앞에서 브레이크와 액추에이터를 처리합니다. STOP은 사다리를 세우는 쪽으로 액추에이터를 당기는 동작입니다.
4. **로봇이 스스로 보내는 신호를 뺍니다.** 738~755행은 위치 스위치가 눌리면 노래를 시작하고 `sendCommand()`로 옛 형식의 신호를 무선으로 내보냅니다. 새 망에서는 쓰지 않는 신호이므로 749~754행을 지웁니다. 스스로 노래를 시작하는 동작도 홍콩에서 쓸지 정합니다.
5. 3행의 설명은 57600이지만 실제 코드는 329행의 **9600**입니다. 설명을 고치고 모듈은 BD 3으로 맞춥니다.

## 춤추는 사다리 (`Dancing_ladders/`)

홍콩에서는 5대 중 3대만 씁니다. (2026-12-30 결정)

1. **번호.** 지금의 1~5는 GF3, 아해와 겹칩니다. 무선 번호 **23~25**와 그룹 106을 제안합니다. `LADDER_ID`는 로봇별 보정값을 고르는 번호이므로 가져가는 로봇의 원래 번호를 그대로 둡니다. 무선 번호는 `platformio.ini`에 따로 적습니다. 예를 들어 2번 사다리를 23번으로 쓰면 `-D LADDER_ID=2 -D HK_ID=23`입니다.
2. **수신 코드.** `src/Xbee.cpp`의 `checkXbee()`를 공통 코드로 바꿉니다. 지금은 `255` 뒤의 두 바이트를 바로 명령으로 읽고 검사값이 없습니다. 다른 신호를 만나면 받은 것을 모두 버리고 0.1초 멈춥니다.
3. **명령 바꿔 읽기.** STOP은 2, HOME은 0입니다. PLAY의 프리셋은 1 보통 속도(1), 2 느린 속도(3), 3 접기(8), 4 세우기(9)를 제안합니다.
4. **5분 자동 정지.** `src/main.cpp` 237~245행은 5분 뒤 `while(1)`로 멈춰 전원을 다시 켜야 합니다. 공연 길이에 맞는지 확인합니다.
5. PD에 사다리 3대의 버튼을 더합니다. PD 화면의 "사다리봇"은 오체투지(17번)입니다.

## 언노운 크리처

코드가 아직 없습니다. 새 펌웨어에 필요한 것은 다음과 같습니다.

1. 9600으로 `131 131 SEQ TARGET R G B FADE AUDIO VOLUME CHK`(11바이트)를 받습니다.
2. TARGET 19~22(한 대), 105(크리처 전체), 0(모든 로봇)을 받습니다.
3. CMD(129)의 STOP도 받아 소리를 멈춥니다. 이때 빛을 끌지 켜 둘지 정합니다.
4. 같은 SEQ가 1초 안에 다시 오면 무시합니다.
5. R, G, B와 VOLUME은 0~127이므로 LED와 소리 장치의 범위에 맞게 바꿉니다.
