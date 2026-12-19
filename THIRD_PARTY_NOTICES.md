**English** | [한국어](THIRD_PARTY_NOTICES.ko.md)

# Third-Party Notices

This repository bundles the following third-party components. Each remains under its original license;
the repository's MIT / CC BY 4.0 licenses do not apply to them.

## Source code and headers

| Component | Location | Copyright holder | License |
|---|---|---|---|
| rF2State.h (rFactor 2 shared-memory structures) | `MotionSimulator/PC/SourceCode/Plugin/rfactor2/rf2state.h` | The Iron Wolf | GPL-3.0 |
| rF2SharedMemoryMapPlugin | `MotionSimulator/PC/SourceCode/Plugin/rfactor2/rF2SharedMemoryMapPlugin-master/` | The Iron Wolf | GPL-3.0 (`LICENSE` in the folder) |
| rFactorSharedMemoryMap | `MotionSimulator/PC/SourceCode/Plugin/rfactor2/rFactorSharedMemoryMap-master/` | Dan Allongo | GPL-2.0 (`LICENSE.txt` in the folder) |
| Project CARS / Project CARS 2 shared-memory headers | `MotionSimulator/PC/SourceCode/pCARS_SharedMemory*.h`, `pCARS2_SharedMemory.h` | MWL (Slightly Mad Studios) | Headers published by the game developer for telemetry integration |
| NoLimits 2 Telemetry (C#) | `MotionSimulator/PC/SourceCode/Plugin/Nolimits/` | Rausch IT | MIT (file header) |
| FlatBuffers | `MotionSimulator/PC/SourceCode/Plugin/KartKraft/Flatbuffers/` | Google Inc. | Apache-2.0 |
| KartKraft telemetry schema (generated code) | `MotionSimulator/PC/SourceCode/Plugin/KartKraft/KartKraft/Frame_generated.h` | KartKraft (Black Delta) | KartKraft telemetry distribution terms |
| Microsoft SimConnect SDK (FSX) | `MotionSimulator/PC/SourceCode/FSX/`, `MotionSimulator/PC/Bin/SimConnect.dll` | Microsoft Corporation | Microsoft Flight Simulator X SDK terms |
| Lua 5.1 | `MotionSimulator/PC/SourceCode/Script/Lua/`, `MotionSimulator/PC/Bin/lua5.1.dll` | Lua.org, PUC-Rio | MIT |
| OpenVR SDK | `HMD/SourceCode/Driver_Zamna/Driver_Zamna/openvr/` | Valve Corporation | BSD-3-Clause |
| driverlog.cpp / driverlog.h (OpenVR sample driver) | `HMD/SourceCode/Driver_Zamna/Driver_Zamna/` | Valve Corporation | BSD-3-Clause (OpenVR SDK) |
| Arduino SAMD core (modified `Uart`, `wiring_analog`) | `MotionSimulator/Arduino/Control/Library/` | Arduino LLC | LGPL-2.1 or later |

## Code by other authors, published with permission

| Component | Location | Author | License |
|---|---|---|---|
| AHRS (IMU attitude estimation) | `HMD/SourceCode/Driver_Zamna/Driver_Zamna/IMU.h`, `IMU.cpp`, and the copies in `HMD/SourceCode/ZamnaTest/ZamnaTest/` | Original: Kim Dae Hyun (2013, for PIC18F25K80). Ported to a C++ class by ChangHyun Kim (2019). | MIT, published with the original author's permission |

`IMU.cpp` also contains an implementation of Sebastian Madgwick's orientation filter, based on the open-source IMU and AHRS
algorithms published by x-io Technologies (http://x-io.co.uk/open-source-imu-and-ahrs-algorithms/).
If you reuse that part, check the terms of the original x-io source.

## Binaries

| Component | Location | Copyright holder | License |
|---|---|---|---|
| rF2SMMonitor.exe, rFactor2SharedMemoryMapPlugin64.dll | `MotionSimulator/PC/SourceCode/Plugin/rfactor2/` | The Iron Wolf | GPL-3.0 (source in `rF2SharedMemoryMapPlugin-master/` in the same folder) |
| SimTools Plugin API | `MotionSimulator/PC/SourceCode/SimTools/` | SimTools | SimTools plugin development terms |
| avrdude, avrdude.conf | `MotionSimulator/PC/Bin/Firmware/` | The AVRDUDE developers | GPL-2.0 (source: https://github.com/avrdudes/avrdude) |
| libusb0.dll (libusb-win32) | `MotionSimulator/PC/Bin/Firmware/` | The libusb-win32 developers | LGPL |
| wxLua (wx.dll), luars232.dll | `MotionSimulator/PC/Bin/Script/` | Their respective authors | Their respective licenses |

## Not included

- **Sabertooth Arduino Library** (Dimension Engineering): required to build the firmware. Download it from the Dimension Engineering website and install it in the Arduino IDE.

## Third-party CAD models

3D models of purchased and standard parts in `MotionSimulator/Drawing/` (motors, connectors, motor drivers, aluminum profiles, machine elements, etc.)
and the saved manufacturer pages (`.htm`) are the work of their manufacturers or authors. See [LICENSE-DRAWINGS.md](LICENSE-DRAWINGS.md).
