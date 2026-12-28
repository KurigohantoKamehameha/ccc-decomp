#ifndef GAME_UTILITY_STATUS_H
#define GAME_UTILITY_STATUS_H

// What the PSP's sceUtility*GetStatus functions return
enum UtilityStatus {
    UTILITY_NONE = 0,
    UTILITY_STARTING = 1,
    UTILITY_RUNNING = 2,
    UTILITY_QUIT = 3,
    UTILITY_FINISHED = 4
};

#endif
