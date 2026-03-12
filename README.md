# Task 2 — Design Pattern: Core Loop

## Game Concept: Wave Defense

A simple wave-based defense game. Each round, the player allocates defense points before an enemy wave attacks. Damage is calculated, HP is updated, and the game checks if the player survived. Waves escalate in difficulty. The game ends when the player's HP reaches zero.

---

## Step 1 — Core Loop

1. Player allocates defense points
2. Enemy wave attacks (damage is computed based on wave size and enemy strength)
3. Damage is applied to player HP (reduced by allocated defense)
4. Game state updates (HP recorded, wave counter advances)
5. Win/lose condition is checked
6. Repeat with the next wave

---

## Step 2 — Invariant Identification

### Which steps must NEVER change order?

The following sequence is invariant and must always execute in this exact order:

1. **Player allocates defense**: must happen before the wave attacks
2. **Wave attacks and damage is computed**: must happen after defense is set
3. **HP is updated**: must happen after damage is computed
4. **Win/lose check**: must happen after HP is updated

### Which components must always exist?

| Component | Role |
|---|---|
| `Player` | Holds HP and defense state |
| `Wave` | Represents the incoming threat each round |
| `WaveResolver` | Computes damage and evaluates survival |
| `GameSession` | Controls phase order and loop execution |

Without any of these, the loop cannot function.

### What would break if the order changes?

- If **win/lose check runs before HP update**: the game checks a stale HP value and may never detect player death, causing an infinite loop.
- If **wave attacks before player allocates defense**: the defense allocation has no effect, the player always takes full damage regardless of their action.
- If **HP update is skipped**: the game state becomes inconsistent, the player appears alive indefinitely no matter how much damage they take.

These four phases define the structural rhythm of the game. They are the invariant core.

---

## Step 3 — Mutable Elements

The following elements can change freely without affecting the loop structure:

| Mutable Element | Location | Why It's Mutable |
|---|---|---|
| **Damage formula** | `WaveResolver::ComputeTotalDamage()` | Currently `enemyCount * enemyDamage`. Could add multipliers, critical hits, or armor penetration. The phase order does not change. |
| **Wave scaling** | `Wave::Wave()` | Enemy count and damage currently scale linearly with wave number. Could switch to exponential or curve-based scaling. Still happens inside the same phase. |
| **Defense allocation logic** | `GameSession::PlayerAllocateDefense()` | Currently allocates max defense automatically (placeholder). Could become a player input, a strategic choice, or an AI decision. Phase order unaffected. |
| **Win/lose condition** | `WaveResolver::PlayerSurvives()` | Currently checks HP > 0. Could add time limits, score thresholds, or wave completion goals. Still evaluated in the same phase. |

These are mutable because they change **numeric behavior or decision logic**, not the **structural sequence** of the loop.

---

## Step 4 — C++ Core Loop Skeleton

### File Structure

```
Task2/
├── main.cpp
├── Player.h / Player.cpp
├── Wave.h / Wave.cpp
├── WaveResolver.h / WaveResolver.cpp
├── GameSession.h / GameSession.cpp
└── README.md
```

### Core Loop in `GameSession`

```cpp
void GameSession::StartGame() {
    while (!IsGameOver()) {
        PlayerAllocateDefense();     // Phase 1: Player acts
        WaveAttacks(currentWave_);   // Phase 2 + 3 + 4: Attack, Update, Check
        currentWave_++;
    }
}
```

The invariant phase order is encoded directly inside `StartGame()`. It cannot be accidentally reordered without explicitly modifying this method.

### Architectural Discipline

- `GameSession` controls **phase order only**, it does not compute damage or hold game rules
- `WaveResolver` owns **all damage and survival logic**, changing the formula means changing only this class
- `Wave` owns **enemy parameters**, scaling behavior is isolated here
- `Player` owns **HP and defense state**, no other class modifies HP directly
- `main.cpp` only creates a `GameSession` and calls `StartGame()`, it holds no logic

---

## Reflection

### 1. What is the invariant structure of your game?

The invariant is the turn sequence: **Allocate → Attack → Update → Check → Repeat**.

This order exists because each phase depends on the result of the previous one. The player must set their defense before the wave strikes, damage must be computed before HP is updated, and HP must be updated before survival is evaluated. Reordering any of these steps produces logically incorrect or broken behavior. The structure is not a convention, it is a dependency chain. That is what makes it invariant.

### 2. What parts are mutable?

The mutable parts are everything that changes **values or decisions** without changing **sequence**. This includes the damage formula inside `WaveResolver`, the wave scaling parameters inside `Wave`, the defense allocation strategy inside `GameSession::PlayerAllocateDefense()`, and the win condition logic inside `WaveResolver::PlayerSurvives()`. These can all be modified, replaced, or extended without touching the loop structure in `StartGame()`.

### 3. If you wanted to add a new feature, which class would change?

- Add **critical hit chance** → modify `WaveResolver::ComputeTotalDamage()`
- Add **player input for defense** → modify `GameSession::PlayerAllocateDefense()`
- Add **boss waves** → extend `Wave` or create a `BossWave` subclass
- Add **score tracking** → add a `ScoreTracker` class, called inside `CheckOutcome()`

In every case, `StartGame()` and the phase order remain untouched.

### 4. If you changed the loop order, what would break?

If the **win/lose check ran before HP update**, the game would never detect death, the player's HP would be stale at the time of checking, so the loop would never terminate even at 0 or negative HP.

If the **wave attacked before defense was allocated**, the player's defense value would always be zero at the time damage is computed, making the entire defense mechanic meaningless.

If the **HP update was skipped entirely**, the game state would be permanently inconsistent. The player would absorb infinite waves without consequence, and the game would never end.

The invariant loop is not rigid for stylistic reasons. It is rigid because the phases are causally dependent on one another. Architecture protects that causality.
