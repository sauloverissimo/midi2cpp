# [midi2cpp](../..) | Device MIDI 2.0
## Teensy 4.1

[![Compliant with MIDI 2.0 Workbench](https://img.shields.io/badge/MIDI%202.0%20Workbench-compliant-0d9488?labelColor=17151f)](https://github.com/midi2-dev/MIDI2.0Workbench)

USB MIDI 2.0 device on the **Teensy 4.1** (Cortex-M7 @ 600 MHz, 1 MB SRAM). First Arduino IDE / arduino-cli recipe in midi2cpp. Backend (63 LOC, `src/teensy41_midi2.{h,cpp}`) bridges the Teensy cores fork USB MIDI 2.0 primitives (`usbMIDI2.read/write/altSetting`) into `midi2::Device` / `midi2::CI`.

![teensy41-midi2 banner](monitor/properties.png)

> ![override](https://img.shields.io/badge/-override-purple.svg) **Cores fork + USB names override.** Built against the Teensy cores fork [`sauloverissimo/cores`](https://github.com/sauloverissimo/cores/tree/feature/usb-midi2-descriptors) branch `feature/usb-midi2-descriptors` (USB MIDI 2.0 descriptor + raw I/O primitives, submitted upstream as [PaulStoffregen/cores#803](https://github.com/PaulStoffregen/cores/pull/803)). Overlay the nine files the fork changes in `teensy4/` (`usb.c`, `usb_desc.c`, `usb_desc.h`, `usb_inst.cpp`, `usb_midi.c`, `usb_midi.h`, `usb_midi2.c`, `usb_midi2.h`, `usb_names.h`) onto your Teensyduino install at `~/.arduino15/packages/teensy/hardware/avr/<version>/cores/teensy4/`. Manufacturer + Product strings come from `src/usb_names_override.c` via the cores' weak-alias hook (`usb_names.h`).

> ![boards](https://img.shields.io/badge/-boards-blue.svg) **USB Type menu entries.** The cores fork carries the USB MIDI 2.0 implementation, but the Arduino IDE Tools > USB Type menu entries live one level up in the Teensyduino install. Copy [`boards.local.txt`](boards.local.txt) into `~/.arduino15/packages/teensy/hardware/avr/<version>/` (Linux / macOS) or `C:\Users\<user>\AppData\Local\Arduino15\packages\teensy\hardware\avr\<version>\` (Windows; `C:\Program Files (x86)\Arduino\hardware\teensy\avr\` on an IDE 1.x with the Teensyduino installer), then restart the Arduino IDE. The snippet was contributed by **h4yn0nnym0u5e** via the [PJRC forum thread #55239, post #368245](https://forum.pjrc.com/index.php?threads/midi-2-0.55239/post-368245), and covers Teensy 4.1, 4.0 and MicroMod.

## USB identity

| Field | Value |
|---|---|
| VID:PID | `16C0:0485` (PJRC `USB_TYPE = MIDI2` slot under the V-USB shared VID, kept intact) |
| Manufacturer | `midi2.diy` (via `src/usb_names_override.c` weak-alias hook) |
| Product | `Teensy41` (via `src/usb_names_override.c` weak-alias hook) |
| iSerial | per-board chip serial |
| Endpoint Name | `Teensy41` |
| Product Instance ID | `Teensy41-showcase-0001` |
| FB 0 | `Main` (Bidirectional, Group 0 in API / `Group 1-1` in ALSA, both protocols). Both naming paths carry it: the sketch answers Function Block Discovery for hosts that ask over UMP Stream (Linux ALSA, the MIDI 2.0 Workbench), and the cores fork names the block in the GTB descriptor (`iBlockItem`), which Windows MIDI Services reads. |
| MIDI-CI Manufacturer ID | `{0x7D, 0x00, 0x00}` (MMA educational prefix) |

Forking into a real product requires replacing both VID and PID per USB-IF rules (pid.codes, V-USB sub-allocation, or USB-IF VID).

## Build

Requires Arduino IDE 2.x with Teensyduino 1.60+, the cores fork overlaid (see note above), and the `midi2cpp` Arduino library on your sketchbook (the midi2 core is bundled).

```bash
arduino-cli compile -b teensy:avr:teensy41:usb=midi2 .
arduino-cli upload  -b teensy:avr:teensy41:usb=midi2 -p <port> .
```

In the Arduino IDE: Tools > USB Type > MIDI 2.0 before pressing Upload.

For USB audio on the same cable, choose **Serial + MIDI 2.0 + Audio** (`usb=midi2serialaudio`). It pairs the MIDI 2.0 endpoint with the audio interface of the stock Serial + MIDI + Audio type. **electron-rare** ran it on a Teensy 4.1 with macOS 27.3, MIDI and audio both ways ([bench](https://github.com/electron-rare/hw-test-benches/tree/main/teensy41-usb-midi2-pr803), cores commit `de46013`). Reports from other systems are welcome on the [PJRC forum thread](https://forum.pjrc.com/index.php?threads/midi-2-0.55239/).

## Troubleshooting

**`#error "midi2cpp requires C++17 or newer"`.** The Teensyduino in use is older than 1.60, which defaulted to `gnu++14`. Teensyduino 1.60+ already builds with `-std=gnu++17`, so updating removes the error. To stay on an older Teensyduino, add `-std=gnu++17` to `teensy41.build.flags.cpp` in `hardware/teensy/avr/boards.txt`. Reported by **yeahtuna** on the [PJRC forum thread #55239](https://forum.pjrc.com/index.php?threads/midi-2-0.55239/).

**`undefined reference to 'usb_midi_write_packed_n'`** (Teensyduino 1.60) **or `implicit declaration of function 'usb_midi_write_packed_n'`** (Teensyduino 1.62). The overlay is missing `usb_midi.c` and `usb_midi.h`. Copy all nine files listed above. Reported by **yeahtuna** on the [PJRC forum thread #55239](https://forum.pjrc.com/index.php?threads/midi-2-0.55239/).

**Arduino IDE 1.8.19 (classic).** The paths above target the Arduino IDE 2.x / arduino-cli layout (`~/.arduino15/packages/teensy/hardware/avr/<version>/`). On the classic IDE 1.8.19 the cores fork overlays onto `<arduino>/hardware/teensy/avr/cores/teensy4/`, and `boards.local.txt` goes in `<arduino>/hardware/teensy/avr/`.

## Hardware

![teensy41-midi2 board](board/board.png)

| Pin | Function |
|---|---|
| USB device port (micro-USB) | enumerates as USB MIDI 2.0 device on host |
| LED 13 (built-in) | not wired |

Teensy 4.1 pinout: <https://www.pjrc.com/store/teensy41.html>.

## Validation

```bash
aconnect -l                    # client X: 'Teensy41' [type=kernel]
amidi -p hw:X,1,0 -d           # downscaled MIDI 1.0 view
ls /dev/snd/umpC*D0            # raw UMP stream
```

Windows: Microsoft MIDI Services Console `midi endpoint properties` shows native data format `Universal MIDI Packet (MIDI 1.0 or MIDI 2.0 protocol)` and the registered Profile / Properties.

Hardware validated 2026-05-25 on Linux ALSA (rawmidi UMP capture, MT 0x4 / 0xD / 0x0 confirmed) and Windows MIDI Services Console (RC4, Production Preview) showing the showcase loop decoded natively as MIDI 2.0.

## Spec coverage

Full UMP surface (Cortex-M7 @ 600 MHz, 1 MB SRAM, in budget).

| UMP MT | Spec | Notes |
|---|---|---|
| 0x0 JR Timestamp | M2-104-UM §3.5.2 | heartbeat 500 ms via `enableJRHeartbeat` |
| 0x4 MIDI 2.0 CV | M2-104-UM §4.2 | NoteOn/Off (16-bit vel), CC (32-bit), PitchBend (32-bit), ChannelPressure (32-bit), Program, Per-Note PitchBend, Reg Per-Note Controller |
| 0xD Flex Data | M2-104-UM §6 | Set Tempo (120 BPM), Set Time Signature (4/4) |
| 0x3 SysEx7 | M2-104-UM 7.7 | Universal Identity Reply, auto-fragmented |
| 0x5 SysEx8 + Mixed Data Set | M2-104-UM 7.8/7.10 | single stream id, single-chunk MDS |
| 0xF UMP Stream | M2-104-UM §7 | Endpoint Info, Device Identity, Endpoint Name, Product Instance ID, FB Info, FB Name |

MIDI-CI: Discovery + Endpoint Info, Profile GM 1, Property Exchange (DeviceInfo, ChannelList, ProgramList + built-in ResourceList) + Process Inquiry MIDI report.

## Showcase

![teensy41-midi2 stack](board/stack.png)

96-line sketch `teensy41-midi2.ino` runs a 5-second loop:

1. `sendNoteOn` 16-bit velocity `0xC000`, 200 ms sustain, then `sendNoteOff`
2. `sendCC` 32-bit on CC 1 (Modulation) and CC 74 (Brightness)
3. `sendPitchBend` 32-bit, `sendChannelPressure` 32-bit, `sendProgram`
4. `sendPerNotePitchBend` and `sendRegPerNoteController` (Volume)
5. `sendTempo` 120 BPM and `sendTimeSignature` 4/4 via Flex Data

`demo_note` walks 60..72 across cycles so each NoteOn is distinguishable on a logic analyzer.

## License

MIT, inherits parent [`midi2cpp` LICENSE](../../LICENSE).
