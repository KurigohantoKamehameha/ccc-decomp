#include "install/install.h"
#include "language.h"
#include "modding/unpack.h"
#include "platform/platform.h"
#include "psp/game_data.h"
#include "psp/hardware.h"
#include "psp/kernel.h"
#include "psp/mods.h"
#include "psp/pack.h"
#include "settings.h"

#include <stdio.h>
#include <string.h>

int Game_Main(int argc, void *argv);

// The values the game's own start-up code uses.
#define MAIN_PRIORITY 0x20
#define MAIN_STACK 0x40000

static void Unpack(int kind)
{
    const char *problem = Unpack_Run((UnpackKind)kind);
    if (problem) {
        Platform_Log(problem);
        Platform_Tell(problem);
    }
}

static void AskForModding(void)
{
    const int answer = Platform_Ask("Files for making mods: the program can write the game's pictures (PNG), music and voices (WAV) as ZIP files into "
                                    "the folder \"modding\". They are not needed for playing. Pictures and music take 1.3 GB, voices 7 GB.",
        "Back", "Pictures and music", "Voices");
    if (answer == 1) {
        Unpack(UNPACK_PICTURES);
        Unpack(UNPACK_MUSIC);
    } else if (answer == 2) {
        Unpack(UNPACK_VOICES);
    }
}

static void AskForPack(void)
{
    char chosen[1024];
    const char *problem;
    if (!Platform_AskForFile(0, PLATFORM_FILE_PACK, chosen, sizeof(chosen)))
        return;
    problem = Install_Run(chosen);
    if (problem)
        Platform_Tell(problem);
}

// Only after the first installation. Later a pack can be dropped on the program.
static void AskForExtras(void)
{
    int answer;
    do {
        answer = Platform_Ask("The game is installed. Do you have an HD texture pack for it, made for PPSSPP (.zip)? It is optional, and you can "
                              "also add one later by dropping it on the program.",
            "Play", "Choose file...", "Advanced...");
        if (answer == 2)
            AskForModding();
    } while (answer == 2);
    if (answer == 1)
        AskForPack();
}

// Asks until the data is there. A file given at the start is always installed, so that a disc image can be replaced by another.
static int Install(const char *path)
{
    char chosen[1024];
    char text[768];
    const char *problem = 0;
    const int isFirst = Install_GetState() != INSTALL_COMPLETE;
    InstallState state;
    while ((state = Install_GetState()) != INSTALL_COMPLETE || path) {
        if (!path) {
            snprintf(text, sizeof(text), "%s%s%s", problem ? problem : "", problem ? "\n\n" : "", state == INSTALL_NEEDS_IMAGE ?
                "The game's data is not installed yet. Please choose your own disc image (.iso) of Fate/Extra CCC, Japanese or with the "
                "English patch (version 1.0). About 1 GB is "
                "copied into the data folder next to the program. After that the image is not needed any more." :
                "One file is still missing: the decrypted executable of the game. On your disc image it is encrypted. Please choose "
                "your own decrypted EBOOT.BIN of the Japanese disc. PPSSPP can write it (Settings, Tools, Developer tools: Dump decrypted "
                "EBOOT.BIN on game boot). It is only needed once.");
            if (!Platform_AskForFile(
                    text, state == INSTALL_NEEDS_IMAGE ? PLATFORM_FILE_IMAGE : PLATFORM_FILE_EXECUTABLE, chosen, sizeof(chosen)))
                return 0;
            path = chosen;
        }
        problem = Install_Run(path);
        if (problem)
            Platform_Log(problem);
        // Otherwise the next question tells it.
        if (problem && Install_GetState() == INSTALL_COMPLETE)
            Platform_Tell(problem);
        path = 0;
    }
    if (isFirst)
        AskForExtras();
    return 1;
}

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
    answer = Platform_Ask("お使いのモニターは１６：９ではありません。画面全体に表示しますか？\n１６：９がおすすめです。後から「PC SETTINGS」で変更できます。\n\n"
                          "Your monitor is not 16:9, the shape this game was made for. Do you want to fill the whole screen?\n"
                          "16:9 is recommended. You can change this later in the PC Settings.",
        "16:9", "全画面 / Fill", 0);
    if (answer < 0)
        return;
    if (answer)
        Settings_Set(SETTING_SHAPE, SHAPE_AUTOMATIC);
    Settings_Set(SETTING_WAS_ASKED, 1);
    Settings_Save();
}

// Both languages belong to the same program, and only one is there when only one disc image was installed.
static int LoadGame(void)
{
    static const GameDataKind kinds[LANGUAGE_COUNT] = {GAME_DATA_GOOD, GAME_DATA_ENGLISH};
    Language language = Settings_Get(SETTING_LANGUAGE);
    if (!GameData_Load(kinds[language])) {
        language = language == LANGUAGE_ENGLISH ? LANGUAGE_JAPANESE : LANGUAGE_ENGLISH;
        if (!GameData_Load(kinds[language]))
            return 0;
        Settings_Override(SETTING_LANGUAGE, language);
    }
    Language_Set(language);
    return 1;
}

int Port_Main(int argc, char **argv)
{
    const GraphicsDevice *graphics;
    GraphicsOptions options = {1, 0};
    const char *image = 0;
    const char *pack = 0;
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
        else if (!strcmp(argv[i], "--textures"))
            pack = argv[i + 1];
        else if (!strcmp(argv[i], "--unpack"))
            unpacked = Unpack_FindKind(argv[i + 1]);
        else if (!strcmp(argv[i], "--language"))
            Settings_Override(SETTING_LANGUAGE, !strcmp(argv[i + 1], "english"));
    }
    // A disc image dropped on the program arrives as its only argument.
    if (argc == 2)
        image = argv[1];
    if (!Install(image)) {
        Platform_Shutdown();
        return 1;
    }
    if (unpacked >= 0) {
        Unpack(unpacked);
        Platform_Shutdown();
        return 0;
    }
    if (!LoadGame())
        Platform_Fatal("the game's executable in the data folder is damaged. To replace it, drop your decrypted EBOOT.BIN on the program.");
    Mods_Start(Language_Get() == LANGUAGE_ENGLISH ? ENGLISH_FOLDER : 0);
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
