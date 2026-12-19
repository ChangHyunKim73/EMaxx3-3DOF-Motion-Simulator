**English** | [한국어](README.ko.md)

# EMaxx3 3DOF Motion Simulator

Everything needed to build a **3-DOF motion simulator** for racing and flight games:
mechanical drawings, electrical schematics, motion-controller firmware (Arduino), the Windows control software,
and a SteamVR driver for an HMD. It is released so anyone can build, study and modify it.

- Developed by MAEUL SOFT Inc. — developer ChangHyun Kim (김창현)
- License: source code [MIT](LICENSE), drawings and schematics [CC BY 4.0](LICENSE-DRAWINGS.md) (exceptions such as vendor part models are listed under [License](#license))

## Demo videos

<p align="center">
  <a href="https://youtu.be/QZehUE5e8bk"><img src="https://img.youtube.com/vi/QZehUE5e8bk/maxresdefault.jpg" width="720" alt="E-Maxx3 (New version) Motion Simulator Test (Assetto Corsa)"></a><br>
  <b>E-Maxx3 (new version) — Assetto Corsa</b><br>
  Test drive in Assetto Corsa on the new E-Maxx3 motion simulator.
</p>

<table>
  <tr>
    <td width="50%" valign="top">
      <a href="https://youtu.be/Nx8G6FtmOe4"><img src="https://img.youtube.com/vi/Nx8G6FtmOe4/maxresdefault.jpg" width="100%" alt="'V-Maxx3' Motion simulator Dirt Rally Jamsa Finland, Iso Oksjarvi, VR Test"></a><br>
      <b>V-Maxx3 — DiRT Rally in VR</b><br>
      The V-Maxx3 model driving the Jämsä (Finland) Iso Oksjärvi stage of DiRT Rally in VR.
    </td>
    <td width="50%" valign="top">
      <a href="https://youtu.be/lniGXDUUSXg"><img src="https://img.youtube.com/vi/lniGXDUUSXg/maxresdefault.jpg" width="100%" alt="KartKraft Motion Simulator Test (no Simtools)"></a><br>
      <b>KartKraft — without SimTools</b><br>
      Driven by the KartKraft plugin built into the PC software, with no SimTools in between.
    </td>
  </tr>
  <tr>
    <td width="50%" valign="top">
      <a href="https://youtu.be/KHGemo7aKJI"><img src="https://img.youtube.com/vi/KHGemo7aKJI/maxresdefault.jpg" width="100%" alt="Forza Horizon 4 Motion Simulator"></a><br>
      <b>Forza Horizon 4</b><br>
      Forza Horizon 4 driving reproduced on the motion simulator.
    </td>
    <td width="50%" valign="top">
      <a href="https://youtu.be/HMM1Cl3TWjY"><img src="https://img.youtube.com/vi/HMM1Cl3TWjY/maxresdefault.jpg" width="100%" alt="NoLimits2 Roller Coaster 3DOF Motion Simulator"></a><br>
      <b>NoLimits 2 roller coaster</b><br>
      A NoLimits 2 roller coaster ride on the 3-DOF motion simulator.
    </td>
  </tr>
</table>

Click a video to play it on YouTube (MAEUL SOFT Inc. channel).

---

## Repository layout

```
MotionSimulator_3DOF/
├─ MotionSimulator/
│  ├─ Arduino/Control/   Motion-controller firmware (Arduino sketch)
│  ├─ PC/
│  │  ├─ SourceCode/     PC control software TwoWiggle (Visual C++ / MFC)
│  │  ├─ Bin/            Prebuilt executable, firmware images (.hex), per-game motion profiles (.mot)
│  │  └─ Install/        Installer projects (Visual Studio Installer, .vdproj)
│  ├─ Drawing/EMaxx3/    Mechanical drawings (Autodesk Inventor, AutoCAD, STEP)
│  └─ Schematic/         Electrical schematics (KiCad, PDF)
├─ HMD/
│  ├─ SourceCode/        SteamVR HMD driver (Zamna), dashboard and test program
│  └─ Drivers/           SteamVR driver folder layout (resources, 32-bit DLL)
└─ docs/                 Technical documents
```

## System overview

```
Game ──(UDP / shared memory / SDK telemetry)──▶ PC software TwoWiggle ──(USB serial)──▶ Arduino controller ──▶ Sabertooth motor driver ──▶ 3 motor axes (+ fan)
```

- **PC software (TwoWiggle)** reads vehicle attitude and acceleration from the game, filters it and turns it into a target position for each axis, which it sends to the controller. Per-game tuning is saved as a motion profile (`.mot`). It also has Lua scripting, SimTools support, motion log recording and playback (`.mld`), multi-simulator sync over UDP, and a firmware updater.
- **Arduino firmware** receives the target positions from the PC and runs closed-loop position control on each axis. Model, CPU and motor driver are selected in `global.h`:
  - Model: `_EMAXX3` (default, 4 axes including the fan) / `_VMAXX3` (3 axes)
  - CPU: `_CPU_SAMD` (default) / `_CPU_SAM`
  - Motor driver: Sabertooth 2x25 packet serial by default, Sabertooth 2x32 when `_SABERTOOTH_2_32` is defined
- **HMD driver (Zamna)** is an OpenVR driver that lets SteamVR use an IMU-based HMD connected over serial. It is old and provided as a reference (see [HMD driver](#hmd-driver-reference-only)).

The PC ↔ controller packet format is documented in [docs/serial-protocol.md](docs/serial-protocol.md).

### Supported games

The PC software has plugins for these games (`MotionSimulator/PC/SourceCode/Plugin*.cpp`):

Assetto Corsa, DiRT 2, DiRT Rally, DiRT Rally 2.0, F1 2015, Microsoft Flight Simulator X (SimConnect),
Forza Horizon 4, GTA V, GRID Autosport, iRacing, KartKraft, NoLimits 2, Project CARS, Project CARS 2, rFactor 2, and SimTools.

How to enable telemetry in each game is described in the comments of the plugin headers (e.g. `PluginDirtRally.h`).

## Getting the repository

```powershell
git clone https://github.com/ChangHyunKim73/EMaxx3-3DOF-Motion-Simulator.git
```

Some files in the drawing folders have long paths (up to 183 characters). On Windows, cloning into a deeply nested folder can fail with `Filename too long`.
Clone into a short path such as `C:\src`, or turn on long paths before cloning. If you use GitHub's Download ZIP, extract it to a short path as well.

```powershell
git config --global core.longpaths true
```

## Quick start

1. Copy the whole `MotionSimulator/PC/Bin/` folder.
2. Flash the controller (Arduino M0 / SAMD21). Prebuilt images are in `PC/Bin/Firmware/`:
   `EMaxx3_20200306.hex` (latest EMaxx3), `EMaxx3_20191218.hex` (previous EMaxx3), `Prototype.hex` (prototype board).
   The firmware update button on the PC software's setup screen uploads the image with the bundled avrdude (the STK500v2 protocol of the Arduino M0 bootloader).
3. Start `TwoWiggle.exe` and select the serial port and the game. Default settings are in `default.ini`.

> The Visual C++ 2015 MFC runtime is required.

## Building

Common environment: Visual Studio 2015 (platform toolset v140), MFC as a shared DLL, Unicode, Windows SDK 8.1.

Open the solution as cloned and build; no path setup is needed.
The ADO type library (`msado15.dll`) is found in its standard Windows location (`Common Files\System\ado`).
The configurations below are verified to build with the VS2015 MSBuild.

| Target | Solution | Verified configurations |
|---|---|---|
| PC software | `MotionSimulator/PC/SourceCode/TwoWiggle.sln` | Release, Debug / x86 |
| HMD driver and dashboard | `HMD/SourceCode/Driver_Zamna/Driver_Zamna.sln` | Release, Debug / x86, x64 |
| HMD test program | `HMD/SourceCode/ZamnaTest/ZamnaTest.sln` | Release / x86 |

With a newer Visual Studio, retarget the platform toolset when you open the solution.

Source files are UTF-8 (Visual C++ sources with a BOM, Arduino sources without), and all comments are in English.

### PC software

- x86 (32-bit) only, because the bundled MSControl, SimConnect and Lua libraries are 32-bit.
- The UI uses the `MSControl` library (`MSControl/MSControls.lib`, `MSControls.dll`), which ships as headers plus prebuilt lib and DLL.
- The Debug build writes its executable straight into `PC/Bin/`. Copy the Release build (`SourceCode/Release/TwoWiggle.exe`) into `PC/Bin/` to run it.

### Arduino firmware

- Target board: Arduino M0 (SAMD21). Install the Arduino SAMD Boards core in the Arduino IDE and select Arduino M0.
- Open `MotionSimulator/Arduino/Control/Control.ino` in the Arduino IDE.
- Install the Sabertooth Arduino library from Dimension Engineering (`Sabertooth.h`; `USBSabertooth.h` for the 2x32).
- Choose model, CPU and motor driver in `global.h`, then upload.
- `Arduino/Control/Library/` holds modified `Uart` and `wiring_analog` files from the Arduino SAMD core.
- `Arduino/Control/Test/Test.ino` is a sketch for testing the motor driver on its own.

### HMD driver (reference only)

> This driver was written years ago and may not work with current SteamVR.
> Use it as a reference for how a serial IMU-based HMD can be attached through an OpenVR driver; whether to use it in practice is up to you.
> The source is verified to build with VS2015, but it has not been tested with current SteamVR.

- Building `HMD/SourceCode/Driver_Zamna/Driver_Zamna.sln` produces the driver (`Driver_Zamna.dll`) and the dashboard (`ZamnaDashBoard.exe`), in `Release/` for x86 and `x64/Release/` for x64.
- Rename the DLL to `driver_zamna.dll`, put it in `HMD/Drivers/bin/win32` or `win64`, and copy the `HMD/Drivers` folder to SteamVR's `drivers/zamna`.
- The repository contains only a prebuilt 32-bit DLL. Build the x64 configuration for 64-bit SteamVR.

## Drawings and schematics

- **Mechanical drawings** `MotionSimulator/Drawing/EMaxx3/`
  - Autodesk Inventor (`.ipt` parts, `.iam` assemblies, `.idw` drawings), AutoCAD (`.dwg`) and STEP (`.stp`/`.step`) files.
  - Top-level assemblies are `Rev6/WA*.iam`, the project file is `Rev6/20WA.ipj`, and the product catalog is `Rev6/Catalog_VMaxx3.pdf`.
  - `Controller/` holds the control box drawings.
  - Some folder names are Korean because Inventor references them by path: `가져온 구성요소` = imported components, `구매품` = purchased parts.
- **Electrical schematics** `MotionSimulator/Schematic/`
  - KiCad projects (legacy `.sch` format): MCU control board, motor driver, expansion board (Rev2.0), keypad
  - PDF: wiring diagram, expansion board schematic and Gerber previews

## Default passwords

The PC software and the HMD dashboard have default passwords per user level.

| Level | Default | How to change |
|---|---|---|
| Hardware Manager | `SUPER1234` | Fixed in source (`m_strHardwareManagerPassword` in `INI.cpp`) |
| Master | `MASTER` | `PASSWORD:` entry in the ini file |
| Engineer | `ENG` | `PASSWORD:` entry in the ini file |

Change them before using the software on real equipment.

## Safety

This is a ride-on motion platform. Check motor power, emergency stop, pinch points and tip-over protection yourself before use.
The materials are provided "as is", and the developers accept no liability for accidents or damage resulting from their use.

## License

| Material | License |
|---|---|
| Source code, firmware, `MSControl` library | [MIT](LICENSE) |
| Original mechanical drawings and electrical schematics | [CC BY 4.0](LICENSE-DRAWINGS.md) |
| Third-party libraries, SDKs and plugins | Their own licenses ([THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)) |
| 3D models of purchased parts (drawing folders such as `가져온 구성요소`, `ITEM`, `구매품`) | Owned by their manufacturers or authors; not covered by CC BY 4.0 |

**rFactor 2 support**: the PC software includes the rFactor 2 shared-memory definitions in `Plugin/rfactor2/rF2State.h` (GPL-3.0).
If you distribute an executable built with rFactor 2 support, you must follow the GPL-3.0 terms.
