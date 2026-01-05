# 🏰 THE FORT OF SHADOWS (C++)

**The Fort of Shadows** is a robust, console-based RPG engine built using modern C++ and Object-Oriented Programming (OOP) principles.

Unlike simple linear text adventures, this project features a **state-machine driven game engine**, a turn-based combat system with RNG variance, and a persistent RPG progression system.

---

## 📌 Overview

Players step into the shoes of a hero exploring a cursed fortress. The goal: defeat the Skeleton Guards, find the Iron Key to unlock the Main Gate, and confront the Cursed Knight in the Throne Room.

This project demonstrates:
* **Game Loop Architecture:** Managing game states seamlessly.
* **OOP Design:** Polymorphic entities (Player vs. Enemy).
* **Memory Management:** Dynamic allocation of game objects.
* **Cross-Platform Design:** Custom utility wrappers for system-specific commands.

---

## ⚙️ Game Engine Architecture

The core of the application is the `GameEngine` class, which utilizes a **Finite State Machine (FSM)** to control the application flow. This prevents "spaghetti code" and allows for modular expansion.



### The State Cycle:
1.  **START:** Character creation and class selection.
2.  **EXPLORE:** The main hub where players interact with the world (Inventory, Movement).
3.  **COMBAT:** A sub-loop that locks the player until victory or defeat.
4.  **END:** Win/Loss conditions and replayability checks.

---

## ✨ Features

### ⚔️ Tactical Combat System
* **Turn-Based Logic:** Player and Enemy take turns attacking.
* **RNG Mechanics:**
    * **Critical Hits:** 10% chance to deal double damage.
    * **Damage Variance:** Attacks have a ±20% damage fluctuation for realism.
    * **Evasion:** Enemies have a chance to miss their attacks.
* **Enemy AI:** Enemies scale in difficulty and have distinct stats.

### 🧙 Class & Progression System
| Class | Focus | Stats |
| :--- | :--- | :--- |
| **Warrior** | Tank | High HP (140), High Defense |
| **Mage** | DPS | Low HP (80), High Attack |
| **Rogue** | Balanced | Moderate stats, reliant on Crit RNG |

* **Leveling Up:** Defeating enemies grants XP. Leveling up automatically restores health and increases Max HP and Attack power.

### 🎒 Inventory & Items
* **Dynamic Storage:** Uses `std::vector` to manage a dynamic inventory.
* **Key Items:** The "Iron Key" is required to unlock specific game states (The Gate), demonstrating boolean flag logic (`gateOpen`).

---

## 🛠️ Technical Implementation

### Key C++ Concepts Used
* **Polymorphism:** `Player` and `Enemy` inherit from the abstract base class `Creature`.
* **Standard Template Library (STL):** Extensive use of `vector` for inventory and `string` for text manipulation.
* **Random Number Generation:** Uses `<random>` and `std::mt19937` (Mersenne Twister) for high-quality RNG, avoiding the bias of `rand()`.
* **Preprocessor Directives:** Uses `#ifdef _WIN32` to ensure `Sleep()` and `system("cls")` work on Windows, while using `usleep()` and ANSI escape codes for Linux/macOS.

---

## ▶️ How to Compile & Run

### Prerequisites
You need a C++ compiler (GCC, Clang, or MSVC) installed.

### 🐧 Linux / macOS
Open your terminal and run:
g++ main.cpp -o fort
./fort

---

## 🎮 Controls

### The game is controlled entirely via keyboard input.

* **Input:** Type the number corresponding to your choice and press Enter.

* **Navigation:** Follow on-screen prompts to explore or fight.

* **Tip:** If you choose the Mage, be careful! You deal high damage but cannot take many hits. Use your potions wisely.

---

## 📄 License

  - This project is licensed under the MIT License, allowing free use, modification, and distribution for educational and personal purposes.

---

## 🗂️ Project Structure

```text
text-based-rpg-cpp/
│
├── .gitignore
├── LICENSE
├── README.md
└── main.cpp

