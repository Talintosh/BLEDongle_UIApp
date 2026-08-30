# BLEDongle_App — Bluetooth Master

Host software for a dual-radio USB dongle. The host sees one USB HCI function and one dual-mode adapter. BLE and Classic are separate chips behind that function.

## Programs

| Program | Role |
|---|---|
| **BLEDongle_ConsoleApp** | Core. USB / HCI / adapter logic lives here. |
| **BLEDongle_UIApp** | UI only. It runs the console and displays the result. It does not talk to BlueZ or the dongle itself. |
| **shared/** | Code both programs use, currently the language handling. |

## Build

The top-level `CMakeLists.txt` builds both. Either program also configures on its own, which is what Qt Creator does when you open one of the subdirectories.

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64
cmake --build build
```

## Console

```
BLEDongle_ConsoleApp [--json] [--language <code>] [--list-languages] [status]
```

`status` prints human-readable text. `status --json` prints the UI's contract: field values are stable machine tokens such as `dual_mode_le_bredr`, never display text, so the caller owns presentation.

The UI finds the console beside its own binary, via `BLEDONGLE_CONSOLE`, on `PATH`, or in the sibling `BLEDongle_ConsoleApp/build/<kit>/` directory that Qt Creator produces.

## Languages

English (UK), 中文（台灣）, 中文（简体）, Français, Deutsch, Español, Italiano, Nederlands, Português (Brasil), 日本語, 한국어.

Both programs work from one shared language list. The UI's Language menu saves the choice; with nothing saved it follows the system locale.

The console picks its language in this order, following normal CLI convention:

1. `--language <code>`, for that run only
2. `LC_ALL`, `LC_MESSAGES`, or `LANG`, if any is set
3. the language saved by the UI
4. the system locale

So `LC_ALL=C BLEDongle_ConsoleApp status` gives untranslated output even when the UI is set to something else. Nothing the console does writes the saved setting — that stays the UI's job.

JSON output is never translated and is byte-identical across locales, so it is safe to parse. Bluetooth terms (HCI, BLE, BR/EDR, GATT, Channel Sounding, eSCO) and stack names (BlueZ, PipeWire) stay untranslated everywhere.

Working title: Bluetooth Master.
