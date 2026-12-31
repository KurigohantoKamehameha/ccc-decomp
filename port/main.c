#include "install/install.h"
#include "platform/platform.h"
#include "psp/hardware.h"
#include "psp/kernel.h"
#include "psp/pack.h"
#include "settings.h"

#include <stdio.h>
#include <string.h>

int Game_Main(int argc, void *argv);

// The values the game's own start-up code uses.
#define MAIN_PRIORITY 0x20
#define MAIN_STACK 0x40000

// Asks until the data is there. An image given at the start is always installed, so that one can be replaced by another.
static int Install(const char *image)
{
    char chosen[1024];
    char text[512];
    const char *problem = 0;
    while (image || !Install_IsComplete()) {
        if (!image) {
            snprintf(text, sizeof(text),
                "%s%sThe game's data is not installed yet. Please choose your own disc image (.iso) of Fate/Extra CCC. About 1 GB is "
                "copied into the data folder next to the program. After that the image is not needed any more.",
                problem ? problem : "", problem ? "\n\n" : "");
            if (!Platform_AskForFile(text, chosen, sizeof(chosen)))
                return 0;
            image = chosen;
        }
        problem = Install_Run(image);
        if (problem)
            Platform_Log(problem);
        image = 0;
    }
    return 1;
}

// The original shape is the best one, but whoever has another monitor should know that there is a choice.
static void AskForShape(void)
{
    int width, height, answer;
    if (Settings_Get(SETTING_WAS_ASKED) || !Platform_GetMonitorSize(&width, &height))
        return;
    // Some monitors that are sold as 16:9 miss it by a few points.
    if (width * 9 > height * 16 - height / 4 && width * 9 < height * 16 + height / 4)
        return;
    answer = Platform_Ask("お使いのモニターは１６：９ではありません。画面全体に表示しますか？\n１６：９がおすすめです。後から「PC SETTINGS」で変更できます。\n\n"
                          "Your monitor is not 16:9, the shape this game was made for. Do you want to fill the whole screen?\n"
                          "16:9 is recommended. You can change this later in the PC Settings.",
        "16:9", "全画面 / Fill");
    if (answer < 0)
        return;
    if (answer)
        Settings_Set(SETTING_SHAPE, SHAPE_AUTOMATIC);
    Settings_Set(SETTING_WAS_ASKED, 1);
    Settings_Save();
}

int Port_Main(int argc, char **argv)
{
    const GraphicsDevice *graphics;
    GraphicsOptions options = {1, 0};
    const char *image = 0;
    const char *pack = 0;
    int i;
    // First of all, before graphics drivers settle in the places the game needs.
    Kernel_InitMemory();
    Settings_Load();
    if (!Platform_Init(argc, argv))
        return 1;
    for (i = 1; i + 1 < argc; i++) {
        if (!strcmp(argv[i], "--install"))
            image = argv[i + 1];
        else if (!strcmp(argv[i], "--textures"))
            pack = argv[i + 1];
    }
    // A disc image dropped on the program arrives as its only argument.
    if (argc == 2)
        image = argv[1];
    if (!Install(image)) {
        Platform_Shutdown();
        return 1;
    }
    AskForShape();
    graphics = Platform_GetGraphics(&options);
    if (Hardware_Start(graphics, &options) && (pack || Settings_Get(SETTING_TEXTURE_PACK)) && !Pack_Open(pack) && pack)
        Platform_Log("the texture pack cannot be used");
    Kernel_Run(Game_Main, MAIN_PRIORITY, MAIN_STACK);
    Kernel_LogThreads();
    Ge_LogTotals();
    Platform_Shutdown();
    return 0;
}
