# EMaxx3 3DOF Motion Simulator

레이싱·비행 게임용 **3자유도(3DOF) 모션 시뮬레이터**의 모든 자료입니다.
기구 도면, 전장 회로도, 모션 컨트롤러 펌웨어(Arduino), PC 제어 프로그램, SteamVR용 HMD 드라이버까지
직접 만들고 고쳐 쓸 수 있도록 공개합니다.

- 개발: MAEUL SOFT Inc. / 개발자 김창현 (ChangHyun Kim)
- 라이선스: 소스코드 [MIT](LICENSE), 도면·회로도 [CC BY 4.0](LICENSE-DRAWINGS.md) (외부 부품 모델 등 예외는 아래 [라이선스](#라이선스) 참고)

> English summary is at the [bottom of this page](#english-summary).

## 시연 영상

<p align="center">
  <a href="https://youtu.be/QZehUE5e8bk"><img src="https://img.youtube.com/vi/QZehUE5e8bk/maxresdefault.jpg" width="720" alt="E-Maxx3 (New version) Motion Simulator Test (Assetto Corsa)"></a><br>
  <b>E-Maxx3 신형 — Assetto Corsa 주행 테스트</b><br>
  E-Maxx3 신형 모션 시뮬레이터로 Assetto Corsa를 주행한 테스트 영상입니다.
</p>

<table>
  <tr>
    <td width="50%" valign="top">
      <a href="https://youtu.be/Nx8G6FtmOe4"><img src="https://img.youtube.com/vi/Nx8G6FtmOe4/maxresdefault.jpg" width="100%" alt="'V-Maxx3' Motion simulator Dirt Rally Jamsa Finland, Iso Oksjarvi, VR Test"></a><br>
      <b>V-Maxx3 — DiRT Rally VR 테스트</b><br>
      V-Maxx3 모델로 DiRT Rally의 핀란드 Jämsä, Iso Oksjärvi 스테이지를 VR로 주행했습니다.
    </td>
    <td width="50%" valign="top">
      <a href="https://youtu.be/lniGXDUUSXg"><img src="https://img.youtube.com/vi/lniGXDUUSXg/maxresdefault.jpg" width="100%" alt="KartKraft Motion Simulator Test (no Simtools)"></a><br>
      <b>KartKraft — SimTools 없이 구동</b><br>
      SimTools를 거치지 않고 PC 프로그램에 내장된 KartKraft 플러그인으로 구동한 테스트입니다.
    </td>
  </tr>
  <tr>
    <td width="50%" valign="top">
      <a href="https://youtu.be/KHGemo7aKJI"><img src="https://img.youtube.com/vi/KHGemo7aKJI/maxresdefault.jpg" width="100%" alt="Forza Horizon 4 Motion Simulator"></a><br>
      <b>Forza Horizon 4</b><br>
      Forza Horizon 4 주행을 모션 시뮬레이터로 재현한 영상입니다.
    </td>
    <td width="50%" valign="top">
      <a href="https://youtu.be/HMM1Cl3TWjY"><img src="https://img.youtube.com/vi/HMM1Cl3TWjY/maxresdefault.jpg" width="100%" alt="NoLimits2 Roller Coaster 3DOF Motion Simulator"></a><br>
      <b>NoLimits 2 롤러코스터</b><br>
      NoLimits 2의 롤러코스터 탑승을 3DOF 모션 시뮬레이터로 체험하는 영상입니다.
    </td>
  </tr>
</table>

영상을 누르면 YouTube(MAEUL SOFT Inc. 채널)에서 재생됩니다.

---

## 폴더 구성

```
MotionSimulator_3DOF/
├─ MotionSimulator/
│  ├─ Arduino/Control/   모션 컨트롤러 펌웨어 (Arduino 스케치)
│  ├─ PC/
│  │  ├─ SourceCode/     PC 제어 프로그램 TwoWiggle (Visual C++ / MFC)
│  │  ├─ Bin/            빌드된 실행파일, 펌웨어(.hex), 게임별 모션 프로파일(.mot)
│  │  └─ Install/        설치 프로그램 프로젝트 (Visual Studio Installer, .vdproj)
│  ├─ Drawing/EMaxx3/    기구 도면 (Autodesk Inventor, AutoCAD, STEP)
│  └─ Schematic/         전장 회로도 (KiCad, PDF)
└─ HMD/
   ├─ SourceCode/        SteamVR용 HMD 드라이버(Zamna)·대시보드·테스트 프로그램 소스
   └─ Drivers/           SteamVR 드라이버 폴더 구성 (리소스, 32비트 DLL)
```

## 시스템 구성

```
게임 ──(UDP / 공유메모리 / SDK 텔레메트리)──▶ PC 프로그램 TwoWiggle ──(USB 시리얼)──▶ Arduino 컨트롤러 ──▶ Sabertooth 모터드라이버 ──▶ 모터 3축(+팬)
```

- **PC 프로그램 (TwoWiggle)**: 게임에서 차량·기체의 자세와 가속도 데이터를 받아 필터링하고, 각 축의 목표 위치로 바꿔 컨트롤러에 보냅니다. 게임별 튜닝값은 모션 프로파일(`.mot`)로 저장합니다. Lua 스크립트, SimTools 연동, 모션 로그 기록·재생(`.mld`), 펌웨어 업데이트 기능이 있습니다.
- **Arduino 펌웨어**: PC의 목표 위치를 받아 각 축을 위치 제어합니다. 기종·CPU·모터드라이버는 `global.h`에서 고릅니다.
  - 기종: `_EMAXX3`(기본, 팬 포함 4축) / `_VMAXX3`(3축)
  - CPU: `_CPU_SAMD`(기본) / `_CPU_SAM`
  - 모터드라이버: 기본 Sabertooth 2x25 패킷 시리얼, `_SABERTOOTH_2_32` 정의 시 Sabertooth 2x32
- **HMD 드라이버 (Zamna)**: 시리얼로 연결한 IMU 기반 HMD를 SteamVR에서 쓰기 위한 OpenVR 드라이버입니다. 오래전에 만든 것이라 구현 참고용입니다([HMD 드라이버](#hmd-드라이버-참고용) 참고).

### 지원 게임

PC 프로그램에 다음 게임용 플러그인이 들어 있습니다 (`MotionSimulator/PC/SourceCode/Plugin*.cpp`).

Assetto Corsa, DiRT 2, DiRT Rally, DiRT Rally 2.0, F1 2015, Microsoft Flight Simulator X (SimConnect),
Forza Horizon 4, GTA V, GRID Autosport, iRacing, KartKraft, NoLimits 2, Project CARS, Project CARS 2, rFactor 2, SimTools 연동

게임별 텔레메트리 설정 방법은 각 플러그인 헤더 파일(예: `PluginDirtRally.h`) 주석에 적혀 있습니다.

## 저장소 받기

```powershell
git clone https://github.com/ChangHyunKim73/EMaxx3-3DOF-Motion-Simulator.git
```

도면 폴더에 경로가 긴 파일(최대 183자)이 있습니다. Windows에서 경로가 긴 폴더에 받으면 일부 파일이 `Filename too long` 오류로 받아지지 않을 수 있으니,
`C:\src`처럼 짧은 경로에 받거나 받기 전에 아래 설정을 켜 주세요. GitHub의 Download ZIP으로 받을 때도 짧은 경로에 압축을 푸세요.

```powershell
git config --global core.longpaths true
```

## 바로 실행하기

1. `MotionSimulator/PC/Bin/` 폴더를 통째로 복사합니다.
2. 컨트롤러(Arduino M0 계열, SAMD21)에 펌웨어를 올립니다. 빌드된 펌웨어는 `PC/Bin/Firmware/*.hex`에 있습니다.
   PC 프로그램 설정 화면의 펌웨어 업데이트 버튼을 누르면 함께 들어 있는 avrdude로 업로드합니다(Arduino M0 부트로더의 STK500v2 방식).
3. `TwoWiggle.exe`를 실행하고 시리얼 포트와 게임을 고릅니다. 기본 설정은 `default.ini`에 있습니다.

> 실행에는 Visual C++ 2015 MFC 런타임이 필요합니다.

## 빌드하기

공통 환경: Visual Studio 2015 (플랫폼 도구 집합 v140), MFC(공유 DLL), 유니코드, Windows SDK 8.1

저장소를 받은 그대로 솔루션을 열어 빌드하면 됩니다. 별도의 경로 설정은 필요 없습니다.
ADO 형식 라이브러리(`msado15.dll`)는 Windows 기본 위치(`Common Files\System\ado`)에서 찾도록 프로젝트에 설정되어 있습니다.
아래 구성은 VS2015 MSBuild로 빌드되는 것을 확인했습니다.

| 대상 | 솔루션 | 빌드 확인한 구성 |
|---|---|---|
| PC 프로그램 | `MotionSimulator/PC/SourceCode/TwoWiggle.sln` | Release·Debug / x86 |
| HMD 드라이버·대시보드 | `HMD/SourceCode/Driver_Zamna/Driver_Zamna.sln` | Release·Debug / x86·x64 |
| HMD 테스트 프로그램 | `HMD/SourceCode/ZamnaTest/ZamnaTest.sln` | Release / x86 |

새 버전의 Visual Studio에서는 솔루션을 열 때 플랫폼 도구 집합을 다시 지정하면 됩니다.

### PC 프로그램

- x86(32비트) 전용입니다. 함께 들어 있는 MSControl, SimConnect, Lua 라이브러리가 32비트이기 때문입니다.
- UI는 `MSControl` 라이브러리(`MSControl/MSControls.lib`, `MSControls.dll`)를 씁니다. 이 라이브러리는 헤더와 빌드된 lib·DLL만 들어 있습니다.
- Debug 빌드는 실행파일을 바로 `PC/Bin/`에 만듭니다. Release 빌드 결과(`SourceCode/Release/TwoWiggle.exe`)는 `PC/Bin/`에 복사해서 실행합니다.

### Arduino 펌웨어

- 대상 보드는 Arduino M0 (SAMD21)입니다. Arduino IDE에서 Arduino SAMD Boards 코어를 설치하고 Arduino M0를 고릅니다.
- `MotionSimulator/Arduino/Control/Control.ino`를 Arduino IDE로 엽니다.
- Dimension Engineering의 Sabertooth Arduino 라이브러리(`Sabertooth.h`, 2x32 사용 시 `USBSabertooth.h`)를 설치해야 합니다.
- `global.h`에서 기종·CPU·모터드라이버를 고른 뒤 업로드합니다.
- `Arduino/Control/Library/`에는 Arduino SAMD 코어의 `Uart`, `wiring_analog`를 고친 파일이 있습니다.
- `Arduino/Control/Test/Test.ino`는 모터드라이버 단독 시험용 스케치입니다.

### HMD 드라이버 (참고용)

> 오래전에 만든 드라이버라 최신 SteamVR에서는 동작하지 않을 수 있습니다.
> 시리얼 IMU 기반 HMD를 OpenVR 드라이버로 붙이는 내부 구현을 참고하는 용도로 보시고, 실제 사용은 각자 판단해 주세요.
> 소스가 VS2015로 빌드되는 것은 확인했지만, 현재 SteamVR과의 연동은 확인하지 않았습니다.

- `HMD/SourceCode/Driver_Zamna/Driver_Zamna.sln`을 빌드하면 드라이버(`Driver_Zamna.dll`)와 대시보드(`ZamnaDashBoard.exe`)가 함께 만들어집니다. x86은 `Release/`, x64는 `x64/Release/`에 생깁니다.
- 빌드한 DLL을 `driver_zamna.dll`이라는 이름으로 `HMD/Drivers/bin/win32` 또는 `win64`에 넣고, `HMD/Drivers` 폴더를 SteamVR의 `drivers/zamna`로 복사합니다.
- 저장소에는 미리 빌드한 32비트 DLL만 들어 있습니다. 64비트 SteamVR에서는 x64로 빌드해서 쓰세요.

## 도면과 회로도

- **기구 도면** `MotionSimulator/Drawing/EMaxx3/`
  - Autodesk Inventor(`.ipt` 부품, `.iam` 조립품, `.idw` 도면), AutoCAD(`.dwg`), STEP(`.stp`/`.step`) 파일입니다.
  - 전체 조립품은 `Rev6/WA*.iam`, 프로젝트 파일은 `Rev6/20WA.ipj`, 제품 카탈로그는 `Rev6/Catalog_VMaxx3.pdf`입니다.
  - `Controller/`는 제어함 도면입니다.
- **전장 회로도** `MotionSimulator/Schematic/`
  - KiCad(구버전 `.sch` 형식) 프로젝트: MCU 제어보드, 모터드라이버, 확장보드(Rev2.0), 키패드
  - PDF: 전장 회로도, 확장보드 회로도와 거버 미리보기

## 기본 비밀번호

PC 프로그램과 HMD 대시보드에는 사용자 등급별 기본 비밀번호가 있습니다.

| 등급 | 기본값 | 바꾸는 방법 |
|---|---|---|
| Hardware Manager | `SUPER1234` | 소스에 고정 (`INI.cpp`의 `m_strHardwareManagerPassword`) |
| Master | `MASTER` | ini 파일 `PASSWORD:` 항목 |
| Engineer | `ENG` | ini 파일 `PASSWORD:` 항목 |

실제 장비에 쓸 때는 비밀번호를 바꾸세요.

## 안전 주의

이 장치는 사람이 타는 구동 장치입니다. 모터 출력, 비상 정지, 끼임·전도 방지를 직접 확인하고 쓰세요.
이 자료는 "있는 그대로" 제공되며, 사용 중 생긴 사고나 손해에 대해 개발자는 책임지지 않습니다.

## 참고: 파일 인코딩

C++ 소스의 한글 주석은 대부분 CP949(EUC-KR)로 저장되어 있습니다. Visual Studio에서는 정상으로 보이지만,
GitHub 웹 화면에서는 한글이 깨져 보일 수 있습니다.

## 라이선스

| 대상 | 라이선스 |
|---|---|
| 소스코드, 펌웨어, `MSControl` 라이브러리 | [MIT](LICENSE) |
| 직접 그린 기구 도면, 전장 회로도 | [CC BY 4.0](LICENSE-DRAWINGS.md) |
| 외부 라이브러리·SDK·플러그인 | 각 원 라이선스 ([THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)) |
| 구매 부품의 3D 모델 (도면 폴더의 `가져온 구성요소`, `ITEM`, `구매품` 등) | 각 제조사·원작자 소유, CC BY 4.0 대상 아님 |

**rFactor 2 지원 관련**: PC 프로그램은 rFactor 2 공유메모리 구조체 정의 `Plugin/rfactor2/rF2State.h`(GPL-3.0)를 include합니다.
rFactor 2 지원을 포함해 빌드한 실행파일을 배포할 때는 GPL-3.0 조건을 따라야 합니다.

---

## English summary

All materials for a **3-DOF motion simulator** for racing and flight games, released so anyone can build and modify it:
mechanical drawings (Autodesk Inventor / AutoCAD / STEP), electrical schematics (KiCad / PDF), Arduino motion-controller firmware,
the Windows control software **TwoWiggle** (Visual C++ 2015 / MFC) with telemetry plugins for 15 games plus SimTools, and an OpenVR (SteamVR) driver for an IMU-based HMD.

- Developed by MAEUL SOFT Inc. — developer ChangHyun Kim
- Demo videos (Assetto Corsa, DiRT Rally VR, KartKraft, Forza Horizon 4, NoLimits 2) are linked at the top of this page.
- Source code: MIT. Original drawings and schematics: CC BY 4.0. Third-party components keep their own licenses (see `THIRD_PARTY_NOTICES.md`).
- The PC software includes `rF2State.h` (GPL-3.0); binaries built with rFactor 2 support must be distributed under GPL-3.0 terms.
- Default UI passwords: Hardware Manager `SUPER1234`, Master `MASTER`, Engineer `ENG`. Change them for real deployments.
- Most C++ comments are Korean in CP949 encoding and may look garbled on the GitHub web view.
- The PC software builds out of the box with Visual Studio 2015 (x86); the HMD solution builds for x86 and x64.
- The SteamVR HMD driver is old and may not work with current SteamVR. Treat it as a reference implementation.
- This is a ride-on motion platform. Use it at your own risk.
