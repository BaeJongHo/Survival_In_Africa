# 🌍 Survival In Africa

An **RPG Survival Game** set in the African wilderness, built with **Unreal Engine 4.25** and **C++**.

> Solo-developed and deployed on **Steam**.

![Unreal Engine](https://img.shields.io/badge/Unreal%20Engine-4.25-313131?style=flat&logo=unreal-engine)
![C++](https://img.shields.io/badge/C++-00599C?style=flat&logo=cplusplus&logoColor=white)
![Steam](https://img.shields.io/badge/Steam-Deployed-1b2838?style=flat&logo=steam)

---

## 📖 Overview

Survive in the African wilderness by hunting monsters, gathering resources, and crafting items to grow stronger. Defeat the final boss — the mighty Elephant — to complete the game.

**Key Features:**
- Third-person RPG-style survival gameplay
- Diverse monster AI ecosystem with Prey and Predator behaviors
- Full inventory and crafting system
- Dynamic combat with melee and ranged attacks
- Realistic African landscape with oasis water system

---

## 🎮 Gameplay Systems

### ⚔️ Combat System
- Melee and ranged weapon combat
- Upper/lower body animation blending for natural movement
- Surface-based footstep sounds (grass, sand, rock, wood)
- Camera shake on hit for visceral feedback

### 🤖 AI System (Behavior Tree)
- **Prey AI** (Deer, Zebra, Pig): Patrol → Detect player → Flee
- **Predator AI** (Wolf, Lion, Rhino): Patrol → Detect player → Chase → Attack
- **Boss AI** (Elephant): Enhanced Predator AI with unique attack patterns
- Built with UE4 Behavior Tree, Blackboard, and AI Controller

### Monster Hierarchy
```
Animal (Base)
├── Prey (도망형)
│   ├── Deer (사슴)
│   ├── Zebra (얼룩말)
│   └── Pig (멧돼지)
└── Predator (공격형)
    ├── Wolf (늑대)
    ├── Lion (사자)
    └── Rhino (코뿔소)

Boss: Elephant (코끼리) — Enhanced Predator AI
```

### 📦 Inventory & Crafting
- ListView-based dynamic inventory UI
- Item usage, stacking, and tooltip system
- Crafting system with recipe-based item creation
- Drop item system with physics simulation

### 🌍 World
- Landscape sculpting with layer-blend materials
- Foliage system for environmental detail
- Oasis trigger zones for water/hydration mechanics
- NavMesh-based AI navigation

### 🖥️ UI System
- Title screen, HUD, pause menu
- Crafting window with recipe display
- Inventory with drag-and-drop style interaction
- Item tooltip popups

### 💾 Save/Load
- SaveGameObject-based persistence
- Player state, inventory, and world state preservation

---

## 🛠️ Tech Stack

| Category | Technology |
|----------|-----------|
| Engine | Unreal Engine 4.25 |
| Language | C++ |
| AI | Behavior Tree, Blackboard, AI Controller |
| UI | UMG (Unreal Motion Graphics) |
| Navigation | NavMesh |
| Animation | Animation Blueprint, Blending |
| VCS | Git |

---

## 📁 Project Structure

```
Survival_In_Africa/
├── Config/                    # Engine & game configuration
├── Source/
│   └── Survival_In_Africa/
│       ├── Animal.h/cpp            # Base animal class
│       ├── Deer/Lion/Wolf/...      # Individual animal types
│       ├── BTTask_*.h/cpp          # Behavior Tree tasks
│       ├── BTService_*.h/cpp       # Behavior Tree services  
│       ├── BTDecorator_*.h/cpp     # Behavior Tree decorators
│       ├── Inventory.h/cpp         # Inventory system
│       ├── InventoryItem.h/cpp     # Item logic
│       ├── DropItem.h/cpp          # World drop items
│       ├── GameInfo.h/cpp          # Game state management
│       ├── HitCameraShake.h/cpp    # Combat camera effects
│       └── EndingGameMode.h/cpp    # Game completion logic
└── Survival_In_Africa.uproject     # Project file
```

**Source Code:** 138 C++ files (69 headers + 69 implementations)

---

## 🚀 Getting Started

### Prerequisites
- Unreal Engine 4.25
- Visual Studio 2019 or later

### Build
1. Clone the repository
2. Open `Survival_In_Africa.uproject` with UE4.25
3. Generate Visual Studio project files
4. Build and run

---

## 👤 Developer

**배종호 (Bae Jongho)** — Game Client Developer

- 📧 Email: jhtop96@gmail.com
- 📝 Blog: [https://jhtop0419.tistory.com/](https://jhtop0419.tistory.com/)
- 💼 Career: Netmarble → Smilegate RPG (Lost Ark Mobile)

---

## 📝 Note

This project was developed as a solo indie game before starting professional career. Content assets (textures, models, sounds) are excluded from this repository due to file size. Only source code, configuration, and project files are included.
