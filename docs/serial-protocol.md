**English** | [한국어](serial-protocol.ko.md)

# PC ↔ Controller Serial Protocol

This document describes the protocol between the PC program **TwoWiggle** and the Arduino motion controller.
It was written from the firmware source (`MotionSimulator/Arduino/Control/Control.ino`, `ParseCommand()`)
and the PC side (`MotionSimulator/PC/SourceCode/ArduinoMotionBase.cpp`). When the two disagree, the code wins.

## Link

- The controller uses the native USB port of the Arduino M0 (SAMD21) as a USB CDC serial port (`SerialUSB`).
  The baud rate setting has no effect on USB CDC; the firmware calls `SerialUSB.begin(250000)`.
- All bytes are printable ASCII. There is no checksum; the end byte `E` marks a complete packet.
- The PC is the master. It sends one request and waits for the reply before sending the next one.

## Packet format

### PC → controller (always 16 bytes)

```
X  <type>  <command>  <12 data characters>  E
```

| Byte | Content |
|---|---|
| 0 | `X` start byte. The controller ignores bytes until it sees `X`. |
| 1 | Type: `!` = set / command, `?` = query |
| 2 | Command letter (see below) |
| 3–14 | 12 data characters, normally four 3-digit decimal fields `aaa bbb ccc ddd`. Unused fields are `000`. |
| 15 | `E` end byte. If byte 15 is not `E` the packet is dropped without a reply. |

Example: `X!T128128128000E` sets the target of axes 1–3 to 128 (center) and axis 4 to 0.

### Controller → PC (variable length)

Replies start with `X` and end with `E`. The PC reads until `E`.

| Reply | Meaning |
|---|---|
| `X!<command>E` | Set command accepted, e.g. `X!TE` |
| `X?<command><data>E` | Query result |
| `X@<command><code>E` | Error, e.g. `X@T05E`. Some error replies are followed by CR LF. |

## Positions and axes

- A position is `000`–`255`; `128` is the center of travel.
- Axes 1–3 are the three motion actuators. Axis 4 exists only on EMaxx3 (`_MAX_AXES 4`) and drives the wind fan;
  the PC sends the fan power in that field.
- In commands that take an axis number, axes are numbered from `000`.

## Set commands (`X!`)

| Command | Packet | Data | Reply |
|---|---|---|---|
| Set target | `X!T aaa bbb ccc ddd E` | Target of axes 1–4 | `X!TE`. `X@T05E` if the controller is not in Run mode (2) or a profiled move (`M`, `R`) is still running. |
| Set initial position | `X!I aaa bbb ccc ddd E` | Sets target and PID initial value of each axis | `X!IE` |
| Set PID, all axes | `X!P sss ppp iii ddd E` | `sss`: `000` = gains for moving up, `001` = gains for moving down. P, I, D are sent ×100 (e.g. `150` = 1.50). | `X!PE` |
| Set PID, one axis | `X!Q nnn ppp iii ddd E` | `nnn` = axis × 2 + (0 up / 1 down) | `X!QE`, or `X@C01E` if `nnn` is out of range |
| Jog speed | `X!J sss 000000000 E` | 1–50 (clamped) | `X!JE` |
| Power limit | `X!L aaa lll 000000 E` | Axis `aaa`, maximum motor power `lll` 10–128 (clamped) | `X!LE`, or `X@C01E` if the axis is out of range |
| Initialize | `X!H000000000000E` | Sets every axis target to 128, restores default PID gains and clears the "initialized" flags | `X!HE` |
| Move | `X!M aaa bbb ccc sss E` | Profiled move of axes 1–3 to `aaa bbb ccc` at speed `sss` | `X!ME` |
| Mode | `X!R mmm 000000000 E` | `0` Manual, `1` Auto (stopped), `2` Auto (running). Changing to 0 or 2 sounds the buzzer and moves all axes to position 0. | `X!RE`, or `X@R01E` for an invalid mode. Ignored (but answered `X!RE`) while the controller is in Setup mode. |

## Query commands (`X?`)

| Command | Packet | Reply |
|---|---|---|
| Targets | `X?T000000000000E` | `X?T aaa bbb ccc [ddd] E`, one field per axis |
| PID of an axis | `X?P nnn 000000000 E` | `X?P nnn ppp iii ddd E` (integer part of the current gains), or `X@P01E` |
| Encoder position | `X?C nnn 000000000 E` | `X?C nnn eee 000000 E`, or `X@C01E` |
| Initialization status | `X?H000000000000E` | `X?H f f f [f] E`, one digit per axis, `1` = initialized |
| Scan rate | `X?S000000000000E` | `X?S <12 digits> E`: main-loop iterations in the last second |
| Firmware version | `X?V000000000000E` | `X?V vvvv 00000000 E`, e.g. `0105` (main 100 + sub 05) |
| Process steps (debug) | `X?IS00000000000E` | `X?IS` + seven 4-digit step counters separated by commas + `E` |

## Error codes

| Code | Source | Meaning |
|---|---|---|
| `X@T05E` | Controller | Target rejected: not in Run mode, or a move is in progress |
| `X@C01E` | Controller | Axis number out of range (`Q`, `L`, `?C`) |
| `X@P01E` | Controller | Axis number out of range (`?P`) |
| `X@R01E` | Controller | Invalid mode number |
| 1 | PC | No reply ending in `E` within 1 second |
| 2 | PC | Reply did not start with `X` |

The PC stores the two digits after `X@<command>` as its error number.

## Controller modes

| Mode | Name | How it is entered |
|---|---|---|
| 0 | Manual | Power-on default; Mode switch; `X!R000…` |
| 1 | Auto, stopped | Mode switch; Stop switch; any error while running; `X!R001…` |
| 2 | Auto, running | Start switch; `X!R002…`. Only this mode accepts `X!T`. |
| 10 | Setup | Controller keypad only |

When an error occurs the buzzer sounds until Enter or ESC is pressed on the controller, which clears the error.

## Typical sequence

```
PC                          Controller
X?V000000000000E   ->
                   <-       X?V010500000000E     firmware version
X!H000000000000E   ->
                   <-       X!HE                 initialize (all axes to 128)
X!R002000000000E   ->
                   <-       X!RE                 Auto, running
X!T131126128040E   ->
                   <-       X!TE                 repeated for every game frame
...
```

During a game the PC sends `X!T` again as soon as the previous reply arrives, at most once per millisecond.

## Notes

- The PC program also has functions for `X!S` / `X?S` "sampling time". The current firmware does not implement `X!S`
  (no reply), and its `X?S` returns the loop rate shown above.
- Several PCs can run in sync: the host PC forwards motion data to slave PCs over UDP (port 5555) with the same
  `X!T…E` framing (`SyncSimulator.cpp`, `TwoWiggle.cpp`). This is separate from the controller link.
