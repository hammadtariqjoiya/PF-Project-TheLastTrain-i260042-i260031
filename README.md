# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

**Team:** i260042-Muhammad Hammad Tariq Joiya and i260031-Dawood Asmat Bajwa
**Section:** AI_A 

A text-based rescue game for the console. You move through a 5-floor, 20-room building, rescue an injured
passenger and a stranded cat, find three hidden clue digits to open a cabinet, repair a lift, and board the last
train before your **Energy** or **Time** runs out.
The program acts as the *referee*: it checks every command, charges Energy and Time only for valid actions,
and gives exactly the same output every time it receives the same commands. Games can be saved and resumed.

---

## 🔷 Architecture Overview
This project follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and arrays.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`), configuration (`initial-state.txt`) and the test scripts (`test_*.txt`).
- `out/`: Runtime save states (`savegame.txt`) and session summary reports (`game_summary.txt`). One completed sample run is committed.
- `docs/`: Blueprint diagrams (`Project_Diagram.jpg`, `Flowchart.png`) and the console screenshot (`ConsoleUI.png`).

| File | Job |
| `simulator.cpp` | the game engine: main loop and the command handlers (move, inspect, collect, use, unlock) |
| `physics.cpp` | which rooms connect, what a move costs, safe Energy/Time changes, inventory |
| `switches.cpp` | lifts, the locked door, the fuse and the cabinet code |
| `level.cpp` | reads `building.txt` and `initial-state.txt`, checks the start room |
| `logger.cpp` | save, load and the final summary report |
| `viewer_iface_core.cpp` | dashboard, building map, room details, objectives checklist |
| `util.cpp`, `config.h`, `state.h` | shared helpers, all fixed numbers, map symbols and the 16 objective flags |

---

## 🔷 Requirements
- A `g++` compiler that supports **C++17** (Linux, macOS, or Windows with MinGW / WSL).

## 🔷 Build Instructions (g++ C++17)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```
This prints nothing: zero errors and zero warnings.

## 🔷 Run the Game
Always run from the **project's main folder** (the file paths are relative):
```bash
./last_train            # Windows: last_train.exe
```
1. The game asks for a starting floor (1-5), then a starting room (1-4).
2. Type commands from the table below. Type `help` at any time.
3. To resume a saved game, start the program and type `load`.

## 🔷 Commands
| Command | What it does | Cost (Energy / Time) |
|---|---|---|
| `move <floor> <room>` | go to a connected room, e.g. `move 3 1` | door/stairs 2/1, window 3/2, lift 4/3 |
| `inspect` | search the room (reveals clue digits) | 1 / 1 |
| `collect <symbol>` | pick up an item, e.g. `collect <` | 1 / 1 (+ item bonus) |
| `use <symbol>` | use an item where it belongs, e.g. `use %` | 1 / 1 |
| `unlock <code>` | enter the cabinet code in F5-R1 | 1 / 1 if correct, free if wrong |
| `map`, `status`, `inventory`, `room`, `objectives` | show screens | free |
| `save`, `load` | save to / resume from `out/savegame.txt` | free |
| `help`, `quit` | command list / leave (summary is still written) | free |

**Item symbols:** `<` Master Key, `*` Fuse, `(` Lift Pass, `@` Cat Carrier, `%` Medical Kit,
`$` Emergency Access Card, `^` Cabinet / Train Key, `)` Energy Pack, `\` Emergency Toolkit, `&` Observation Token.

**Golden rule:** an invalid or rejected action costs nothing. Energy and Time are only charged after an action succeeds.

---

## 🔷 Tests and Proof of Determinism
Every `data/test_*.txt` is a list of typed commands (first two lines = start floor and start room).
Run one script twice and compare:
```bash
./last_train < data/test_victory.txt > run1.txt
./last_train < data/test_victory.txt > run2.txt
diff run1.txt run2.txt          # no output means identical   (Windows: fc run1.txt run2.txt)
```
Compare `out/game_summary.txt` from the two runs the same way. To run everything in one go:
```bash
bash run_all_tests.sh
```
It builds the game, runs every script twice, compares console output and summaries, and regenerates the sample run in `out/`.

| Script | Start | What it proves | Final Energy / Time / Score |
|---|---|---|---|
| `test_basic.txt` | F1-R1 | costs, key, locked door, fuse, lift pass | 78 / 35 / 60 |
| `test_invalid.txt` | F1-R1 | invalid actions cost nothing | 96 / 48 / 0 |
| `test_cap.txt` | F1-R4 | cost, then bonus, then cap at 100; only two Energy Packs | 100 / 48 / 0 |
| `test_lift2_card.txt` | F4-R2 | exactly 3 emergency Lift 2 trips, the 4th is refused | 75 / 33 / 0 |
| `test_timeout.txt` | F1-R1 | Time reaches 0, so DEFEAT and the summary is written | 25 / 0 / 0 |
| `test_saveload.txt` | F1-R1 | save, move away, load: state restored exactly | 96 / 47 / 10 |
| `test_victory.txt` | F5-R1 | full 46-action run to VICTORY | 4 / 1 / 500 |
| `test_bad_input.txt` | - | nonsense input never crashes, nothing charged | 100 / 50 / 0 |
| `test_sample_run.txt` | F5-R1 | victory run with a `save`; produced the files in `out/` | 4 / 1 / 500 |

**Why it is deterministic:** no random numbers, no clock, every array is initialised, nothing that changes between
runs is printed, and output files are overwritten (never appended).

---

## 🔷 Design Decisions (where the brief was unclear)
| ID | Question | Our choice | Reason |
|---|---|---|---|
| D1 | Time start / max | Time **starts at 50** and is clamped to 0-100 (`config.h`, `initial-state.txt`) | brief: initial Time = 50, meters clamped 0-100 |
| D2 | Start room | the player chooses; it must be inside the building | brief says `PLAYER_SELECTS` |
| D3 | Lift 1 | rider may leave from R2 or R3 and arrive in R2 or R3 | otherwise most rooms are unreachable |
| D4 | Locked door | holding the Master Key is enough; walking costs the normal door price | brief: "requires the key in inventory" |
| D5 | Cost vs bonus order | cost, then bonus, then clamp, then check for zero | avoids a false defeat on an Energy Pack |
| D7 | Clue digits | found by `inspect`, never carried in the bag | brief: "discovered on inspection" |
| D8 | Rescue / cat | must `use` the Medical Kit / Cat Carrier in the right room | items must be used in place |
| D9 | Cabinet | a correct code costs 1/1, a wrong code is free; the Train Key is then collected from `^` | cabinet and key share one symbol |
| D10 | Victory | in F5-R2 with passenger rescued and cat secured: use the Train Key (+100), then mission won (+100) | brief does not state it |
| D11 | Vanishing items | Energy Pack, Toolkit, Token apply instantly; Fuse leaves the bag when installed | brief calls these single-use |
| D12 | Second Energy Pack | created by the map loader; `building.txt` is never edited | map shows one symbol |
| D13 | Quit / end of input | the summary is still written | brief: summary on termination |
| D14 | Save / load | free, allowed at any time | brief is silent |

---

## 🔷 Known Limitations
- Items are typed as symbols (`collect <`), not words.
- A few start rooms (F3-R2, F3-R3, F3-R4, F4-R3, F4-R4) are "trap" starts: the way out needs a key or a working lift.
- A full victory is only possible from floors 4-5, with 1 to 7 Time to spare. The Time budget is very tight by design.
- `savegame.txt` stores numbers (character codes), so it is not easy to read by eye.

## 🔷 Folder Layout
```
PF-Project-TheLastTrain-i260042-i260031/
├── README.md
├── run_all_tests.sh
├── CMakeLists.txt
├── include/      config.h state.h level.h simulator.h physics.h switches.h logger.h util.h viewer_iface.h
├── src/core/     main_core.cpp level.cpp simulator.cpp physics.cpp switches.cpp logger.cpp util.cpp viewer_iface_core.cpp
├── data/         building.txt initial-state.txt test_*.txt
├── out/          savegame.txt game_summary.txt   (sample run)
└── docs/         Project_Diagram.jpg Flowchart.png ConsoleUI.png
```