// The tables, strings and variables of the game. The program has only their names and places; the contents come from the player's own
// executable every time it starts.
#ifndef PORT_GAME_DATA_H
#define PORT_GAME_DATA_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Where the executable lies in the data folder
#define GAME_DATA_PATH "PSP_GAME/SYSDIR/EBOOT.BIN"

typedef struct PointedFunction {
    uint32_t address;
    void (*function)(void);
} PointedFunction;

typedef enum GameDataKind {
    GAME_DATA_UNKNOWN,
    GAME_DATA_ENCRYPTED,
    // Another version, or changed, for example by the English patch
    GAME_DATA_OTHER,
    GAME_DATA_GOOD
} GameDataKind;

// Looks at a whole executable.
GameDataKind GameData_Check(const uint8_t *file, int size);
// Has to come before the first line of the game's code. Returns 0 when the file is missing or damaged.
int GameData_Load(void);

#ifdef __cplusplus
}
#endif

#endif
