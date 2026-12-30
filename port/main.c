#include "platform/platform.h"
#include "psp/kernel.h"

#include <string.h>

int Game_Main(int argc, void *argv);

// The values the game's own start-up code uses.
#define MAIN_PRIORITY 0x20
#define MAIN_STACK 0x40000

int Port_Main(int argc, char **argv)
{
    const char *disc = "game.iso";
    int i;
    // First of all, before graphics drivers settle in the places the game needs.
    Kernel_InitMemory();
    if (!Platform_Init(argc, argv))
        return 1;
    for (i = 1; i + 1 < argc; i++) {
        if (!strcmp(argv[i], "--disc"))
            disc = argv[i + 1];
    }
    // A disc image dropped on the program arrives as its only argument.
    if (argc == 2)
        disc = argv[1];
    if (!Disc_Open(disc))
        Platform_Fatal("No disc image. Start with --disc and the path of your own copy of the game.");
    Kernel_Run(Game_Main, MAIN_PRIORITY, MAIN_STACK);
    Kernel_LogThreads();
    Ge_LogTotals();
    Platform_Shutdown();
    return 0;
}
