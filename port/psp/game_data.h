// The tables, strings and variables of the game. The program has only their names and places; the contents come from the player's own
// executable every time it starts.
#ifndef PORT_GAME_DATA_H
#define PORT_GAME_DATA_H

#include "../language.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Where the executable lies in the data folder
#define GAME_DATA_PATH "PSP_GAME/SYSDIR/EBOOT.BIN"

// Where everything lies that is different in a translation. Their executables have everything in the same places.
#define ENGLISH_FOLDER "english"
#define CHINESE_FOLDER "chinese"
#define TRANSLATED_EXECUTABLE "EBOOT.BIN"

typedef struct PointedFunction {
    uint32_t address;
    void (*function)(void);
} PointedFunction;

typedef enum GameDataKind {
    GAME_DATA_UNKNOWN,
    GAME_DATA_ENCRYPTED,
    // Another version, or changed
    GAME_DATA_OTHER,
    GAME_DATA_GOOD,
    GAME_DATA_ENGLISH,
    GAME_DATA_CHINESE
} GameDataKind;

// Looks at a whole executable.
GameDataKind GameData_Check(const uint8_t *file, int size);
// Has to come before the first line of the game's code. Returns 0 when the file is missing or damaged.
int GameData_Load(Language language);
// The folder of a translation in the data folder, or 0 for the original
const char *GameData_GetFolder(Language language);
// Whether the player installed this language, and how many there are. Only once the game is loaded.
int GameData_HasLanguage(Language language);
int GameData_CountLanguages(void);
// Where something is that the PSP has at this address
uint8_t *GameData_GetPlace(uint32_t address);

#ifdef __cplusplus
}
#endif

#endif
