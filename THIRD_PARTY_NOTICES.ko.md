[English](THIRD_PARTY_NOTICES.md) | **한국어**

# 외부 구성요소 고지 (Third-Party Notices)

이 저장소에는 다음 외부 코드·바이너리가 함께 들어 있습니다. 각 항목은 원 저작자의 라이선스를 따르며,
저장소의 MIT / CC BY 4.0 라이선스가 적용되지 않습니다.

## 소스코드·헤더

| 구성요소 | 위치 | 저작권자 | 라이선스 |
|---|---|---|---|
| rF2State.h (rFactor 2 공유메모리 구조체) | `MotionSimulator/PC/SourceCode/Plugin/rfactor2/rf2state.h` | The Iron Wolf | GPL-3.0 |
| rF2SharedMemoryMapPlugin | `MotionSimulator/PC/SourceCode/Plugin/rfactor2/rF2SharedMemoryMapPlugin-master/` | The Iron Wolf | GPL-3.0 (폴더 안 `LICENSE`) |
| rFactorSharedMemoryMap | `MotionSimulator/PC/SourceCode/Plugin/rfactor2/rFactorSharedMemoryMap-master/` | Dan Allongo | GPL-2.0 (폴더 안 `LICENSE.txt`) |
| Project CARS / Project CARS 2 공유메모리 헤더 | `MotionSimulator/PC/SourceCode/pCARS_SharedMemory*.h`, `pCARS2_SharedMemory.h` | MWL (Slightly Mad Studios) | 게임 개발사가 텔레메트리 연동용으로 공개한 헤더 |
| NoLimits 2 Telemetry (C#) | `MotionSimulator/PC/SourceCode/Plugin/Nolimits/` | Rausch IT | MIT (파일 머리말) |
| FlatBuffers | `MotionSimulator/PC/SourceCode/Plugin/KartKraft/Flatbuffers/` | Google Inc. | Apache-2.0 |
| KartKraft 텔레메트리 스키마 (생성 코드) | `MotionSimulator/PC/SourceCode/Plugin/KartKraft/KartKraft/Frame_generated.h` | KartKraft (Black Delta) | KartKraft 텔레메트리 배포 조건 |
| Microsoft SimConnect SDK (FSX) | `MotionSimulator/PC/SourceCode/FSX/`, `MotionSimulator/PC/Bin/SimConnect.dll` | Microsoft Corporation | Microsoft Flight Simulator X SDK 사용 조건 |
| Lua 5.1 | `MotionSimulator/PC/SourceCode/Script/Lua/`, `MotionSimulator/PC/Bin/lua5.1.dll` | Lua.org, PUC-Rio | MIT |
| OpenVR SDK | `HMD/SourceCode/Driver_Zamna/Driver_Zamna/openvr/` | Valve Corporation | BSD-3-Clause |
| driverlog.cpp / driverlog.h (OpenVR 예제 드라이버) | `HMD/SourceCode/Driver_Zamna/Driver_Zamna/` | Valve Corporation | BSD-3-Clause (OpenVR SDK) |
| Arduino SAMD core (수정본 `Uart`, `wiring_analog`) | `MotionSimulator/Arduino/Control/Library/` | Arduino LLC | LGPL-2.1 이상 |

## 다른 저작자의 코드 (허락을 받아 공개)

| 구성요소 | 위치 | 저작자 | 라이선스 |
|---|---|---|---|
| AHRS (IMU 자세 추정) | `HMD/SourceCode/Driver_Zamna/Driver_Zamna/IMU.h`, `IMU.cpp`, 그리고 `HMD/SourceCode/ZamnaTest/ZamnaTest/`의 사본 | 원저자: 김대현 (2013, PIC18F25K80용). 김창현이 C++ 클래스로 포팅 (2019) | MIT, 원저자의 허락을 받아 공개 |

`IMU.cpp`에는 x-io Technologies가 공개한 오픈소스 IMU·AHRS 알고리즘(http://x-io.co.uk/open-source-imu-and-ahrs-algorithms/)을
바탕으로 한 Sebastian Madgwick 자세 필터 구현도 들어 있습니다. 그 부분을 가져다 쓸 때는 x-io 원본 소스의 조건을 확인하세요.

## 바이너리

| 구성요소 | 위치 | 저작권자 | 라이선스 |
|---|---|---|---|
| rF2SMMonitor.exe, rFactor2SharedMemoryMapPlugin64.dll | `MotionSimulator/PC/SourceCode/Plugin/rfactor2/` | The Iron Wolf | GPL-3.0 (소스는 같은 폴더의 `rF2SharedMemoryMapPlugin-master/`) |
| SimTools Plugin API | `MotionSimulator/PC/SourceCode/SimTools/` | SimTools | SimTools 플러그인 개발 조건 |
| avrdude, avrdude.conf | `MotionSimulator/PC/Bin/Firmware/` | AVRDUDE 개발자들 | GPL-2.0 (소스: https://github.com/avrdudes/avrdude) |
| libusb0.dll (libusb-win32) | `MotionSimulator/PC/Bin/Firmware/` | libusb-win32 개발자들 | LGPL |
| wxLua (wx.dll), luars232.dll | `MotionSimulator/PC/Bin/Script/` | 각 원작자 | 각 원 라이선스 |

## 포함하지 않은 외부 라이브러리

- **Sabertooth Arduino Library** (Dimension Engineering): 펌웨어 빌드에 필요합니다. Dimension Engineering 홈페이지에서 받아 Arduino IDE에 설치하세요.

## 도면 속 외부 부품 모델

`MotionSimulator/Drawing/` 안의 구매 부품·표준 부품 3D 모델(모터, 커넥터, 모터드라이버, 프로파일, 기계요소 등)과
제조사 페이지 사본(`.htm`)은 각 제조사·원작자의 저작물입니다. 자세한 내용은 [LICENSE-DRAWINGS.ko.md](LICENSE-DRAWINGS.ko.md)를 보세요.
