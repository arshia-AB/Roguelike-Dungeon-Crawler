# 🏰 Dungeon Crawler (Rogue-like)

![Language](https://img.shields.io/badge/language-C-00599C?style=flat-square&logo=c)
![UI](https://img.shields.io/badge/UI-ncurses-2b2b2b?style=flat-square)
![Platform](https://img.shields.io/badge/platform-terminal-lightgrey?style=flat-square)
![Status](https://img.shields.io/badge/status-completed-brightgreen?style=flat-square)

A terminal-based, turn-based dungeon crawler written in **C** using **ncurses**, inspired by the classic game **Rogue**. Developed as the course project for "Fundamentals of Programming," Department of Computer Engineering, **Sharif University of Technology**.

The project was built in two phases:
- 🧭 **Phase 1** — core game loop: menus, user accounts, procedural map generation, movement, food, gold, item collection, and save/continue.
- ⚔️ **Phase 2** — combat layer: monsters, weapon usage, ranged/melee attacks, potion effects, and the final Treasure Room with win/lose conditions.

---

## 🛠️ Tech Stack
- **Language:** C
- **UI:** [ncurses](https://invisible-island.net/ncurses/) for terminal rendering

## 📑 Table of Contents
- [🗂️ Menus](#️-menus)
- [💬 Game Messages](#-game-messages)
- [🗺️ Map Generation](#️-map-generation)
- [🚶 Player Movement](#-player-movement)
- [🍖 Food](#-food)
- [🪙 Gold](#-gold)
- [🗡️ Weapons & Spells](#️-weapons--spells)
- [👹 Monsters (Phase 2)](#-monsters-phase-2)
- [⚔️ Combat (Phase 2)](#️-combat-phase-2)
- [🧪 Potions (Phase 2)](#-potions-phase-2)
- [❤️ Health & Hunger](#️-health--hunger)
- [💾 Save & Continue](#-save--continue)
- [🏆 Treasure Room & Game End](#-treasure-room--game-end)
- [🎮 Controls](#-controls)
- [🚀 Build & Run](#-build--run)

---

## 🗂️ Menus

### New User Registration
Creates a new user from a username, password, and email, and persists the account to disk (survives restarting the app). Validation rules:
- Username must not already exist.
- Password must be at least 7 characters.
- Password must contain at least one digit, one uppercase letter, and one lowercase letter.
- Email must match a valid format (`xxx@y.zzz`), otherwise an error is shown.

✨ *Bonus:* random password generation option.

### Login
Log in with username and password, with an appropriate error message on invalid credentials. Guest login is also supported.

✨ *Bonus:* a "forgot password" flow.

### Pre-Game Menu
The hub screen offering:
- **New Game** — starts a fresh run from the beginning, respecting whatever settings were configured.
- **Continue Game** — lists the player's saved games by name and resumes the selected one from the exact state (location, map exploration, etc.) it was saved in.
- **Leaderboard** — a scoreboard of top players, showing per row: rank, username, total score, total gold, number of completed games, and account "experience" (time since first game). The logged-in player's own row is visually distinguished (e.g. bold font or a marker), and the top 3 players get further distinct styling (row color, font, special titles like *goat*/*legend*, etc.).
  - ✨ *Bonus:* medal/cup icons for the top 3, pagination, and scrolling.
- **Settings** — difficulty level, hero color, and (bonus) a background music track picker from a preset list.

## 💬 Game Messages
A dedicated on-screen message area reports events as they happen: hits dealt/received, items picked up, weapons fired, etc.

---

## 🗺️ Map Generation

The map follows Rogue's structure: a set of rooms connected by doors and corridors, each floor bounded by fixed borders the player cannot cross.

### Base Elements
| Element | Symbol |
|---|---|
| Wall | `|` / `_` |
| Floor | `.` |
| Door | `+` |
| Corridor | `#` |
| Pillar (obstacle) | `O` |
| Window (view into adjacent room, *bonus*) | `=` |

Base rules: every room has at least one door; every door connects to another room or a corridor; walls are impassable; corridors need not be straight.

### Procedural Generation
- Rooms vary in size and are placed randomly, each at least 4×4.
- Rooms are connected via doors/corridors (straight, winding, or branching), guaranteeing every room is reachable.
- Exactly one staircase per floor.
- Corridor visibility is capped at 5 tiles ahead unless a tile has already been seen.
- At least 6 rooms are visible on screen at any time; adjacent rooms become visible once entered at least once, otherwise they stay hidden.

### Special Elements
- **🕳️ Traps** — hidden in room floors; stepping on one triggers a battle-room transfer (in Phase 1, simply reduces health, since there's no battle room yet).
- **🪜 Staircases** — lead to the next floor, aligned with the equivalent tile on the floor below; going back up is a bonus feature.
- **🚪 Secret Doors** — hidden in dead-end rooms; discovered by standing next to the wall and attempting to move toward it.
- **🔒 Password Doors** — shown in red (locked) or green (unlocked); a code-generator button (`&`) produces a random 4-digit code valid for 30 seconds, displayed only for the most recently generated code per room. Opening requires standing next to the door and moving toward it, giving 3 attempts (yellow warning, then orange, then a lockout state on the third failure). A one-time **Ancient Key** (`△`, gold) can bypass a password door without a code — one per floor, with a 10% chance to break on use, and two broken keys can be combined into a new one. Some password doors use rotating or reversed codes, or require two separate codes from two buttons.

### Room Themes
- **💰 Treasure Room** — rare, trap-heavy, only on the last floor. Reaching it saves the player's score and ends the game.
- **🔮 Enchant Room** — reachable only via secret doors or staircases; no monsters, lots of spells/potions, but lingering drains health.
- **😱 Nightmare Room** *(bonus)* — limited 5×5 vision around the player; fake gold/food/items with no real effect.
- **🧱 Regular Room** — ~50% of rooms; may contain a small amount of gold, spells, ammo, traps, or any non-boss monster.

### Rendering
Each theme uses distinct colors/characters; treasure and rewards scale with room difficulty; theme-specific music is a bonus feature.

### Minimap
Pressing a key (e.g. `M`) reveals the entire floor (including unexplored areas); pressing it again returns to normal visibility (only explored rooms shown).

---

## 🚶 Player Movement

The hero moves in all 8 directions (up, down, left, right, and the 4 diagonals), using either the numpad or keyboard letters (e.g. the classic Rogue `hjklyubn` layout). Walking into a wall is blocked; walking into a corridor/room reveals it as it comes into view.

**Advanced movement:**
- Holding `f` + a direction moves continuously in that direction until hitting an object or wall.
- Holding `g` + a direction moves onto a tile containing an item *without* picking it up.
- `s` searches the tiles adjacent to the player's current tile for hidden traps or secret doors.
- `<` descends a staircase to the next floor; `>` returns to a previously explored floor (its explored state is preserved).

---

## 🍖 Food

Displayed with a dedicated icon and scattered randomly through rooms.
- Eating food restores health; going too long without eating gradually drains health.
- The player can carry at most 5 units of food.
- Food types: normal (base healing), premium, magic, and spoiled (the latter three fully implemented in Phase 2 — see below).
- Pressing `E` opens the food menu and shows a hunger bar; eating reduces hunger, and letting hunger run too high reduces health.

---

## 🪙 Gold

Found randomly on the floor as gold pouches (yellow/gold icon); walking onto one auto-collects it with a pickup message. Black gold is rarer and worth several times more than regular gold, shown with a distinct icon/color. Gold earned per run maps directly to that run's score.

---

## 🗡️ Weapons & Spells

### Weapons
The hero starts with a **Mace** as the default weapon. Other weapons spawn randomly on the floor and are added to the backpack on pickup; switching the active weapon is done manually (see [Combat](#️-combat-phase-2) for Phase 2 switching/firing mechanics). Suggested Unicode glyphs: Mace `U+2692`, Dagger `U+1F5E1`, Magic Wand `U+1FA84`, Normal Arrow `U+27B3`, Sword `U+2694` (any clear glyph is acceptable). Pressing `i` lists all collected weapons with their counts.

### Spells
Three spell/potion types exist: **Health**, **Speed**, and **Damage**, shown with distinct icons and collected from the floor into the backpack. A key press lists collected spells and their counts. Their actual gameplay effects were introduced in Phase 2 (see below).

---

## 👹 Monsters (Phase 2)

| Symbol | Name | HP to defeat | Behavior |
|---|---|---|---|
| D | Deamon | 5 | Weakest monster |
| F | Fire Breathing Monster | 10 | Destroyed only by weapon damage |
| G | Giant | 15 | Chases the hero up to 5 steps after an encounter |
| S | Snake | 20 | Chases the hero relentlessly for as long as it's alive, once spotted |
| U | Undeed | 30 | Strongest; chases the hero up to 5 steps if he flees from an adjacent tile |

Monster movement:
- Every monster moves one tile closer to the hero each turn — no complex pathfinding needed.
- Only monsters in the hero's current room move; other rooms' monsters stay idle until entered.
- Corridors never contain monsters.
- Some monsters give up and freeze after a few turns of chasing; others give up and wander randomly.

---

## ⚔️ Combat (Phase 2)

### Weapons in Combat
| Weapon | Damage | Range | Special |
|---|---|---|---|
| Mace (default) | 5 | Melee (all 8 adjacent tiles) | No throw; starting weapon; always available |
| Dagger | 12 | Throw up to 5 tiles | Falls to the ground after impact/travel; retrievable |
| Magic Wand | 15 | Throw up to 10 tiles | Disables the target monster's movement on hit |
| Normal Arrow | 5 | Throw up to 5 tiles | Simplest ranged weapon |
| Sword | 10 | Melee (all 8 adjacent tiles) | Unlimited uses once picked up once |

**Weapon inventory (`i`):** Lists collected weapons grouped into melee/ranged, each with ammo count, range, and power. Selecting a weapon equips it (stowing the current one first).

**Firing (`space`):**
- Melee weapons hit all 8 adjacent tiles at once.
- Ranged weapons prompt for a direction before firing.
- `a` repeats the last shot (same weapon, same direction) without re-prompting.
- Each shot consumes one unit of ammo; firing at 0 ammo shows an error.
- A fired projectile can: hit a monster and disappear, hit a wall and drop (retrievable), or hit max range and drop (retrievable).
- Picking up a dropped projectile adds only **+1** to the stockpile (not a full fresh pickup amount).

---

## 🧪 Potions (Phase 2)

Each potion lasts **10 time units / 10 moves** before its effect wears off:
- **Health** — doubles the hero's health regeneration rate.
- **Speed** — doubles movement speed (implemented as a jump or two moves per turn).
- **Damage** — doubles the damage of every weapon.

Potions are picked up from the floor into the backpack; a dedicated key opens a menu to view and use collected potions.

---

## ❤️ Health & Hunger
- All characters (hero and monsters) have HP that decreases from attacks.
- The hero's health regenerates over time, but only once enough time has passed since the last hit **and** the hunger bar is full.

### Food Types (full, Phase 2)
- **Normal** — restores base health.
- **Premium** — restores health + temporary power boost.
- **Magic** — restores health + temporary speed boost.
- **Spoiled** — damages health on consumption (visually identical to normal food until eaten).

Uneaten premium/magic food eventually degrades to normal food, and uneaten normal food eventually spoils.

---

## 💾 Save & Continue

The game can be paused and saved under a player-chosen name, and resumed later — including after fully closing and reopening the app — by loading the saved file. Phase 1 persists map exploration progress (which rooms/corridors have been discovered); no other state needed to be persisted at that stage.

---

## 🏆 Treasure Room & Game End

- **Phase 1:** the game ends after reaching floor 4 and its Treasure Room. Since monsters don't exist yet, there's no way to lose — reaching the room ends the run, and the score is calculated from collected gold and added to the leaderboard.
- **Phase 2:** the Treasure Room is fully implemented as a trap/monster-heavy final room.
  - ✅ **Win** — defeat every monster in the Treasure Room → win screen with final score; "continue game" is disabled afterward since the run is over.
  - ☠️ **Lose** — die anywhere before or inside the Treasure Room → lose screen with final score; "continue game" is disabled afterward.

---

## 🎮 Controls

| Key | Action |
|---|---|
| Arrow keys / `hjklyubn` / numpad | Move / choose direction (8-directional) |
| `f` + direction | Move continuously until hitting an obstacle |
| `g` + direction | Move onto an item's tile without picking it up |
| `s` | Search adjacent tiles for traps/secret doors |
| `<` / `>` | Go down / up a staircase |
| `E` | Open food menu |
| `i` | Open weapon inventory |
| `w` | Unequip current weapon (store it in the backpack) |
| `space` | Attack / fire current weapon |
| `a` | Repeat last shot |
| `M` | Toggle full-map reveal (minimap) |

---

## 🚀 Build & Run

> **Build status** — GCC 14 reported four incompatible-pointer errors on this revision. The command below shows the intended build, but it currently stops before producing an executable on that compiler.
>
> - [scoreboard.h](scoreboard.h#L99) passes a file stream to ncurses window functions at lines 99, 192 and 197.
> - [signup2.h](signup2.h#L232) passes a 100-column array to a function expecting 50 columns.
>
> These source issues are still open.

The entry point is [menu.c](menu.c). It includes the menus and game code through local headers. Use a UTF-8 terminal with sound support. On Debian or Ubuntu, install the development packages first.

```bash
sudo apt install build-essential pkg-config libncurses-dev libsdl2-dev libsdl2-mixer-dev
```

Build from the repository root so the program can resolve its relative asset paths at runtime.

```bash
cc -std=gnu11 menu.c -o game $(pkg-config --cflags --libs ncursesw sdl2 SDL2_mixer) -lm && ./game
```

If a header is missing, run `pkg-config --modversion ncursesw sdl2 SDL2_mixer` to check all three dependencies. Use guest mode for a quick local trial. Avoid entering real credentials or committing local save data.
