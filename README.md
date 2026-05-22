# 🔢 Lab10 - TM1637 Bomb Game, Stopwatch and Seven-Segment Display Demos

> Raspberry Pi GPIO + TM1637 Four-Digit Seven-Segment Display Demo Project

---

## 📌 Project Description

This project uses Raspberry Pi GPIO to control a TM1637 four-digit seven-segment display.  
The program is implemented in C with `libgpiod`.

This project includes four demo demonstrations:

1. ⏳ Basic countdown from 1000 to 0
2. ⏱️ Stopwatch with blinking effect
3. 💣 Fake bomb defusal game - success mode
4. ☠️ Fake bomb defusal game - failure mode

---

## 🧰 Hardware Requirements

- Raspberry Pi with Raspberry Pi OS
- TM1637 four-digit seven-segment display
- Jumper wires
- Breadboard

---

## 🔌 Pin Connection

| TM1637 Pin | Raspberry Pi GPIO |
|---|---|
| CLK | GPIO 25 |
| DIO | GPIO 24 |
| VCC | 3.3V |
| GND | GND |

> GPIO numbers use BCM numbering.

---

## 💻 Software Requirements

Install required packages:

```bash
sudo apt update
sudo apt install -y gcc make libgpiod-dev gpiod
```

---

## 📁 Project Structure

```text
linux_driver_iii_tm1637/
├── README.md
├── .gitignore
├── example.c
├── stopwatch.c
├── bomb_game.c
├── images/
│   ├── bomb_game_success_terminal.png
│   └── bomb_game_fail_terminal.png
└── videos/
    ├── demo_1_basic_countdown_1000_to_0.mp4
    ├── demo_2_stopwatch_blink_off.mp4
    ├── demo_3_bomb_game_success_6666.mp4
    └── demo_4_bomb_game_fail_8888.mp4
```

---

## 📄 Files

| File | Description |
|---|---|
| `example.c` | Basic demo: countdown from 1000 to 0 |
| `stopwatch.c` | Stopwatch demo: counts up from 0000, stops with Ctrl + C, blinks 4 times, then turns off |
| `bomb_game.c` | Fake bomb defusal game with random number guessing |
| `images/` | Demo screenshots |
| `videos/` | Demo videos |

---

## ✅ Implemented Required Functions

The following required functions are implemented in the programs:

- `initialize()`
- `end()`
- `writeDIO()`
- `writeCLK()`
- `clearDisplay()`

---

## ⏳ Demo 1: Basic Countdown

This program displays a countdown on the TM1637 seven-segment display:

```text
1000 → 900 → 800 → 700 → ... → 0
```

After the countdown ends, the display is cleared.

Compile:

```bash
gcc example.c -o example -lgpiod
```

Run:

```bash
sudo ./example
```

Demo video:

[🎬 Demo 1 - Basic Countdown from 1000 to 0](videos/demo_1_basic_countdown_1000_to_0.mp4)

---

## ⏱️ Demo 2: Stopwatch with Blinking Effect

This program works as a simple stopwatch.

The display shows:

```text
0000 → 0001 → 0002 → 0003 → ...
```

Press `Ctrl + C` to stop the stopwatch.  
After stopping, the current number blinks 4 times and then the display turns off.

Compile:

```bash
gcc stopwatch.c -o stopwatch -lgpiod
```

Run:

```bash
sudo ./stopwatch
```

Demo video:

[🎬 Demo 2 - Stopwatch Blink and Turn Off](videos/demo_2_stopwatch_blink_off.mp4)

---

## 💣 Demo 3: Fake Bomb Defusal Game - Success Mode

This program creates a fake bomb defusal number guessing game.

Rules:

- The seven-segment display counts down from 30 seconds.
- The answer is randomly generated from 0 to 100.
- The user enters guesses in the terminal.
- If the answer is larger, the terminal shows `> number`.
- If the answer is smaller, the terminal shows `< number`.
- If the user guesses correctly before time runs out, the terminal shows `恭喜拆除炸彈`.
- The TM1637 display shows `6666`.

Compile:

```bash
gcc bomb_game.c -o bomb_game -lgpiod
```

Run:

```bash
sudo ./bomb_game
```

Demo video:

[🎬 Demo 3 - Bomb Game Success 6666](videos/demo_3_bomb_game_success_6666.mp4)

Screenshot:

![Bomb Game Success Terminal](images/bomb_game_success_terminal.png)

---

## ☠️ Demo 4: Fake Bomb Defusal Game - Failure Mode

If the user does not guess the correct number before the countdown ends:

- The terminal shows `來世再相見`.
- The TM1637 display shows `8888`.
- The display is cleared after a few seconds.

Compile:

```bash
gcc bomb_game.c -o bomb_game -lgpiod
```

Run:

```bash
sudo ./bomb_game
```

Demo video:

[🎬 Demo 4 - Bomb Game Failure 8888](videos/demo_4_bomb_game_fail_8888.mp4)

Screenshot:

![Bomb Game Failure Terminal](images/bomb_game_fail_terminal.png)

---

## 🎞️ Demo Videos Summary

| Demo | Function | Video |
|---|---|---|
| ⏳ Demo 1 | Basic countdown from 1000 to 0 | [Watch Video](videos/demo_1_basic_countdown_1000_to_0.mp4) |
| ⏱️ Demo 2 | Stopwatch with blinking effect | [Watch Video](videos/demo_2_stopwatch_blink_off.mp4) |
| 💣 Demo 3 | Bomb game success, display 6666 | [Watch Video](videos/demo_3_bomb_game_success_6666.mp4) |
| ☠️ Demo 4 | Bomb game failure, display 8888 | [Watch Video](videos/demo_4_bomb_game_fail_8888.mp4) |

---

## 🖼️ Demo Screenshots Summary

| Demo | Screenshot |
|---|---|
| 💣 Bomb game success | ![Success](images/bomb_game_success_terminal.png) |
| ☠️ Bomb game failure | ![Failure](images/bomb_game_fail_terminal.png) |

---

## 🛠️ How to Compile All Programs

```bash
gcc example.c -o example -lgpiod
gcc stopwatch.c -o stopwatch -lgpiod
gcc bomb_game.c -o bomb_game -lgpiod
```

---

## ▶️ How to Run All Demos

Basic countdown:

```bash
sudo ./example
```

Stopwatch:

```bash
sudo ./stopwatch
```

Fake bomb defusal game:

```bash
sudo ./bomb_game
```

---

## 👤 Author

- Student ID: 614530003
- Name: 吳東穎
