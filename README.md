# NOT_MARIO

## Build

Requirements: Windows, Visual Studio 2022+ (Desktop development with C++), PowerShell, internet on the first build.

1. Clone the repository.
2. Open the `.sln` in Visual Studio.
3. Select Debug or Release (x64) and click **Build**.

SFML is downloaded automatically on the first build, so no manual setup is needed.
See [docs/setup.md](docs/setup.md) for configuration options and troubleshooting.

## Where tickets are stored

All tickets are stored in the repository **<https://github.com/DmitryV13/NMT>**:

- `tickets/`: one `.md` file per ticket, named by its ID. Each file holds the description, logs and a screenshot.
- `images/`: screenshots used in the tickets.

## Naming convention

| Entity | Style | Example |
|---|---|---|
| Structs | PascalCase | `PlayerStats` |
| Classes | PascalCase | `GameWorld` |
| Headers | PascalCase | `GameWorld.h` |
| Enums | PascalCase | `GameState` |
| Enum values | PascalCase | `MainMenu`, `Playing` |
| Methods | camelCase | `updatePosition()` |
| Static class variables | camelCase | `instanceCount` |
| Class fields | camelCase or `m_` + camelCase | `health`, `m_health` |
| Method parameters | camelCase, or `p_` + camelCase if a field with the same name exists | `speed`, `p_health` |

### Details

- **PascalCase**: every word starts with a capital letter, no separators (`GameWorld`).
- **camelCase**: the first word is lowercase, each following word starts with a capital letter (`updatePosition`).
- **Class fields**: the `m_` prefix is optional, but try to use one style consistently within a class.
- **Parameters**: the `p_` prefix is used only to avoid a name clash with a class field.

### Examples

```cpp
// GameWorld.h
enum class GameState {
    MainMenu,
    Playing,
    GameOver
};

class GameWorld {
public:
    void setHealth(int p_health);   // p_ because a field named "health" exists
    void setSpeed(float speed);     // no clash, so no prefix needed

private:
    int m_health;
    float m_speed;
    static int instanceCount;
};
```