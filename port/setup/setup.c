#include "setup.h"

#include "../dialog/report.h"
#include "../install/english_patch.h"
#include "../install/install.h"
#include "../language.h"
#include "../machine.h"
#include "../modding/unpack.h"
#include "../platform/buttons.h"
#include "../platform/platform.h"
#include "../settings.h"
#include "painter.h"
#include "texts.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define BACKGROUND 0xFF0A1416
#define PANEL 0xE0101F22
#define GRID 0x1C3FE0C8
#define ACCENT 0xFF3FE0C8
#define DARK 0xFF0A2A28
#define WHITE 0xFFF0F6F4
#define GREY 0xFF8FA8A5
#define FAINT 0x503FE0C8
#define WARNING 0xFFFFB060

#define LEFT 30.0f
#define WIDE 420.0f
#define ROW_HEIGHT 22.0f
#define ROW_STEP 27.0f
#define TITLE_TOP 56.0f
#define TEXT_TOP 73.0f
#define TEXT_SIZE 8.5f
#define TEXT_STEP 12.0f
#define BUTTON_TOP 238.0f
#define BUTTON_WIDTH 96.0f
#define REPORT_WIDTH 150.0f
#define PROBLEM_TOP 220.0f
#define GRID_STEP 16
// The three languages of the first page
#define BIG_SIZE 36.0f
#define BIG_TOP 48
#define BIG_HEIGHT 60
#define BIG_STEP 68
#define BIG_BASE 43
#define FRAME_TIME 16000
#define SHOW_AGAIN 20
#define PROGRESS_TIME 33000
#define MOST_ITEMS 16
#define PATCH_SITE "iwakuraproductions.wordpress.com"
#define PATCH_PAGE "https://" PATCH_SITE "/2023/12/08/fate-extra-ccc-english-patch-released/"
#define MOST_PATH 1024
// Two directions count as the same way when the second is this much smaller.
#define SIDEWAYS 2.5f

#define NOT_HERE "This file does not belong here."
#define NO_REPORT "The report could not be written."

typedef enum Page { PAGE_LANGUAGE, PAGE_DISC, PAGE_LANGUAGES, PAGE_EXTRAS, PAGE_ADVANCED, PAGE_READY, PAGE_CLOSED } Page;

typedef struct Item {
    float x, y, width, height;
} Item;

// What the player chose so far. A path is empty when there is none, and again when its file is installed.
static struct {
    InstallFile imageKind;
    char image[MOST_PATH];
    char executable[MOST_PATH];
    char patch[MOST_PATH];
    char chinese[MOST_PATH];
    char textures[MOST_PATH];
    int options;
    int wantsShortcut;
    int wantsNews;
    int wantsPictures;
    int wantsVoices;
} s_Choice;

static Page s_Page;
static const char *s_Problem;
// Whether the disc page comes before, or the game was installed already when the program started
static int s_IsNew;

// Everything on the page that can be chosen, in the order it is drawn. The one with the focus is found by its number.
static Item s_Items[MOST_ITEMS];
// None has it when that is -1.
static int s_ItemCount, s_Focus;
static uint32_t s_LastButtons;
static float s_PointerX, s_PointerY;
static int s_WasPointerPressed, s_HasPointerMoved;
// 1 for the player's choice in this picture, 2 for a click, which only counts where the pointer is
static int s_Chosen;
static int s_FramesToDraw, s_FramesShown;
static int s_LastWidth, s_LastHeight;

static int IsInside(const Item *item)
{
    return s_PointerX >= item->x && s_PointerX < item->x + item->width && s_PointerY >= item->y && s_PointerY < item->y + item->height;
}

// The next item in a direction, the closest one first.
static void MoveFocus(int x, int y)
{
    const Item *from = &s_Items[s_Focus < 0 ? 0 : s_Focus];
    float best = 0;
    int next = -1, i;
    if (s_Focus < 0 || s_Focus >= s_ItemCount) {
        s_Focus = 0;
        return;
    }
    for (i = 0; i < s_ItemCount; i++) {
        const Item *to = &s_Items[i];
        const float wayX = to->x + to->width / 2 - from->x - from->width / 2, wayY = to->y + to->height / 2 - from->y - from->height / 2;
        const float ahead = wayX * x + wayY * y, aside = x ? fabsf(wayY) : fabsf(wayX);
        const float distance = ahead + aside / SIDEWAYS;
        if (ahead < 1 || (x && aside > ahead) || (next >= 0 && distance >= best))
            continue;
        best = distance;
        next = i;
    }
    if (next >= 0)
        s_Focus = next;
}

static int IsBack(uint32_t pressed)
{
    return pressed & PAD_TRIANGLE || (pressed & PAD_CROSS && Platform_GetDevice() == PLATFORM_DEVICE_KEYBOARD);
}

static uint32_t ReadButtons(void)
{
    PlatformPad pad;
    PlatformPointer pointer;
    uint32_t pressed;
    int isClick;
    Platform_ReadPad(&pad);
    Platform_GetPointer(&pointer);
    if (pad.stickY < 64)
        pad.buttons |= PAD_UP;
    if (pad.stickY > 192)
        pad.buttons |= PAD_DOWN;
    if (pad.stickX < 64)
        pad.buttons |= PAD_LEFT;
    if (pad.stickX > 192)
        pad.buttons |= PAD_RIGHT;
    pressed = pad.buttons & ~s_LastButtons;
    s_LastButtons = pad.buttons;
    s_HasPointerMoved = pointer.isThere && (pointer.x != s_PointerX || pointer.y != s_PointerY);
    if (pointer.isThere) {
        s_PointerX = pointer.x;
        s_PointerY = pointer.y;
    }
    isClick = pointer.isThere && pointer.isPressed && !s_WasPointerPressed;
    // The left button of the mouse is one of the pad too.
    if (pointer.isPressed || s_WasPointerPressed)
        pressed &= ~PAD_CIRCLE;
    s_WasPointerPressed = pointer.isPressed;
    s_Chosen = isClick ? 2 : 0;
    if (pressed & (PAD_CIRCLE | PAD_START) || (pressed & PAD_CROSS && !IsBack(pressed)))
        s_Chosen = 1;
    if (pressed || isClick || s_HasPointerMoved)
        s_FramesToDraw = 2;
    return pressed;
}

// Returns whether the player chose this item. The focus follows the pointer when that moves.
static int AddItem(float x, float y, float width, float height, int *hasFocus)
{
    const int index = s_ItemCount;
    Item *item = &s_Items[index];
    *item = (Item){x, y, width, height};
    s_ItemCount++;
    if ((s_HasPointerMoved || s_Chosen == 2) && IsInside(item))
        s_Focus = index;
    *hasFocus = s_Focus == index;
    if (!*hasFocus || !s_Chosen || (s_Chosen == 2 && !IsInside(item)))
        return 0;
    s_Chosen = 0;
    s_FramesToDraw = 2;
    return 1;
}

static PainterFont GetTextFont(void)
{
    return Language_Get() == LANGUAGE_CHINESE ? FONT_CHINESE : FONT_TEXT;
}

static PainterFont GetTitleFont(void)
{
    return Language_Get() == LANGUAGE_ENGLISH ? FONT_TITLE : GetTextFont();
}

static void DrawCentered(PainterFont font, float size, float x, float y, uint32_t color, const char *text)
{
    Painter_DrawText(font, size, x - Painter_GetTextWidth(font, size, text) / 2, y, color, text);
}

static int AddButton(float x, float y, float width, const char *text)
{
    int hasFocus;
    const int isChosen = AddItem(x, y, width, ROW_HEIGHT, &hasFocus);
    Painter_FillBox(x, y, width, ROW_HEIGHT, 3, hasFocus ? ACCENT : PANEL);
    if (!hasFocus)
        Painter_DrawFrame(x, y, width, ROW_HEIGHT, 3, 0.7f, ACCENT);
    DrawCentered(GetTitleFont(), 9.5f, x + width / 2, y + 14.4f, hasFocus ? DARK : ACCENT, Texts_Get(text));
    return isChosen;
}

static int AddRow(float y, const char *label, const char *value, int isGood)
{
    int hasFocus;
    const int isChosen = AddItem(LEFT, y, WIDE, ROW_HEIGHT, &hasFocus);
    const char *shown = Texts_Get(value);
    const float width = Painter_GetTextWidth(GetTextFont(), 9.5f, shown);
    Painter_FillBox(LEFT, y, WIDE, ROW_HEIGHT, 3, PANEL);
    Painter_DrawFrame(LEFT, y, WIDE, ROW_HEIGHT, 3, hasFocus ? 1.4f : 0.6f, hasFocus ? ACCENT : FAINT);
    if (hasFocus)
        Painter_FillBox(LEFT, y + 4, 3, ROW_HEIGHT - 8, 1.5f, ACCENT);
    Painter_DrawText(GetTextFont(), 9.5f, LEFT + 12, y + 14.4f, WHITE, Texts_Get(label));
    Painter_DrawText(GetTextFont(), 9.5f, LEFT + WIDE - 12 - width, y + 14.4f, isGood ? ACCENT : GREY, shown);
    if (isGood) {
        const float x = LEFT + WIDE - 25 - width;
        Painter_DrawLine(x, y + 11.5f, x + 3, y + 14.5f, 1.4f, ACCENT);
        Painter_DrawLine(x + 2.6f, y + 14.5f, x + 8, y + 7.5f, 1.4f, ACCENT);
    }
    return isChosen;
}

static void AddSwitch(float y, const char *label, int *value)
{
    if (AddRow(y, label, *value ? "On" : "Off", *value))
        *value = !*value;
}

// Two words, of which one is chosen
static void AddWords(float y, const char *label, const char *first, const char *second, int option)
{
    const int isSecond = (s_Choice.options & option) != 0;
    const float right = LEFT + WIDE - 12;
    const float secondX = right - Painter_GetTextWidth(GetTextFont(), 9.5f, second);
    const float firstX = secondX - 14 - Painter_GetTextWidth(GetTextFont(), 9.5f, first);
    if (AddRow(y, label, "", 0))
        s_Choice.options ^= option;
    Painter_DrawText(GetTextFont(), 9.5f, firstX, y + 14.4f, isSecond ? GREY : ACCENT, first);
    Painter_DrawText(GetTextFont(), 9.5f, secondX, y + 14.4f, isSecond ? ACCENT : GREY, second);
    Painter_FillBox(isSecond ? secondX : firstX, y + 17, isSecond ? right - secondX : secondX - 14 - firstX, 1, 0, ACCENT);
}

static void DrawBackground(void)
{
    int i;
    Painter_FillWindow(BACKGROUND);
    // The grid goes on beside the 480 x 272 points, whatever shape the window has.
    for (i = -PAINTER_WIDTH; i <= 2 * PAINTER_WIDTH; i += GRID_STEP)
        Painter_DrawLine((float)i, -PAINTER_WIDTH, (float)i, PAINTER_HEIGHT + PAINTER_WIDTH, 0.4f, GRID);
    for (i = -PAINTER_WIDTH; i <= PAINTER_HEIGHT + PAINTER_WIDTH; i += GRID_STEP)
        Painter_DrawLine(-PAINTER_WIDTH, (float)i, 2 * PAINTER_WIDTH, (float)i, 0.4f, GRID);
}

static void DrawPage(const char *title)
{
    DrawBackground();
    Painter_DrawText(FONT_TITLE, 11, LEFT, 27, ACCENT, "FATE/EXTRA CCC");
    Painter_FillBox(LEFT, 33, WIDE, 0.8f, 0, ACCENT);
    if (title)
        Painter_DrawText(GetTitleFont(), 15, LEFT, TITLE_TOP, WHITE, Texts_Get(title));
}

static float DrawNote(float y, uint32_t color, const char *text)
{
    return y + TEXT_STEP * Painter_DrawParagraph(GetTextFont(), TEXT_SIZE, LEFT, y, WIDE, TEXT_STEP, color, Texts_Get(text));
}

// Beside the other two at the bottom, when something went wrong that the player did not choose
static void AddReportButton(void)
{
    if (!s_Problem || strstr(s_Problem, "was cancelled") || !strcmp(s_Problem, NOT_HERE) || !strcmp(s_Problem, NO_REPORT))
        return;
    if (AddButton(PAINTER_WIDTH / 2 - REPORT_WIDTH / 2, BUTTON_TOP, REPORT_WIDTH, "Report a problem") && !Report_Make())
        s_Problem = NO_REPORT;
}

// What the page is about, or in its place what is wrong with a file. Returns where the rows begin.
static float DrawIntro(const char *text)
{
    return DrawNote(TEXT_TOP, s_Problem ? WARNING : GREY, s_Problem ? s_Problem : text) - 5;
}

static void GoTo(Page page)
{
    s_Page = page;
    s_Focus = 0;
    s_Problem = 0;
    s_FramesToDraw = 2;
}

static void SetPath(char *to, const char *path)
{
    snprintf(to, MOST_PATH, "%s", path);
}

static int BelongsHere(InstallFile kind)
{
    switch (kind) {
    case INSTALL_FILE_EXECUTABLE:
        return s_Page == PAGE_LANGUAGES && s_Choice.imageKind == INSTALL_FILE_JAPANESE_LOCKED;
    case INSTALL_FILE_CHINESE:
        return s_Page == PAGE_LANGUAGE || s_Page == PAGE_DISC || (s_Page == PAGE_LANGUAGES && s_Choice.imageKind != INSTALL_FILE_JAPANESE_LOCKED);
    case INSTALL_FILE_PATCH:
        return s_Page == PAGE_LANGUAGES && s_Choice.imageKind == INSTALL_FILE_JAPANESE;
    case INSTALL_FILE_TEXTURES:
        return s_Page == PAGE_EXTRAS;
    default:
        return s_Page == PAGE_LANGUAGE || s_Page == PAGE_DISC;
    }
}

static int NeedsLanguages(void)
{
    return s_Choice.imageKind == INSTALL_FILE_JAPANESE || s_Choice.imageKind == INSTALL_FILE_JAPANESE_ALONE ||
           s_Choice.imageKind == INSTALL_FILE_JAPANESE_LOCKED;
}

// Puts a file where it belongs, whichever way it came. Returns 0 when it cannot be used now.
static int TakeFile(const char *path)
{
    InstallFile kind;
    s_FramesToDraw = 2;
    s_Problem = Install_Check(path, &kind);
    if (s_Problem) {
        Platform_Log(s_Problem);
        return 0;
    }
    if (s_IsNew && !BelongsHere(kind)) {
        s_Problem = NOT_HERE;
        return 0;
    }
    switch (kind) {
    case INSTALL_FILE_EXECUTABLE:
        SetPath(s_Choice.executable, path);
        break;
    case INSTALL_FILE_TEXTURES:
        SetPath(s_Choice.textures, path);
        break;
    case INSTALL_FILE_PATCH:
        SetPath(s_Choice.patch, path);
        break;
    case INSTALL_FILE_CHINESE:
        if (s_IsNew && s_Page == PAGE_LANGUAGES) {
            SetPath(s_Choice.chinese, path);
            break;
        }
        // fall through
    default:
        SetPath(s_Choice.image, path);
        s_Choice.imageKind = kind;
        // Another disc may need less than the one before.
        if (kind != INSTALL_FILE_JAPANESE)
            s_Choice.executable[0] = s_Choice.patch[0] = 0;
        if (!NeedsLanguages())
            s_Choice.chinese[0] = 0;
        break;
    }
    return 1;
}

static void AskForFile(const char *label, PlatformFileKind kind)
{
    char path[MOST_PATH];
    if (Platform_AskForFile(Texts_Get(label), kind, path, sizeof(path)))
        TakeFile(path);
    s_FramesToDraw = 2;
}

static void DrawLanguage(void)
{
    static const char *const names[LANGUAGE_COUNT] = {"日本語", "English", "中文"};
    static const Language order[LANGUAGE_COUNT] = {LANGUAGE_ENGLISH, LANGUAGE_JAPANESE, LANGUAGE_CHINESE};
    static const PainterFont fonts[LANGUAGE_COUNT] = {FONT_TEXT, FONT_TITLE, FONT_CHINESE};
    static const float sizes[LANGUAGE_COUNT] = {BIG_SIZE * 1.12f, BIG_SIZE * 0.88f, BIG_SIZE * 1.12f};
    int i;
    DrawPage(0);
    for (i = 0; i < LANGUAGE_COUNT; i++) {
        const float y = BIG_TOP + i * BIG_STEP;
        int hasFocus;
        const int isChosen = AddItem(LEFT, y, WIDE, BIG_HEIGHT, &hasFocus);
        Painter_FillBox(LEFT, y, WIDE, BIG_HEIGHT, 6, hasFocus ? ACCENT : PANEL);
        if (!hasFocus)
            Painter_DrawFrame(LEFT, y, WIDE, BIG_HEIGHT, 6, 0.8f, ACCENT);
        DrawCentered(fonts[order[i]], sizes[order[i]], PAINTER_WIDTH / 2, y + BIG_BASE, hasFocus ? DARK : WHITE, names[order[i]]);
        if (isChosen) {
            Language_Set(order[i]);
            Settings_Set(SETTING_LANGUAGE, order[i]);
            Settings_Save();
            GoTo(PAGE_DISC);
        }
    }
}

static const char *GetImageName(void)
{
    switch (s_Choice.imageKind) {
    case INSTALL_FILE_UNKNOWN:
        return "Choose...";
    case INSTALL_FILE_ENGLISH:
        return "English game";
    case INSTALL_FILE_CHINESE:
        return "Chinese game";
    default:
        return "Japanese game";
    }
}

static void DrawDisc(void)
{
    const int hasImage = s_Choice.imageKind != INSTALL_FILE_UNKNOWN;
    DrawPage("Your game");
    DrawIntro("Choose your own disc image (.iso) of Fate/Extra CCC: the Japanese game, or one with the English or Chinese translation already in it. "
              "You can also drop the file on this window. About 1 GB is copied. After that the image is not needed any more.");
    if (AddRow(140, "Disc image", GetImageName(), hasImage))
        AskForFile("Disc image", PLATFORM_FILE_IMAGE);
    if (s_Choice.imageKind == INSTALL_FILE_ENGLISH)
        DrawNote(140 + ROW_STEP + 12, GREY, "This disc image has only English. To switch between both languages in the game, choose the original Japanese "
                                            "disc image here and then the ZIP file of the English patch. You can also add Japanese later: drop the "
                                            "Japanese disc image on the program.");
    if (s_Choice.imageKind == INSTALL_FILE_CHINESE)
        DrawNote(140 + ROW_STEP + 12, GREY, "This disc image has only Chinese. To switch between languages in the game, choose the original Japanese disc "
                                            "image here, and this one on the next page. You can also add Japanese later: drop the Japanese disc image on "
                                            "the program.");
    if (hasImage && AddButton(LEFT + WIDE - BUTTON_WIDTH, BUTTON_TOP, BUTTON_WIDTH, "Next")) {
        GoTo(NeedsLanguages() ? PAGE_LANGUAGES : PAGE_EXTRAS);
        return;
    }
    if (AddButton(LEFT, BUTTON_TOP, BUTTON_WIDTH, "Back"))
        GoTo(PAGE_LANGUAGE);
}

static void DrawLanguages(void)
{
    const int isLocked = s_Choice.imageKind == INSTALL_FILE_JAPANESE_LOCKED;
    const int canPatch = s_Choice.imageKind == INSTALL_FILE_JAPANESE;
    float y;
    DrawPage("Languages");
    y = DrawIntro(isLocked ? "The executable on this image cannot be read. Please choose a decrypted EBOOT.BIN of the game, which PPSSPP can write."
            : canPatch     ? "This is the Japanese game. English needs the ZIP file of the English patch, Chinese a disc image of the Chinese version. You can then change the language in the game."
                           : "This is the Japanese game, but not the unchanged disc version. The English patch does not fit it. For English, use an image "
                             "of the disc, or one with the patch already in it.");
    if (isLocked && AddRow(y, "Executable (EBOOT.BIN)", s_Choice.executable[0] ? "Chosen" : "Choose...", s_Choice.executable[0] != 0))
        AskForFile("Executable (EBOOT.BIN)", PLATFORM_FILE_EXECUTABLE);
    if (canPatch && AddRow(y, "English patch (.zip)", s_Choice.patch[0] ? "Chosen" : "Choose...", s_Choice.patch[0] != 0))
        AskForFile("English patch (.zip)", PLATFORM_FILE_PATCH);
    if (canPatch && !s_Choice.patch[0] && AddRow(y + ROW_STEP, "Download the English patch", PATCH_SITE, 0) && !Platform_OpenWebPage(PATCH_PAGE)) {
        s_Problem = "The web page could not be opened.";
        s_FramesToDraw = 2;
    }
    if (!isLocked && AddRow(y + (canPatch ? 2 * ROW_STEP : 0) + (s_Choice.patch[0] ? 2 * ROW_STEP - 4 : 0), "Chinese version (.iso)",
                         s_Choice.chinese[0] ? "Chosen" : "Choose...", s_Choice.chinese[0] != 0))
        AskForFile("Chinese version (.iso)", PLATFORM_FILE_IMAGE);
    if (canPatch && s_Choice.patch[0]) {
        y += ROW_STEP;
        AddWords(y, "Nero calls you", "Praetor", "Maestro", PATCH_MAESTRO);
        AddWords(y + ROW_STEP - 2, "Spelling of Meltlilith", "Meltlilith", "Meltryllis", PATCH_MELTRYLLIS);
        {
            int isSmall = (s_Choice.options & PATCH_SMALL_RUBY) != 0;
            AddSwitch(y + 2 * ROW_STEP - 4, "Small letters for a real PSP", &isSmall);
            s_Choice.options = (s_Choice.options & ~PATCH_SMALL_RUBY) | (isSmall ? PATCH_SMALL_RUBY : 0);
        }
    }
    if ((!isLocked || s_Choice.executable[0]) && AddButton(LEFT + WIDE - BUTTON_WIDTH, BUTTON_TOP, BUTTON_WIDTH, "Next")) {
        GoTo(PAGE_EXTRAS);
        return;
    }
    if (AddButton(LEFT, BUTTON_TOP, BUTTON_WIDTH, "Back"))
        GoTo(PAGE_DISC);
}

// Installs one file and forgets it then, so that a second try goes on with what is left.
static int InstallOne(char *path)
{
    if (path[0]) {
        s_Problem = Install_Run(path);
        if (s_Problem)
            return 0;
        path[0] = 0;
    }
    return 1;
}

static int InstallAll(void)
{
    static const UnpackKind kinds[] = {UNPACK_PICTURES, UNPACK_MUSIC};
    int i;
    // Pressing the button for "Install" twice must not cancel.
    s_Focus = -1;
    if (!InstallOne(s_Choice.image) || !InstallOne(s_Choice.executable))
        return 0;
    if (s_Choice.patch[0]) {
        s_Problem = Install_AddPatch(s_Choice.patch, s_Choice.options);
        if (s_Problem)
            return 0;
        s_Choice.patch[0] = 0;
    }
    if (!InstallOne(s_Choice.chinese) || !InstallOne(s_Choice.textures))
        return 0;
    for (i = 0; s_Choice.wantsPictures && i < 2; i++) {
        s_Problem = Unpack_Run(kinds[i]);
        if (s_Problem)
            return 0;
    }
    s_Choice.wantsPictures = 0;
    if (s_Choice.wantsVoices) {
        s_Problem = Unpack_Run(UNPACK_VOICES);
        if (s_Problem)
            return 0;
        s_Choice.wantsVoices = 0;
    }
    if (s_Choice.wantsShortcut && !Platform_MakeShortcut())
        s_Problem = "The shortcut could not be made.";
    s_Choice.wantsShortcut = 0;
    return 1;
}

static void StartInstall(void)
{
    const char *problem;
    Settings_Set(SETTING_TELLS_UPDATES, s_Choice.wantsNews);
    Settings_Save();
    if (InstallAll()) {
        problem = s_Problem;
        GoTo(PAGE_READY);
        s_Problem = problem;
    } else {
        Platform_Log(s_Problem);
        s_Focus = 0;
        s_FramesToDraw = 2;
    }
}

static void DrawExtras(void)
{
    float y;
    DrawPage("Extras");
    y = DrawIntro("All of this is optional.");
    if (AddButton(LEFT + WIDE - BUTTON_WIDTH, BUTTON_TOP, BUTTON_WIDTH, "Install")) {
        StartInstall();
        return;
    }
    if (AddRow(y, "HD texture pack (.zip)", s_Choice.textures[0] ? "Chosen" : "Choose...", s_Choice.textures[0] != 0))
        AskForFile("HD texture pack (.zip)", PLATFORM_FILE_PACK);
    if (Platform_HasShortcuts()) {
        y += ROW_STEP;
        AddSwitch(y, "Shortcut on the desktop", &s_Choice.wantsShortcut);
    }
    y += ROW_STEP;
    AddSwitch(y, "Tell me when a new version is out", &s_Choice.wantsNews);
    y += ROW_STEP;
    if (AddRow(y, "Advanced...", "", 0)) {
        GoTo(PAGE_ADVANCED);
        return;
    }
    if (AddButton(LEFT, BUTTON_TOP, BUTTON_WIDTH, "Back"))
        GoTo(NeedsLanguages() ? PAGE_LANGUAGES : PAGE_DISC);
}

static void DrawAdvanced(void)
{
    float y;
    DrawPage("Advanced");
    y = DrawIntro("Files for making mods. They are written as ZIP files into the folder \"modding\" and are not needed for playing.");
    AddSwitch(y, "Pictures and music (1.3 GB)", &s_Choice.wantsPictures);
    AddSwitch(y + ROW_STEP, "Voices (7.4 GB)", &s_Choice.wantsVoices);
    if (AddButton(LEFT, BUTTON_TOP, BUTTON_WIDTH, "Back"))
        GoTo(PAGE_EXTRAS);
}

static void DrawReady(void)
{
    DrawPage("Ready");
    DrawNote(TEXT_TOP, GREY, MACHINE_TEXT("The game is installed. \"PC SETTINGS\" in the options of the game has everything for this version. To remove "
                                          "the game, delete its folder. Your saves are in it too, in \"save\".",
                                 "The game is installed. \"MAC SETTINGS\" in the options of the game has everything for this version. To remove the "
                                 "game, delete the app and the folder \"Library/Application Support/Fate Extra CCC\" of your home folder. Your saves "
                                 "are in it too, in \"save\"."));
    if (AddButton(PAINTER_WIDTH / 2 - 80, 150, 160, "Play"))
        GoTo(PAGE_CLOSED);
}

static void GoBack(void)
{
    if (s_Page == PAGE_DISC)
        GoTo(PAGE_LANGUAGE);
    else if (s_Page == PAGE_LANGUAGES)
        GoTo(PAGE_DISC);
    else if (s_Page == PAGE_EXTRAS)
        GoTo(NeedsLanguages() ? PAGE_LANGUAGES : PAGE_DISC);
    else if (s_Page == PAGE_ADVANCED)
        GoTo(PAGE_EXTRAS);
}

// Moves the focus for the picture that is drawn next. Returns what was pressed, or -1 when the window is closed.
static int64_t StartPicture(void)
{
    uint32_t pressed;
    int width, height;
    if (!Platform_PumpEvents())
        return -1;
    pressed = ReadButtons();
    if (pressed & PAD_UP)
        MoveFocus(0, -1);
    if (pressed & PAD_DOWN)
        MoveFocus(0, 1);
    if (pressed & PAD_LEFT)
        MoveFocus(-1, 0);
    if (pressed & PAD_RIGHT)
        MoveFocus(1, 0);
    Platform_GetDrawableSize(&width, &height);
    if (width != s_LastWidth || height != s_LastHeight)
        s_FramesToDraw = 2;
    s_LastWidth = width;
    s_LastHeight = height;
    return pressed;
}

static int CanDraw(void)
{
    if (!s_FramesToDraw || !Painter_Start(s_LastWidth, s_LastHeight))
        return 0;
    s_FramesToDraw--;
    s_ItemCount = 0;
    return 1;
}

static void ShowPicture(int isNew)
{
    // Something else may have covered the window.
    if ((isNew || ++s_FramesShown % SHOW_AGAIN == 0) && Painter_GetPixels())
        Platform_ShowWindow(Painter_GetPixels(), s_LastWidth, s_LastHeight);
}

static void DrawPageNow(void)
{
    const Page page = s_Page;
    switch (page) {
    case PAGE_LANGUAGE:
        DrawLanguage();
        break;
    case PAGE_DISC:
        DrawDisc();
        break;
    case PAGE_LANGUAGES:
        DrawLanguages();
        break;
    case PAGE_EXTRAS:
        DrawExtras();
        break;
    case PAGE_ADVANCED:
        DrawAdvanced();
        break;
    default:
        DrawReady();
        break;
    }
    if (page == s_Page && page != PAGE_READY)
        AddReportButton();
    if (s_Problem && (page == PAGE_LANGUAGE || page == PAGE_READY))
        Painter_DrawParagraph(GetTextFont(), TEXT_SIZE, LEFT, PROBLEM_TOP, WIDE, TEXT_STEP, WARNING, Texts_Get(s_Problem));
}

static int RunPages(void)
{
    char dropped[MOST_PATH];
    while (s_Page != PAGE_CLOSED) {
        const int64_t pressed = StartPicture();
        int isNew;
        if (pressed < 0)
            return 0;
        if (IsBack((uint32_t)pressed))
            GoBack();
        if (Platform_TakeDropped(dropped, sizeof(dropped)) && s_Page != PAGE_READY)
            TakeFile(dropped);
        isNew = CanDraw();
        if (isNew) {
            const Page page = s_Page;
            const int focus = s_Focus;
            DrawPageNow();
            // What was drawn before the change is out of date.
            if (page != s_Page || focus != s_Focus) {
                s_FramesToDraw = 2;
                continue;
            }
        }
        ShowPicture(isNew);
        Platform_Sleep(FRAME_TIME);
    }
    return 1;
}

static void ShowProblem(void)
{
    if (s_Problem && Setup_Ask("Problem", s_Problem, "OK", "Report a problem") == 1)
        Report_Make();
}

int Setup_Run(const char *file)
{
    Language_Set(Settings_Get(SETTING_LANGUAGE));
    s_IsNew = Install_GetState() != INSTALL_COMPLETE;
    s_Choice.wantsNews = Settings_Get(SETTING_TELLS_UPDATES);
    s_Choice.wantsShortcut = Platform_HasShortcuts() && !Platform_IsHandheld();
    if (s_IsNew) {
        Platform_Log("The game's data is not installed yet.");
        GoTo(PAGE_LANGUAGE);
        if (file)
            TakeFile(file);
        return RunPages();
    }
    if (!file || !TakeFile(file)) {
        ShowProblem();
        return 1;
    }
    // Only this file is new. The patch has questions of its own.
    s_Choice.wantsShortcut = 0;
    if (s_Choice.patch[0]) {
        s_Choice.imageKind = INSTALL_FILE_JAPANESE;
        GoTo(PAGE_LANGUAGES);
        return RunPages();
    }
    if (!InstallAll()) {
        Platform_Log(s_Problem);
        ShowProblem();
    }
    return 1;
}

int Setup_ShowProgress(const char *text, int percent)
{
    static uint64_t shownAt;
    static int shownPercent = -1;
    static const char *shownText;
    const uint64_t now = Platform_GetMicroseconds();
    char number[8];
    int isCancelled;
    float width;
    if (percent == shownPercent && text == shownText && now - shownAt < PROGRESS_TIME)
        return 1;
    shownAt = now;
    if (StartPicture() < 0)
        return 0;
    s_FramesToDraw = percent != shownPercent || text != shownText || s_FramesToDraw ? 1 : 0;
    shownPercent = percent;
    shownText = text;
    if (!CanDraw()) {
        ShowPicture(0);
        return 1;
    }
    DrawPage("Installing");
    DrawNote(TEXT_TOP + 40, WHITE, text);
    snprintf(number, sizeof(number), "%d%%", percent);
    width = Painter_GetTextWidth(FONT_TITLE, 11, number);
    Painter_DrawText(FONT_TITLE, 11, LEFT + WIDE - width, TEXT_TOP + 41, ACCENT, number);
    Painter_FillBox(LEFT, 122, WIDE, 12, 3, PANEL);
    Painter_DrawFrame(LEFT, 122, WIDE, 12, 3, 0.8f, ACCENT);
    if (percent > 0)
        Painter_FillBox(LEFT + 2, 124, (WIDE - 4) * percent / 100, 8, 1.5f, ACCENT);
    isCancelled = AddButton(LEFT, BUTTON_TOP, BUTTON_WIDTH, "Cancel");
    ShowPicture(1);
    return !isCancelled;
}

int Setup_Ask(const char *title, const char *text, const char *first, const char *second)
{
    int answer = -1;
    Language_Set(Settings_Get(SETTING_LANGUAGE));
    s_Focus = 0;
    s_FramesToDraw = 2;
    while (answer < 0) {
        int isNew;
        if (StartPicture() < 0)
            return -1;
        isNew = CanDraw();
        if (isNew) {
            DrawPage(title);
            DrawNote(TEXT_TOP + 6, WHITE, text);
            if (AddButton(second ? 74.0f : 160.0f, 160, 160, first))
                answer = 0;
            if (second && AddButton(246, 160, 160, second))
                answer = 1;
        }
        ShowPicture(isNew);
        Platform_Sleep(FRAME_TIME);
    }
    return answer;
}
