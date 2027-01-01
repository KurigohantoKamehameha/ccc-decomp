#include "dialog/update_notice.h"
#include "install/english_patch.h"
#include "install/install.h"
#include "language.h"
#include "machine.h"
#include "modding/game_icon.h"
#include "modding/unpack.h"
#include "platform/platform.h"
#include "psp/game_data.h"
#include "psp/hardware.h"
#include "psp/kernel.h"
#include "psp/mods.h"
#include "psp/pack.h"
#include "settings.h"
#include "setup/setup.h"

#include <stdlib.h>
#include <string.h>

int Game_Main(int argc, void *argv);

// The values the game's own start-up code uses.
#define MAIN_PRIORITY 0x20
#define MAIN_STACK 0x40000

// The original shape is the best one, but whoever has another monitor should know that there is a choice.
static void AskForShape(void)
{
    int width, height, answer;
    if (Settings_Get(SETTING_WAS_ASKED) || !Platform_GetMonitorSize(&width, &height))
        return;
    if (Platform_IsHandheld()) {
        Settings_Set(SETTING_WINDOW, WINDOW_BORDERLESS);
        Settings_Set(SETTING_SHAPE, SHAPE_AUTOMATIC);
        Settings_Set(SETTING_WAS_ASKED, 1);
        Settings_Save();
        return;
    }
    // Some monitors that are sold as 16:9 miss it by a few points.
    if (width * 9 > height * 16 - height / 4 && width * 9 < height * 16 + height / 4)
        return;
    answer = Setup_Ask("Your monitor", MACHINE_TEXT("Your monitor is not 16:9, the shape this game was made for. Do you want to fill the whole screen? 16:9 is "
                                       "recommended. You can change this later in the PC SETTINGS.",
                            "Your monitor is not 16:9, the shape this game was made for. Do you want to fill the whole screen? 16:9 is "
                            "recommended. You can change this later in the MAC SETTINGS."),
        "16:9", "Fill the screen");
    if (answer < 0)
        return;
    if (answer)
        Settings_Set(SETTING_SHAPE, SHAPE_AUTOMATIC);
    Settings_Set(SETTING_WAS_ASKED, 1);
    Settings_Save();
}

// All languages belong to the same program, and only one is there when only one disc image was installed.
static int LoadGame(void)
{
    const int wanted = Settings_Get(SETTING_LANGUAGE);
    int i;
    for (i = 0; i < LANGUAGE_COUNT; i++) {
        const int language = (wanted + i) % LANGUAGE_COUNT;
        if (!GameData_Load((Language)language))
            continue;
        if (i)
            Settings_Override(SETTING_LANGUAGE, language);
        Language_Set((Language)language);
        return 1;
    }
    return 0;
}

static void UseGameIcon(void)
{
    uint32_t *icon = GameIcon_Load();
    if (icon)
        Platform_SetIcon(icon, GAME_ICON_SIZE);
    free(icon);
}

static void Report(const char *problem)
{
    if (problem)
        Platform_Log(problem);
}

static int ReadPatchOptions(const char *text)
{
    return (strstr(text, "maestro") ? PATCH_MAESTRO : 0) | (strstr(text, "meltryllis") ? PATCH_MELTRYLLIS : 0) |
           (strstr(text, "small-ruby") ? PATCH_SMALL_RUBY : 0);
}

static Language FindLanguage(const char *name)
{
    int i;
    for (i = 0; i < LANGUAGE_COUNT; i++) {
        const char *folder = GameData_GetFolder((Language)i);
        if (folder && !strcmp(name, folder))
            return (Language)i;
    }
    return LANGUAGE_JAPANESE;
}

int Port_Main(int argc, char **argv)
{
    static char dropped[1024];
    const GraphicsDevice *graphics;
    GraphicsOptions options = {1, 0};
    const char *image = 0;
    const char *pack = 0;
    const char *patch = 0;
    int patchOptions = 0;
    int unpacked = -1;
    int i;
    // First of all, before graphics drivers settle in the places the game needs.
    Kernel_InitMemory();
    Settings_Load();
    if (!Platform_Init(argc, argv))
        return 1;
    for (i = 1; i + 1 < argc; i++) {
        if (!strcmp(argv[i], "--install"))
            image = argv[i + 1];
        else if (!strcmp(argv[i], "--english"))
            patch = argv[i + 1];
        else if (!strcmp(argv[i], "--english-options"))
            patchOptions = ReadPatchOptions(argv[i + 1]);
        else if (!strcmp(argv[i], "--textures"))
            pack = argv[i + 1];
        else if (!strcmp(argv[i], "--unpack"))
            unpacked = Unpack_FindKind(argv[i + 1]);
        else if (!strcmp(argv[i], "--language"))
            Settings_Override(SETTING_LANGUAGE, FindLanguage(argv[i + 1]));
    }
    if (image)
        Report(Install_Run(image));
    if (patch)
        Report(Install_AddPatch(patch, patchOptions));
    // A file dropped on the program arrives as its only argument, or as an event.
    if (!Setup_Run(argc == 2 ? argv[1] : Platform_TakeDropped(dropped, sizeof(dropped)) ? dropped : 0)) {
        Platform_Shutdown();
        return 1;
    }
    if (unpacked >= 0) {
        Report(Unpack_Run((UnpackKind)unpacked));
        Platform_Shutdown();
        return 0;
    }
    if (!LoadGame())
        Platform_Fatal("the game's executable in the data folder is damaged. To replace it, drop your decrypted EBOOT.BIN on the program.");
    Mods_Start(GameData_GetFolder(Language_Get()));
    UseGameIcon();
    AskForShape();
    UpdateNotice_Start();
    graphics = Platform_GetGraphics(&options);
    if (Hardware_Start(graphics, &options) && (pack || Settings_Get(SETTING_TEXTURE_PACK)) && !Pack_Open(pack) && pack)
        Platform_Log("the texture pack cannot be used");
    Kernel_Run(Game_Main, MAIN_PRIORITY, MAIN_STACK);
    Kernel_LogThreads();
    Ge_LogTotals();
    Platform_Shutdown();
    return 0;
}
