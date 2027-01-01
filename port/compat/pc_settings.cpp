#include "pc_settings.h"

#include "english.h"
#include "game_text.h"
#include "label_text.h"
#include "menu_pointer.h"
#include "wide.h"
#include "quick_save.h"

#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/layout_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/option_menu.h"
#include "game/render_task.h"
#include "game/script.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/vec.h"

#include "../dialog/notice.h"
#include "../dialog/psp_save.h"
#include "../dialog/report.h"
#include "../dialog/update_notice.h"
#include "../language.h"
#include "../platform/platform.h"
#include "../psp/game_data.h"
#include "../psp/hardware.h"
#include "../settings.h"

#include <stdio.h>
#include <string.h>

extern "C" {
extern REF(const char) g_OptionBgParts[8];
extern int g_LayoutHidden;
extern REF(const char) g_OptionMenuShar32x3201Part;
}

static const int ROWS = 7;
static const int BACK_ROW = 7;
static const int TEXT_SIZE = 16;
static const int TITLE_SIZE = 20;
static const int SMALL_SIZE = 12;
static const int MAX_TEXT = 160;
static const float LABEL_LEFT = 42.0f;
// The pictures beside it start further to the left.
static const float ENGLISH_LABEL_LEFT = 38.0f;
static const float VALUE_MIDDLE = 352.0f;
static const float VALUE_LEFT = 240.0f;
static const float VALUE_WIDTH = 150.0f;
// After a symbol of a button between letters
static const float SYMBOL_GAP = 3.0f;
static const float BAR_LEFT = 288.0f;
static const float BAR_STEP = 11.0f;
static const float NUMBER_MIDDLE = 416.0f;
// The list that opens for a row with more than two options
static const int FEWEST_OPTIONS = 3;
static const int LIST_ROWS = 15;
static const float LIST_LEFT = 246.0f;
static const float LIST_RIGHT = 462.0f;
// Many options stand closer together, so that all of them can be seen.
static const float LIST_ROW = 19.0f;
static const float SMALL_ROW = 17.0f;
static const float LIST_TOP = 48.0f;
static const float LIST_BOTTOM = 232.0f;
static const float LIST_BORDER = 1.0f;
static const float LIST_TEXT = 190.0f;
static const float LIST_ARROW = 452.0f;
static const float OPEN_ARROW = 448.0f;
static const int LIST_TEXT_PRIORITY = 15;
// The table of the keys and of the buttons, whose last row is the way back
static const int COLUMNS = 2;
static const float TABLE_LEFT = 22.0f;
static const float TABLE_TOP = 46.0f;
static const float TABLE_WIDTH = 220.0f;
static const float TABLE_HEIGHT = 190.0f;
static const float CELL_GAP = 1.0f;
static const float CELL_TEXT = 8.0f;
static const float CELL_VALUE = 182.0f;
static const float CELL_VALUE_WIDTH = 70.0f;
static const float HALF_ARROW = 4.0f;
static const float HALF_ROW = 10.5f;
// Farther than any picture goes
static const float WIDEST = 1000.0f;
static const float TITLE_LEFT = 180.0f;
static const float TITLE_TOP = 26.0f;
static const float HELP_LEFT = 25.0f;
static const float HELP_TOP = 256.0f;
// To the middle of the text
static const float TEXT_BELOW_ROW = 10.0f;
static const float BAR_BELOW_ROW = 9.0f;
static const int TEXT_PRIORITY = 9;
static const int BAR_STEPS = 10;
static const int BLINK_STEPS = 12;
static const int SE_MORE = 9;
static const int SE_LESS = 10;
static const unsigned int COLOR_WHITE = 0xFFFFFF;
static const unsigned int COLOR_VALUE = 0x71F7FF;
static const unsigned int COLOR_CHOSEN = 0x48300D;
static const unsigned int COLOR_OFF = 0x808080;
static const unsigned int COLOR_LIST = 0x302808;
static const unsigned int COLOR_LIST_BORDER = 0xFFA8C85F;
static const unsigned int COLOR_CELL = 0xA0302808;

struct Text {
    const char *in[LANGUAGE_COUNT];
};

struct Option {
    int value;
    Text name;
};

enum Kind {
    KIND_PAGE,
    // One of the options, or of those the machine has
    KIND_CHOICE,
    // From 0 to the largest value, shown as a bar
    KIND_BAR,
    KIND_FOLDER,
    KIND_IMPORT,
    KIND_EXPORT,
    KIND_REPORT,
    KIND_KEY,
    KIND_BUTTON
};

struct Row {
    Kind kind;
    // The page, setting or folder
    int target;
    Text name;
    Text help;
    const Option *options;
    int optionCount;
};

struct Page {
    Text name;
    const Row *rows;
    int rowCount;
};

enum PageId {
    PAGE_MAIN,
    PAGE_SYSTEM,
    PAGE_DISPLAY,
    PAGE_GRAPHICS,
    PAGE_PERFORMANCE,
    PAGE_AUDIO,
    PAGE_CAMERA,
    PAGE_CONTROLS,
    PAGE_KEYS,
    PAGE_BUTTONS,
    PAGE_GAMEPAD,
    PAGE_FILES,
    PAGE_COUNT,
    PAGE_NONE = -1
};

#define COUNT(list) ((int)(sizeof(list) / sizeof((list)[0])))

static const Option s_OffOn[] = {{0, {{"OFF", "OFF"}}}, {1, {{"ON", "ON"}}}};
static const Option s_Windows[] = {
    {WINDOW_NORMAL, {{"ウィンドウ", "Window"}}},
    {WINDOW_BORDERLESS, {{"ボーダーレス", "Borderless"}}},
    {WINDOW_FULL_SCREEN, {{"フルスクリーン", "Full screen"}}},
};
static const Option s_Sizes[] = {{0, {{"自動", "Automatic"}}}};
static const Option s_Renderers[] = {{RENDERER_AUTOMATIC, {{"自動", "Automatic"}}}};
static const Option s_Cards[] = {{0, {{"自動", "Automatic"}}}, {1, {{"省電力", "Power saving"}}}};
static const Option s_Scales[] = {
    {0, {{"自動", "Automatic"}}},
    {1, {{"480×272", "480x272"}}},
    {2, {{"960×544", "960x544"}}},
    {3, {{"1440×816", "1440x816"}}},
    {4, {{"1920×1088", "1920x1088"}}},
    {6, {{"2880×1632", "2880x1632"}}},
    {8, {{"3840×2176", "3840x2176"}}},
};
static const Option s_Shapes[] = {
    {SHAPE_ORIGINAL, {{"16:9", "16:9"}}},
    {SHAPE_AUTOMATIC, {{"自動", "Automatic"}}},
    {1600, {{"16:10", "16:10"}}},
    {1500, {{"3:2", "3:2"}}},
    {1333, {{"4:3", "4:3"}}},
    {2370, {{"21:9", "21:9"}}},
    {3556, {{"32:9", "32:9"}}},
};
static const Option s_Frames[] = {
    {0, {{"格子", "Grid"}}},
    {1, {{"黒", "Black"}}},
};
static const Option s_Cameras[] = {
    {CAMERA_CONTROL_BUTTONS, {{"OFF", "Off"}}},
    {CAMERA_CONTROL_STICK, {{"スティック", "Stick"}}},
    {CAMERA_CONTROL_STICK_AND_MOUSE, {{"スティックとマウス", "Stick and mouse"}}},
};
static const Option s_Symbols[] = {
    {SYMBOLS_AUTOMATIC, {{"自動", "Automatic"}}},
    {SYMBOLS_PLAYSTATION, {{"PlayStation", "PlayStation"}}},
    {SYMBOLS_XBOX, {{"Xbox", "Xbox"}}},
    {SYMBOLS_KEYBOARD, {{"キーボード", "Keyboard"}}},
};
static const Option s_Presets[] = {
    {PRESET_LOW, {{"低", "Low"}}},
    {PRESET_MEDIUM, {{"中", "Medium"}}},
    {PRESET_HIGH, {{"高", "High"}}},
    {PRESET_ULTRA, {{"最高", "Ultra"}}},
};
static const Option s_Languages[] = {{LANGUAGE_JAPANESE, {{"日本語", "日本語"}}}, {LANGUAGE_ENGLISH, {{"English", "English"}}}};
static const Option s_Devices[] = {{0, {{"自動", "Automatic"}}}};
static const Option s_Rates[] = {{30, {{"30", "30"}}}, {60, {{"60", "60"}}}};

static const Row s_MainRows[] = {
    {KIND_PAGE, PAGE_SYSTEM, {{"システム", "System"}}, {{"言語やセーブの設定を変更します", "Language and saves."}}},
    {KIND_PAGE, PAGE_DISPLAY, {{"ディスプレイ", "Display"}}, {{"ウィンドウや解像度を変更します", "The window and its size."}}},
    {KIND_PAGE, PAGE_GRAPHICS, {{"グラフィック", "Graphics"}}, {{"描画の方法や細かさを変更します", "How the picture is drawn."}}},
    {KIND_PAGE, PAGE_PERFORMANCE, {{"パフォーマンス", "Performance"}}, {{"フレームレートを変更します", "Pictures per second."}}},
    {KIND_PAGE, PAGE_AUDIO, {{"オーディオ", "Audio"}}, {{"全体の音量などを変更します", "The volume of everything."}}},
    {KIND_PAGE, PAGE_CAMERA, {{"カメラ", "Camera"}}, {{"カメラの操作を変更します", "How it is turned."}}},
    {KIND_PAGE, PAGE_CONTROLS, {{"操作", "Controls"}}, {{"キー、ボタン、振動を変更します", "Keys, buttons and vibration."}}},
};
static const Row s_SystemRows[] = {
    {KIND_CHOICE, SETTING_LANGUAGE, {{"言語／Language", "Language"}}, {{"ゲームが再起動します", "The game starts again."}}, s_Languages, COUNT(s_Languages)},
    {KIND_CHOICE, SETTING_READS_ALONE, {{"オートモード", "Auto mode"}}, {{"会話を自動で進めます", "Dialogues go on by themselves."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_AUTOSAVES, {{"オートセーブ", "Autosave"}}, {{"場所が変わるとセーブします", "When the area changes."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_WAITS_BEHIND, {{"背面で一時停止", "Pause behind"}}, {{"背面では一時停止します", "Waits behind other windows."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_PAGE, PAGE_FILES, {{"セーブと画像", "Saves and pictures"}}, {{"ＰＳＰのセーブとフォルダーです", "PSP saves and folders."}}},
    {KIND_CHOICE, SETTING_TELLS_UPDATES, {{"更新のお知らせ", "Update notice"}}, {{"新しい版があれば起動時に表示します", "At the start of the game."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_REPORT, 0, {{"不具合を報告", "Report a problem"}}, {{"報告用のファイルとページを開きます", "Makes a file, opens the page."}}},
};
static const Row s_FileRows[] = {
    {KIND_IMPORT, 0, {{"ＰＳＰから取り込む", "Import PSP saves"}}, {{"psp/import のセーブを読み込みます", "From the folder psp/import."}}},
    {KIND_EXPORT, 0, {{"ＰＳＰ用に書き出す", "Export PSP saves"}}, {{"ＰＰＳＳＰＰなどで使えます", "For PPSSPP and others."}}},
    {KIND_FOLDER, PLATFORM_FOLDER_SAVE, {{"セーブフォルダー", "Folder of saves"}}, {{"セーブデータのフォルダーを開きます", "Opens the folder."}}},
    {KIND_FOLDER, PLATFORM_FOLDER_PICTURES, {{"画像フォルダー", "Folder of pictures"}}, {{"Ｆ１２で保存した画像を開きます", "Pictures saved with F12."}}},
};
static const Row s_DisplayRows[] = {
    {KIND_CHOICE, SETTING_WINDOW, {{"表示モード", "Window"}}, {{"画面の表示方法を変更します", "Window or full screen."}}, s_Windows, COUNT(s_Windows)},
    {KIND_CHOICE, SETTING_MONITOR, {{"モニター", "Monitor"}}, {{"表示するモニターを変更します", "Where the game is shown."}}},
    {KIND_CHOICE, SETTING_SIZE, {{"解像度", "Resolution"}}, {{"画面の大きさを変更します", "The size of window or screen."}}, s_Sizes, COUNT(s_Sizes)},
    {KIND_CHOICE, SETTING_SHAPE, {{"画面比率", "Aspect ratio"}}, {{"１６：９がこのゲーム本来の比率です", "16:9 is the original."}}, s_Shapes, COUNT(s_Shapes)},
    {KIND_CHOICE, SETTING_VSYNC, {{"垂直同期", "VSync"}}, {{"画面のちらつきを防ぎます", "Prevents tearing."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_BAR, SETTING_MARGIN, {{"テレビ用の余白", "TV margin"}}, {{"画面の端が切れるときに使います", "If a TV cuts off the edges."}}, 0, BAR_STEPS},
    {KIND_BAR, SETTING_BRIGHTNESS, {{"明るさ", "Brightness"}}, {{"画面の明るさを変更します", "Of the picture."}}, 0, BAR_STEPS},
};
static const Row s_GraphicsRows[] = {
    {KIND_CHOICE, SETTING_SCALE, {{"３Ｄ解像度", "3D resolution"}}, {{"３Ｄの細かさを変更します", "How fine everything is drawn."}}, s_Scales, COUNT(s_Scales)},
    {KIND_CHOICE, SETTING_SMOOTHS_EDGES, {{"輪郭を滑らかに", "Smooth edges"}}, {{"高い性能が必要になります", "Needs a fast graphics card."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_SMOOTHS_DISTANCE, {{"遠景を滑らかに", "Smooth distance"}}, {{"次の場所から有効になります", "From the next area on."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_SHARPENS, {{"文字と２Ｄをくっきり", "Sharp text and 2D"}}, {{"拡大した文字と絵の輪郭を整えます", "Cleaner edges when enlarged."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_REDRAWS_MOVIES, {{"ムービーをきれいに", "Redrawn movies"}}, {{"Ａｎｉｍｅ４Ｋで描き直します", "Clean lines with Anime4K."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_PLAIN_FRAME, {{"余白", "Frame"}}, {{"ムービーやメニューの周りの表示です", "Around movies and menus."}}, s_Frames, COUNT(s_Frames)},
    {KIND_CHOICE, SETTING_TEXTURE_PACK, {{"テクスチャパック", "Texture pack"}}, {{"次の起動から有効になります", "From the next start on."}}, s_OffOn, COUNT(s_OffOn)},
};
static const Row s_PerformanceRows[] = {
    {KIND_CHOICE, SETTING_PRESET, {{"画質プリセット", "Preset"}}, {{"描画の設定をまとめて変更します", "Several options at once."}}, s_Presets, COUNT(s_Presets)},
    {KIND_CHOICE, SETTING_RATE, {{"フレームレート", "Frame rate"}}, {{"１秒間に表示する枚数です", "Pictures per second."}}, s_Rates, COUNT(s_Rates)},
    {KIND_CHOICE, SETTING_SHOWS_RATE, {{"レート表示", "Show frame rate"}}, {{"画面の右上に枚数を表示します", "In the corner."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_RENDERER, {{"レンダラー", "Renderer"}}, {{"次の起動から有効になります", "From the next start on."}}, s_Renderers, COUNT(s_Renderers)},
    {KIND_CHOICE, SETTING_SAVES_POWER, {{"グラフィックカード", "Graphics card"}}, {{"次の起動から有効になります", "From the next start on."}}, s_Cards, COUNT(s_Cards)},
};
static const Row s_AudioRows[] = {
    {KIND_BAR, SETTING_VOLUME, {{"全体の音量", "Volume"}}, {{"すべての音の大きさを変更します", "The volume of everything."}}, 0, BAR_STEPS},
    {KIND_BAR, SETTING_MOVIE_VOLUME, {{"ムービーの音量", "Movie volume"}}, {{"ムービーの音量を変更します", "The volume of movies."}}, 0, BAR_STEPS},
    {KIND_CHOICE, SETTING_SOUND_DEVICE, {{"出力デバイス", "Output device"}}, {{"音を出す機器を変更します", "Where the sound comes from."}}, s_Devices, COUNT(s_Devices)},
    {KIND_CHOICE, SETTING_IS_QUIET_BEHIND, {{"背面でミュート", "Mute behind"}}, {{"背面では音を消します", "Silent behind other windows."}}, s_OffOn, COUNT(s_OffOn)},
};
static const Row s_CameraRows[] = {
    {KIND_CHOICE, SETTING_CAMERA, {{"フリーカメラ", "Free camera"}}, {{"カメラを動かす方法を選びます", "What turns it."}}, s_Cameras, COUNT(s_Cameras)},
    {KIND_BAR, SETTING_CAMERA_TURN, {{"左右の速さ", "Turning speed"}}, {{"カメラを左右に動かす速さです", "To the sides."}}, 0, BAR_STEPS},
    {KIND_BAR, SETTING_CAMERA_TILT, {{"上下の速さ", "Tilting speed"}}, {{"カメラを上下に動かす速さです", "Up and down."}}, 0, BAR_STEPS},
    {KIND_CHOICE, SETTING_CAMERA_UPSIDE_DOWN, {{"上下反転", "Invert up and down"}}, {{"カメラの上下を反対にします", "For tilting."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_MOTION, {{"傾きでカメラ操作", "Motion camera"}}, {{"傾けてカメラを動かします", "Turn it to look around."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_CALMS_SHAKES, {{"画面の揺れを軽減", "Less shaking"}}, {{"画面の揺れを小さくします", "Of the screen."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_CALMS_FLASHES, {{"画面の点滅を軽減", "Less flashing"}}, {{"強い光を暗くします", "Darker bright lights."}}, s_OffOn, COUNT(s_OffOn)},
};
static const Row s_GamepadRows[] = {
    {KIND_CHOICE, SETTING_HAPTICS, {{"ハプティック", "Haptic feedback"}}, {{"ＰＳ５用、ＵＳＢ接続のみです", "PS5 controller with a cable."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_LIGHT, {{"ライトバー", "Light bar"}}, {{"サーヴァントの色で光ります", "The colour of the Servant."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_TOUCHPAD, {{"タッチパッド", "Touchpad"}}, {{"マウスのように使います", "Works like a mouse."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_TRIGGERS, {{"トリガーの抵抗", "Trigger resistance"}}, {{"ＰＳ５のコントローラーだけです", "Only for PS5 controllers."}}, s_OffOn, COUNT(s_OffOn)},
};
static const Row s_ControlRows[] = {
    {KIND_PAGE, PAGE_KEYS, {{"キーの割り当て", "Keyboard keys"}}, {{"キーの割り当てを変更します", "What each key does."}}},
    {KIND_PAGE, PAGE_BUTTONS, {{"ボタンの割り当て", "Controller buttons"}}, {{"ボタンの割り当てを変更します", "What each button does."}}},
    {KIND_BAR, SETTING_VIBRATION, {{"振動の強さ", "Vibration"}}, {{"コントローラーの振動の強さです", "Of the controller."}}, 0, BAR_STEPS},
    {KIND_BAR, SETTING_DEAD_ZONE, {{"スティックの遊び", "Dead zone"}}, {{"勝手に動くときは大きくします", "Larger for worn sticks."}}, 0, 50},
    {KIND_PAGE, PAGE_GAMEPAD, {{"ＰＳコントローラー", "PlayStation controller"}}, {{"専用機能の設定を変更します", "What only those can do."}}},
};
#define KEY_HELP {{"決定のあと新しいキーを押します", "Confirm, then press a key."}}
#define BUTTON_HELP {{"決定のあと新しいボタンを押します", "Confirm, then press a button."}}
static const Row s_KeyRows[] = {
    {KIND_KEY, SETTING_KEYS + INPUT_CIRCLE, {{"決定", "Confirm"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_CROSS, {{"キャンセル", "Cancel, jump"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_SQUARE, {{"スキル、アイテム、ログ", "Skills, items, log"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_TRIANGLE, {{"メインメニュー", "Main menu"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_L, {{"左のタブ、カメラ左", "Tab, camera left"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_R, {{"右のタブ、カメラ右", "Tab, camera right"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_START, {{"スキップ、ヒント", "Skip scene, hints"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_SELECT, {{"マップ", "Map"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_FAST, {{"早送り", "Fast-forward"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_AUTO, {{"オートモード", "Auto mode"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_HIDE, {{"画面表示を消す", "Hide interface"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_STICK_UP, {{"移動：上", "Walk up"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_STICK_DOWN, {{"移動：下", "Walk down"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_STICK_LEFT, {{"移動：左", "Walk left"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_STICK_RIGHT, {{"移動：右", "Walk right"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_UP, {{"十字キー上", "D-pad up"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_DOWN, {{"十字キー下", "D-pad down"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_LEFT, {{"十字キー左", "D-pad left"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_RIGHT, {{"十字キー右", "D-pad right"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_QUICK_SAVE, {{"クイックセーブ", "Quick save"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_QUICK_LOAD, {{"クイックロード", "Quick load"}}, KEY_HELP},
    {KIND_KEY, SETTING_KEYS + INPUT_PHOTO, {{"フォトモード（試験的）", "Photo (experimental)"}}, KEY_HELP},
};
static const Row s_ButtonRows[] = {
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_CIRCLE, {{"○ボタン", "○ button"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_CROSS, {{"×ボタン", "× button"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_SQUARE, {{"□ボタン", "□ button"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_TRIANGLE, {{"△ボタン", "△ button"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_L, {{"Ｌボタン", "L button"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_R, {{"Ｒボタン", "R button"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_START, {{"ＳＴＡＲＴ", "START"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_SELECT, {{"ＳＥＬＥＣＴ", "SELECT"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_FAST, {{"早送り", "Fast-forward"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_AUTO, {{"オートモード", "Auto mode"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_UP, {{"十字キー上", "D-pad up"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_DOWN, {{"十字キー下", "D-pad down"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_LEFT, {{"十字キー左", "D-pad left"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_RIGHT, {{"十字キー右", "D-pad right"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_QUICK_SAVE, {{"クイックセーブ", "Quick save"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_QUICK_LOAD, {{"クイックロード", "Quick load"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_HIDE, {{"画面表示を消す", "Hide interface"}}, BUTTON_HELP},
    {KIND_BUTTON, SETTING_BUTTONS + INPUT_PHOTO, {{"フォトモード（試験的）", "Photo (experimental)"}}, BUTTON_HELP},
    {KIND_CHOICE, SETTING_SWAPS_CONFIRM, {{"○×ボタンの入替", "Swap ○ and ×"}}, {{"決定と戻るを入れ替えます", "Of the controller."}}, s_OffOn, COUNT(s_OffOn)},
    {KIND_CHOICE, SETTING_SYMBOLS, {{"ボタンの表示", "Button symbols"}}, {{"自動では使っている機器に合わせます", "Shown in the game."}}, s_Symbols, COUNT(s_Symbols)},
};

#define PAGE(japanese, english, rows) {{{japanese, english}}, rows, COUNT(rows)}
static const Page s_Pages[PAGE_COUNT] = {
    PAGE("ＰＣ設定", "PC Settings", s_MainRows),
    PAGE("システム", "System", s_SystemRows),
    PAGE("ディスプレイ", "Display", s_DisplayRows),
    PAGE("グラフィック", "Graphics", s_GraphicsRows),
    PAGE("パフォーマンス", "Performance", s_PerformanceRows),
    PAGE("オーディオ", "Audio", s_AudioRows),
    PAGE("カメラ", "Camera", s_CameraRows),
    PAGE("操作", "Controls", s_ControlRows),
    PAGE("キーの割り当て", "Keyboard keys", s_KeyRows),
    PAGE("ボタンの割り当て", "Controller buttons", s_ButtonRows),
    PAGE("ＰＳコントローラー", "PlayStation controller", s_GamepadRows),
    PAGE("セーブと画像", "Saves and pictures", s_FileRows),
};
static const char *const s_OneLanguage[LANGUAGE_COUNT] = {
    "英語版のディスクイメージをプログラムにドロップすると選べます", "Drop the other disc image on the program first"};
static const char *const s_Reported[LANGUAGE_COUNT] = {
    "problem-report.txt を作成しました", "Made problem-report.txt"};
static const char *const s_NotReported[LANGUAGE_COUNT] = {"ファイルを作成できませんでした", "The file could not be written"};
static const char *const s_NextStart[LANGUAGE_COUNT] = {"次の起動から変わります", "From the next start on"};
static const Text s_WaitText = {{"入力待ち", "Press it"}};
static const Text s_BackText = {{"戻る", "Back"}};

// Pictures the options show and the pages do not
static const char *const s_OwnParts[] = {"opt_cgr_00", "opt_cgr_01", "opt_cgr_02", "opt_cgr_03", "opt_cgr_04", "opt_cgr_05",
    "opt_cgr_06", "opt_cgr_07", "opt_stg_00", "opt_stg_03", "opt_stg_05", "opt_stg_06", "opt_stg_07", "opt_bg_01", "opt_bg_02"};
static const char *const s_HelpParts[] = {"opt_help_00", "opt_help_01"};

static int s_Page = PAGE_NONE;
static int s_NextPage = PAGE_NONE;
static bool s_IsChanging;
static bool s_IsOpening;
static int s_Index;
// Where the cursor was on each page
static int s_Indexes[PAGE_COUNT];
// The row waits for a new key or button.
static bool s_IsWaiting;
static int s_WaitedSteps;
// The open list of options, and which of them is marked and which one is at the top
static bool s_IsListOpen;
static int s_ListIndex, s_ListTop, s_ListCount;
static float s_ListPlace;
static bool s_WasPressed;

static const char *Get(const Text &text)
{
    return text.in[Language_Get()];
}

// The image with the English patch in it has no Japanese to change to, so the first row is left out.
static const Page s_EnglishSystemPage = {{{"システム", "System"}}, s_SystemRows + 1, COUNT(s_SystemRows) - 1};

static const Page &GetPage()
{
    const bool isEnglishOnly = Language_Get() == LANGUAGE_ENGLISH && !GameData_HasBothLanguages();
    return s_Page == PAGE_SYSTEM && isEnglishOnly ? s_EnglishSystemPage : s_Pages[s_Page];
}

// More than fits below each other, so it is a table.
static bool IsTable()
{
    return s_Page == PAGE_KEYS || s_Page == PAGE_BUTTONS;
}

static int GetTableRows()
{
    return (GetPage().rowCount + COLUMNS - 1) / COLUMNS;
}

// The way back is as high as the others.
static float GetCellHeight()
{
    return TABLE_HEIGHT / (float)(GetTableRows() + 1);
}

static bool IsUsable(const Row &row)
{
    if (row.kind != KIND_CHOICE)
        return true;
    switch (row.target) {
    case SETTING_LANGUAGE:
        return GameData_HasBothLanguages() != 0;
    case SETTING_SIZE:
        return Settings_Get(SETTING_WINDOW) != WINDOW_BORDERLESS;
    case SETTING_VSYNC:
    case SETTING_RATE:
    case SETTING_PRESET:
    case SETTING_SMOOTHS_EDGES:
    case SETTING_SMOOTHS_DISTANCE:
    case SETTING_SHARPENS:
    case SETTING_REDRAWS_MOVIES:
    case SETTING_SHAPE:
    case SETTING_PLAIN_FRAME:
    case SETTING_SCALE:
        return Hardware_IsOn();
    }
    return true;
}

static bool IsInput(const Row &row)
{
    return row.kind == KIND_KEY || row.kind == KIND_BUTTON;
}

// Left and right change it.
static bool HasSides(const Row &row)
{
    return row.kind == KIND_CHOICE || row.kind == KIND_BAR;
}

static bool HasValue(const Row &row)
{
    return HasSides(row) || IsInput(row);
}

static int GetParent(int page)
{
    return page == PAGE_MAIN ? PAGE_NONE : page == PAGE_FILES ? PAGE_SYSTEM : page >= PAGE_KEYS && page <= PAGE_GAMEPAD ? PAGE_CONTROLS : PAGE_MAIN;
}

static PlatformDevice GetDevice(const Row &row)
{
    return row.kind == KIND_KEY ? PLATFORM_DEVICE_KEYBOARD : PLATFORM_DEVICE_GAMEPAD;
}

// First the options every machine has, then those of this one.
static bool GetOption(const Row &row, int index, int *value, char *name, int size)
{
    if (index < row.optionCount) {
        *value = row.options[index].value;
        snprintf(name, size, "%s", Get(row.options[index].name));
        return true;
    }
    return Platform_GetChoice(row.target, index - row.optionCount, value, name, size);
}

static int CountOptions(const Row &row)
{
    char text[MAX_TEXT];
    int count = 0, value;
    while (GetOption(row, count, &value, text, sizeof(text)))
        count++;
    return count;
}

static bool HasList(const Row &row)
{
    return row.kind == KIND_CHOICE && CountOptions(row) >= FEWEST_OPTIONS;
}

static int FindOption(const Row &row, char *name, int size, int *count)
{
    const int now = Settings_Get((SettingId)row.target);
    int found = -1;
    int i, value;
    char text[MAX_TEXT];
    for (i = 0; GetOption(row, i, &value, text, sizeof(text)); i++) {
        if (value == now) {
            found = i;
            if (name)
                snprintf(name, size, "%s", text);
        }
    }
    *count = i;
    if (found < 0 && name) {
        // Written into the file by hand, or a monitor or sound device that is not there today
        static const Text other = {{"カスタム", "Custom"}};
        snprintf(name, size, "%s", Get(other));
    }
    return found;
}

// The name of the row and its value
static const char *const s_InstallParts[] = {"opt_cgr_07", "opt_stg_07"};

static const int LIGHT_PICTURE = 0x134000C;

static void ShowParts(OptionMenu *menu, const char *const *names, int count, bool isShown)
{
    for (int i = 0; i < count; i++)
        Layout_ShowPartImageNamed(&menu->layout, names[i], isShown);
}

// The pictures of the page before leave, and those of the next one come with the same movement.
static void ShowPage(OptionMenu *menu)
{
    const bool isOwn = s_Page == PAGE_NONE;
    ShowParts(menu, s_OwnParts, COUNT(s_OwnParts), isOwn);
    ShowParts(menu, s_InstallParts, COUNT(s_InstallParts), false);
    ShowParts(menu, s_HelpParts, COUNT(s_HelpParts), isOwn || HasValue(GetPage().rows[0]));
    for (int i = 0; i < ROWS; i++)
        Layout_ShowPartImageNamed(&menu->layout, g_OptionBgParts[i], isOwn || (!IsTable() && i < GetPage().rowCount));
    Layout_ShowPartImageNamed(&menu->layout, g_OptionBgParts[BACK_ROW], isOwn || !IsTable());
    // The light behind the chosen row
    // Shown again it has its first picture, not the one that the game gave it.
    if (!isOwn && IsTable())
        Layout_ShowPartImageNamed(&menu->layout, g_OptionMenuShar32x3201Part, false);
    else
        Layout_SetPartNamed(&menu->layout, g_OptionMenuShar32x3201Part, LIGHT_PICTURE);
    menu->helpChars = 0;
}

static void GoTo(OptionMenu *menu, int page)
{
    s_NextPage = page;
    s_IsChanging = true;
    s_IsOpening = false;
    Layout_PlayMotion(&menu->layout, 1, 1, 0);
}

static void PlaceCursor(OptionMenu *menu)
{
    const int count = GetPage().rowCount;
    menu->cursor = s_Index == count || IsTable() ? BACK_ROW : s_Index;
}

static void Change(OptionMenu *menu)
{
    if (!Layout_IsMotionStop(&menu->layout))
        return;
    if (s_IsOpening) {
        s_IsChanging = false;
        return;
    }
    if (s_Page != PAGE_NONE)
        s_Indexes[s_Page] = s_Index;
    // Back on a page the cursor is where it was; a new one begins at the top.
    s_Index = s_Page != PAGE_NONE && GetParent(s_Page) == s_NextPage && s_NextPage != PAGE_NONE ? s_Indexes[s_NextPage] : 0;
    s_Page = s_NextPage;
    if (s_Page == PAGE_NONE)
        menu->cursor = PC_SETTINGS_ROW;
    else
        PlaceCursor(menu);
    ShowPage(menu);
    Layout_PlayMotion(&menu->layout, 0, 1, 0);
    s_IsOpening = true;
}

void PcSettings_Start(OptionMenu *menu)
{
    s_Page = PAGE_NONE;
    s_IsChanging = false;
    s_IsWaiting = s_IsListOpen = false;
    ShowParts(menu, s_InstallParts, COUNT(s_InstallParts), false);
}

void PcSettings_Open(OptionMenu *menu)
{
    Se_Play(SE_CONFIRM);
    GoTo(menu, PAGE_MAIN);
}

// The texts are loaded all over the game, so the other language needs a new start. It goes on in the same place.
static void ChangeLanguage()
{
    const bool isOther = GameData_HasBothLanguages() && Settings_Get(SETTING_LANGUAGE) != Language_Get();
    if (isOther && !(QuickSave_SaveForRestart() && Platform_Restart()))
        Notice_Show(s_NextStart);
}

static void Leave(OptionMenu *menu)
{
    Settings_Save();
    if (s_Page == PAGE_SYSTEM)
        ChangeLanguage();
    GoTo(menu, GetParent(s_Page));
}

static void GetRowPlace(OptionMenu *menu, int row, Vec2 *place, LayoutColor *color)
{
    const int part = Layout_FindPart(&menu->layout, g_OptionBgParts[row]);
    Layout_GetPartPos(&menu->layout, part, place);
    *color = Layout_GetPartColor(&menu->layout, part);
}

// All of them from the top on, and the one at the bottom
static void ReportRows(OptionMenu *menu, int count)
{
    MenuRows rows = {-WIDEST, WIDEST, HALF_ROW, count + 1, {0}};
    for (int i = 0; i <= count; i++) {
        LayoutColor color;
        Vec2 place;
        GetRowPlace(menu, i == count ? BACK_ROW : i, &place, &color);
        rows.middles[i] = place.y + TEXT_BELOW_ROW;
    }
    MenuPointer_ReportRows(&rows);
}

void PcSettings_ReportRows(OptionMenu *menu)
{
    ReportRows(menu, ROWS);
}

// Goes to a cell of the table. Below the last row is the way back, which is as wide as both columns.
static int GetCell(int column, int row)
{
    const int rows = GetTableRows();
    if (row == rows)
        return GetPage().rowCount;
    return column * rows + row;
}

static void MoveInTable(OptionMenu *menu)
{
    static int column;
    const int rows = GetTableRows();
    const int old = s_Index;
    const bool isBack = s_Index == GetPage().rowCount;
    int row = isBack ? rows : s_Index % rows;
    if (!isBack)
        column = s_Index / rows;
    const MenuGrid shape = {TABLE_LEFT, TABLE_TOP, TABLE_WIDTH, GetCellHeight(), COLUMNS, rows + 1, 0, 0};
    MenuPointer_ReportGrid(&shape, column, row);
    if (MenuInput_IsDownPressed(false))
        row = (row + 1) % (rows + 1);
    else if (MenuInput_IsUpPressed(false))
        row = (row + rows) % (rows + 1);
    else if (MenuInput_IsDownRepeat(false) && row < rows)
        row++;
    else if (MenuInput_IsUpRepeat(false) && row > 0)
        row--;
    else if (MenuInput_IsLeftPressed(false) || MenuInput_IsRightPressed(false))
        column = (column + 1) % COLUMNS;
    s_Index = GetCell(column, row);
    if (old == s_Index)
        return;
    Se_Play(SE_CURSOR);
    menu->helpChars = 0;
}

static void Move(OptionMenu *menu)
{
    if (IsTable()) {
        MoveInTable(menu);
        PlaceCursor(menu);
        return;
    }
    const int count = GetPage().rowCount + 1;
    const int old = s_Index;
    int moved;
    MenuPointer_ReportList(&s_Pages[s_Page], s_Index, count, s_Index, count);
    ReportRows(menu, count - 1);
    if (s_Index < count - 1 && HasSides(GetPage().rows[s_Index]) && !HasList(GetPage().rows[s_Index]))
        MenuPointer_ReportSides(VALUE_LEFT, VALUE_MIDDLE);
    if (MenuInput_IsDownPressed(false))
        s_Index = (s_Index + 1) % count;
    else if (MenuInput_IsUpPressed(false))
        s_Index = (s_Index + count - 1) % count;
    else if (MenuInput_IsDownRepeat(false) && s_Index < count - 1)
        s_Index++;
    else if (MenuInput_IsUpRepeat(false) && s_Index > 0)
        s_Index--;
    moved = old != s_Index;
    if (moved) {
        Se_Play(SE_CURSOR);
        menu->helpChars = 0;
    }
    PlaceCursor(menu);
}

struct Preset {
    PresetKind kind;
    int scale, rate, smoothsEdges, smoothsDistance;
};

static const Preset s_PresetValues[] = {
    {PRESET_LOW, 2, 30, 0, 0},
    {PRESET_MEDIUM, 3, 60, 0, 0},
    {PRESET_HIGH, 0, 60, 0, 0},
    {PRESET_ULTRA, 0, 60, 1, 1},
};

static void UsePreset(int kind)
{
    for (int i = 0; i < COUNT(s_PresetValues); i++) {
        const Preset &preset = s_PresetValues[i];
        if (preset.kind != kind)
            continue;
        Settings_Set(SETTING_SCALE, preset.scale);
        Settings_Set(SETTING_RATE, preset.rate);
        Settings_Set(SETTING_SMOOTHS_EDGES, preset.smoothsEdges);
        Settings_Set(SETTING_SMOOTHS_DISTANCE, preset.smoothsDistance);
    }
}

// The one whose options are all chosen now, however that came about
static void FindPreset()
{
    int kind = PRESET_OWN;
    for (int i = 0; i < COUNT(s_PresetValues); i++) {
        const Preset &preset = s_PresetValues[i];
        if (Settings_Get(SETTING_SCALE) == preset.scale && Settings_Get(SETTING_RATE) == preset.rate &&
            Settings_Get(SETTING_SMOOTHS_EDGES) == preset.smoothsEdges &&
            Settings_Get(SETTING_SMOOTHS_DISTANCE) == preset.smoothsDistance)
            kind = preset.kind;
    }
    if (Settings_Get(SETTING_PRESET) != kind)
        Settings_Set(SETTING_PRESET, kind);
}

static void NoteChange(const Row &row)
{
    if (row.target == SETTING_PRESET)
        UsePreset(Settings_Get(SETTING_PRESET));
    else
        FindPreset();
    if (row.target == SETTING_TELLS_UPDATES && Settings_Get(SETTING_TELLS_UPDATES))
        UpdateNotice_Ask();
}

static void Choose(const Row &row, int index)
{
    char name[MAX_TEXT];
    int value;
    if (!GetOption(row, index, &value, name, sizeof(name)))
        return;
    Settings_Set((SettingId)row.target, value);
    NoteChange(row);
}

static int GetListRows()
{
    return s_ListCount < LIST_ROWS ? s_ListCount : LIST_ROWS;
}

static float GetListRow()
{
    const float room = (LIST_BOTTOM - LIST_TOP) / (float)GetListRows();
    return room < LIST_ROW ? room : LIST_ROW;
}

static void ScrollList()
{
    if (s_ListIndex < s_ListTop)
        s_ListTop = s_ListIndex;
    if (s_ListIndex >= s_ListTop + LIST_ROWS)
        s_ListTop = s_ListIndex - LIST_ROWS + 1;
}

// The chosen option appears where the row shows it, if there is room.
static void OpenList(OptionMenu *menu, const Row &row)
{
    LayoutColor color;
    Vec2 place;
    s_ListIndex = FindOption(row, 0, 0, &s_ListCount);
    if (s_ListIndex < 0)
        s_ListIndex = 0;
    s_ListTop = 0;
    ScrollList();
    GetRowPlace(menu, menu->cursor, &place, &color);
    s_ListPlace = place.y + TEXT_BELOW_ROW - GetListRow() * ((float)(s_ListIndex - s_ListTop) + 0.5f);
    if (s_ListPlace + GetListRow() * (float)GetListRows() > LIST_BOTTOM)
        s_ListPlace = LIST_BOTTOM - GetListRow() * (float)GetListRows();
    if (s_ListPlace < LIST_TOP)
        s_ListPlace = LIST_TOP;
    s_IsListOpen = true;
    s_WasPressed = true;
    Se_Play(SE_CONFIRM);
}

static bool IsClickedBeside()
{
    PlatformPointer pointer;
    Platform_GetPointer(&pointer);
    if (!IsTable() && !s_IsListOpen)
        Wide_FollowMenu(&pointer);
    const bool isClicked = pointer.isPressed && !s_WasPressed;
    s_WasPressed = pointer.isPressed != 0;
    return isClicked && (pointer.x < LIST_LEFT || pointer.x >= LIST_RIGHT || pointer.y < s_ListPlace ||
        pointer.y >= s_ListPlace + GetListRow() * (float)GetListRows());
}

static void UseList(const Row &row)
{
    MenuRows rows = {LIST_LEFT, LIST_RIGHT, GetListRow() / 2, GetListRows(), {0}};
    const int old = s_ListIndex;
    for (int i = 0; i < rows.count; i++)
        rows.middles[i] = s_ListPlace + GetListRow() * ((float)i + 0.5f);
    MenuPointer_ReportList(&s_ListIndex, s_ListIndex, s_ListCount, s_ListIndex - s_ListTop, rows.count);
    MenuPointer_ReportRows(&rows);
    if (MenuInput_IsCrossPressed(true)) {
        s_IsListOpen = false;
    } else if (IsClickedBeside()) {
        Se_Play(SE_CANCEL);
        s_IsListOpen = false;
    } else if (MenuInput_IsCirclePressed(SE_CONFIRM)) {
        Choose(row, s_ListIndex);
        s_IsListOpen = false;
    } else if (MenuInput_IsDownPressed(false)) {
        s_ListIndex = (s_ListIndex + 1) % s_ListCount;
    } else if (MenuInput_IsUpPressed(false)) {
        s_ListIndex = (s_ListIndex + s_ListCount - 1) % s_ListCount;
    } else if (MenuInput_IsDownRepeat(false) && s_ListIndex < s_ListCount - 1) {
        s_ListIndex++;
    } else if (MenuInput_IsUpRepeat(false) && s_ListIndex > 0) {
        s_ListIndex--;
    }
    if (old != s_ListIndex)
        Se_Play(SE_CURSOR);
    ScrollList();
}

static void ChangeChoice(const Row &row, int way)
{
    int count;
    const int index = FindOption(row, 0, 0, &count);
    if (count < 2) {
        Se_Play(SE_REFUSED);
        return;
    }
    Choose(row, index < 0 ? 0 : (index + way + count) % count);
    Se_Play(SE_CURSOR);
}

static void ChangeBar(const Row &row, int way)
{
    const int old = Settings_Get((SettingId)row.target);
    const int step = row.optionCount / BAR_STEPS;
    int value = old + way * step;
    value = value < 0 ? 0 : value > row.optionCount ? row.optionCount : value;
    if (value == old)
        return;
    Settings_Set((SettingId)row.target, value);
    Se_Play(way < 0 ? SE_LESS : SE_MORE);
    if (row.target == SETTING_VIBRATION)
        Platform_Vibrate(1.0f, 200);
}

static void ChangeValue(OptionMenu *menu, const Row &row)
{
    const bool isBar = row.kind == KIND_BAR;
    const bool isLeft = MenuInput_IsLeftPressed(false) || (isBar && MenuInput_IsLeftRepeat(false));
    const bool isRight = !isLeft && (MenuInput_IsRightPressed(false) || (isBar && MenuInput_IsRightRepeat(false)));
    const int way = isLeft ? -1 : isRight ? 1 : 0;
    if (!way)
        return;
    if (!IsUsable(row)) {
        Se_Play(SE_REFUSED);
        if (row.target == SETTING_LANGUAGE)
            Notice_Show(s_OneLanguage);
        return;
    }
    Layout_PlayMotion(&menu->layoutB0, isLeft ? 0 : 1, 1, 0);
    if (isBar)
        ChangeBar(row, way);
    else
        ChangeChoice(row, way);
}

static void Reset()
{
    const Page &page = GetPage();
    for (int i = 0; i < page.rowCount; i++) {
        const Row &row = page.rows[i];
        if (HasValue(row) && row.target != SETTING_LANGUAGE)
            Settings_Set((SettingId)row.target, Settings_GetDefault((SettingId)row.target));
    }
    FindPreset();
    Se_Play(SE_CONFIRM);
}

static void Confirm(OptionMenu *menu, const Row &row)
{
    if (IsTable() && HasSides(row)) {
        ChangeChoice(row, 1);
    } else if (HasList(row)) {
        if (IsUsable(row))
            OpenList(menu, row);
        else
            Se_Play(SE_REFUSED);
    } else if (row.kind == KIND_PAGE) {
        Se_Play(SE_CONFIRM);
        GoTo(menu, row.target);
    } else if (row.kind == KIND_FOLDER) {
        Se_Play(SE_CONFIRM);
        Platform_ShowFolder((PlatformFolder)row.target);
    } else if (row.kind == KIND_IMPORT || row.kind == KIND_EXPORT) {
        Se_Play(SE_CONFIRM);
        if (row.kind == KIND_IMPORT)
            PspSave_Import();
        else
            PspSave_Export();
    } else if (row.kind == KIND_REPORT) {
        Se_Play(SE_CONFIRM);
        Notice_Show(Report_Make() ? s_Reported : s_NotReported);
    } else if (IsInput(row)) {
        Se_Play(SE_CONFIRM);
        s_IsWaiting = true;
        s_WaitedSteps = 0;
        Platform_StartCapture(GetDevice(row));
    }
}

// Whatever had the new key gets the old one, so that nothing is left without.
static void Assign(const Page &page, const Row &row, int code)
{
    const int old = Settings_Get((SettingId)row.target);
    for (int i = 0; i < page.rowCount; i++) {
        if (Settings_Get((SettingId)page.rows[i].target) == code)
            Settings_Set((SettingId)page.rows[i].target, old);
    }
    Settings_Set((SettingId)row.target, code);
}

static void WaitForInput()
{
    const int code = Platform_GetCaptured();
    s_WaitedSteps++;
    if (!code)
        return;
    s_IsWaiting = false;
    Se_Play(code > 0 ? SE_CONFIRM : SE_CANCEL);
    if (code > 0)
        Assign(GetPage(), GetPage().rows[s_Index], code);
}

bool PcSettings_Update(OptionMenu *menu)
{
    if (s_IsChanging) {
        Change(menu);
        return true;
    }
    if (s_Page == PAGE_NONE)
        return false;
    if (s_IsWaiting) {
        WaitForInput();
        return true;
    }
    if (s_IsListOpen) {
        UseList(GetPage().rows[s_Index]);
        return true;
    }
    Move(menu);
    if (MenuInput_IsCrossPressed(true)) {
        Leave(menu);
    } else if (s_Index == GetPage().rowCount) {
        if (MenuInput_IsCirclePressed(SE_CONFIRM))
            Leave(menu);
    } else if (MenuInput_IsCirclePressed(-1)) {
        Confirm(menu, GetPage().rows[s_Index]);
    } else if (HasValue(GetPage().rows[0]) && MenuInput_IsSquarePressed(false)) {
        Reset();
    } else if (!IsTable() && HasSides(GetPage().rows[s_Index])) {
        ChangeValue(menu, GetPage().rows[s_Index]);
    }
    return true;
}

// Texts fade in and out with the row they stand on.
static unsigned int GetColor(unsigned int color, const LayoutColor &like)
{
    return color | (unsigned int)like.rgba[3] << 24;
}

// The font has all characters as wide as kanji. Latin letters and digits look better closer together.
static int GetAdvance(const char *text, int size)
{
    return (unsigned char)*text < 0x80 ? size * 5 / 8 : size;
}

static const char *GetNext(const char *text)
{
    do
        text++;
    while ((*text & 0xC0) == 0x80);
    return text;
}

static int GetWidth(const char *text, int size)
{
    int width = 0;
    for (; *text; text = GetNext(text))
        width += GetAdvance(text, size);
    return width;
}

static void WriteWithGameFont(OptionMenu *menu, float x, float y, int size, unsigned int color, const char *text, bool isCentred,
    float widest, int priority)
{
    const int width = GetWidth(text, size);
    float part = 1.0f;
    if (isCentred && width > widest)
        part = widest / width;
    if (isCentred)
        x -= width * part / 2;
    if (!(color >> 24))
        return;
    while (*text) {
        const int advance = GetAdvance(text, size);
        const char *end = text;
        char piece[MAX_TEXT], converted[MAX_TEXT];
        Vec2 place, scale;
        int count = 0;
        while (*end && GetAdvance(end, size) == advance) {
            end = GetNext(end);
            count++;
        }
        snprintf(piece, sizeof(piece), "%.*s", (int)(end - text), text);
        GameText_Convert(piece, converted, sizeof(converted));
        place.x = x;
        place.y = y;
        scale.x = (int)(advance * part);
        scale.y = size;
        Layout_DrawText(&menu->layout, &place, &scale, converted, color, 0, priority);
        x += count * (int)(advance * part);
        text = end;
    }
}

static LabelSize GetLabelSize(int size)
{
    return size == TITLE_SIZE ? LABEL_TITLE : size == SMALL_SIZE ? LABEL_SMALL : LABEL_NORMAL;
}

// How many characters from here on are in the same font
static int CountRun(const char *text, bool *isLabel)
{
    int count = 0;
    *isLabel = LabelText_Has(*text);
    while (text[count] && LabelText_Has(text[count]) == *isLabel)
        count++;
    return count;
}

static float GetNameWidth(const char *text, int size)
{
    float width = 0;
    while (*text) {
        char piece[MAX_TEXT];
        bool isLabel;
        const int count = CountRun(text, &isLabel);
        snprintf(piece, sizeof(piece), "%.*s", count, text);
        for (int i = 0; isLabel && i < count; i++)
            width += LabelText_GetAdvance(GetLabelSize(size), piece[i]);
        width += isLabel ? 0 : (float)GetWidth(piece, size) + SYMBOL_GAP;
        text += count;
    }
    return width;
}

// The game's own options have upright capitals in English. The x of a resolution stays small.
static void WriteName(OptionMenu *menu, float x, float y, int size, unsigned int color, const char *text, bool isCentred,
    float widest = VALUE_WIDTH, int priority = TEXT_PRIORITY)
{
    char name[MAX_TEXT];
    float width, part;
    if (Language_Get() != LANGUAGE_ENGLISH) {
        WriteWithGameFont(menu, x, y, size, color, text, isCentred, widest, priority);
        return;
    }
    if (!(color >> 24))
        return;
    snprintf(name, sizeof(name), "%s", text);
    for (char *at = name; *at; at++) {
        const bool isTimes = *at == 'x' && at > name && at[-1] >= '0' && at[-1] <= '9';
        if (*at >= 'a' && *at <= 'z' && !isTimes)
            *at += 'A' - 'a';
    }
    width = GetNameWidth(name, size);
    part = isCentred && width > widest ? widest / width : 1.0f;
    if (isCentred)
        x -= width * part / 2;
    for (const char *at = name; *at;) {
        bool isLabel;
        const int count = CountRun(at, &isLabel);
        if (isLabel) {
            x = LabelText_Draw(&menu->layout, x, y, GetLabelSize(size), color, at, count, part, priority);
        } else {
            char piece[MAX_TEXT];
            snprintf(piece, sizeof(piece), "%.*s", count, at);
            WriteWithGameFont(menu, x, y, size, color, piece, false, widest, priority);
            x += (GetWidth(piece, size) + SYMBOL_GAP) * part;
        }
        at += count;
    }
}

static void DrawBar(OptionMenu *menu, float y, unsigned int color, int filled)
{
    for (int i = 0; i < filled; i++) {
        Surface *piece = &menu->surfaces430[i];
        piece->flags &= ~SURFACE_HIDDEN;
        piece->color = color;
        piece->pos.x = BAR_LEFT + i * BAR_STEP;
        piece->pos.y = y + BAR_BELOW_ROW;
        piece->Draw();
        piece->flags |= SURFACE_HIDDEN;
    }
}

static void GetValueText(const Row &row, char *text, int size)
{
    int count;
    if (!IsInput(row))
        FindOption(row, text, size, &count);
    else if (s_IsWaiting && &row == &GetPage().rows[s_Index])
        snprintf(text, size, "%s", s_WaitedSteps / BLINK_STEPS % 2 ? "" : Get(s_WaitText));
    else
        Platform_GetInputName(GetDevice(row), Settings_Get((SettingId)row.target), text, size);
}

static void DrawValue(OptionMenu *menu, const Row &row, float y, unsigned int color)
{
    char text[MAX_TEXT];
    if (row.kind == KIND_BAR) {
        const int value = Settings_Get((SettingId)row.target);
        DrawBar(menu, y, color, value * BAR_STEPS / row.optionCount);
        snprintf(text, sizeof(text), "%d", value * BAR_STEPS / row.optionCount);
        WriteName(menu, NUMBER_MIDDLE, y + TEXT_BELOW_ROW, TEXT_SIZE, color, text, true);
        return;
    }
    GetValueText(row, text, sizeof(text));
    WriteName(menu, VALUE_MIDDLE, y + TEXT_BELOW_ROW, TEXT_SIZE, color, text, true);
}

static void DrawHelp(OptionMenu *menu, const char *help, const LayoutColor &like)
{
    char shown[MAX_TEXT];
    char *end = shown;
    // One more character with every step, as in the options.
    snprintf(shown, sizeof(shown), "%s", help);
    for (int i = 0; *end && i <= menu->helpChars; i++)
        end = (char *)GetNext(end);
    *end = 0;
    menu->helpChars++;
    WriteWithGameFont(menu, HELP_LEFT, HELP_TOP, TEXT_SIZE, GetColor(COLOR_WHITE, like), shown, false, VALUE_WIDTH, TEXT_PRIORITY);
}

const char *PcSettings_GetRowHelp(void)
{
    static const Text help = {{"ＰＣ版の設定を変更します", "Settings of the PC version."}};
    static char converted[MAX_TEXT];
    GameText_Convert(Get(help), converted, sizeof(converted));
    return converted;
}

bool PcSettings_IsOpen(void)
{
    return s_Page != PAGE_NONE;
}

void PcSettings_DrawRow(OptionMenu *menu)
{
    const bool isChosen = menu->cursor == PC_SETTINGS_ROW;
    LayoutColor like;
    Vec2 place;
    if (s_Page != PAGE_NONE)
        return;
    GetRowPlace(menu, PC_SETTINGS_ROW, &place, &like);
    WriteName(menu, place.x + BY_LANGUAGE(LABEL_LEFT, ENGLISH_LABEL_LEFT), place.y + TEXT_BELOW_ROW, TEXT_SIZE,
        GetColor(isChosen ? COLOR_CHOSEN : COLOR_WHITE, like),
        Get(s_Pages[PAGE_MAIN].name), false);
}

// Points down, or up when half its height is negative
static void DrawArrow(OptionMenu *menu, float x, float y, float half, unsigned int color, int priority)
{
    TexColorVertex corners[3];
    memset(corners, 0, sizeof(corners));
    corners[0].x = x - HALF_ARROW;
    corners[1].x = x + HALF_ARROW;
    corners[2].x = x;
    corners[0].y = corners[1].y = y - half / 2;
    corners[2].y = y + half;
    corners[0].color = corners[1].color = corners[2].color = color;
    Gfx_DrawTriangle(0.0f, 0.0f, corners, 0, 0, -1, Layout_GetLayer(&menu->layout), priority);
}

static bool IsBehindList(float top)
{
    return s_IsListOpen && top + 2 * HALF_ROW > s_ListPlace && top < s_ListPlace + GetListRow() * (float)GetListRows();
}

static void DrawRows(OptionMenu *menu)
{
    const Page &page = GetPage();
    for (int i = 0; i < page.rowCount; i++) {
        const Row &row = page.rows[i];
        const bool isChosen = menu->cursor == i;
        const bool isUsable = IsUsable(row);
        LayoutColor like;
        Vec2 place;
        unsigned int color, valueColor;
        GetRowPlace(menu, i, &place, &like);
        color = GetColor(isChosen ? COLOR_CHOSEN : isUsable ? COLOR_WHITE : COLOR_OFF, like);
        valueColor = GetColor(isChosen ? COLOR_CHOSEN : isUsable ? COLOR_VALUE : COLOR_OFF, like);
        WriteName(menu, place.x + LABEL_LEFT, place.y + TEXT_BELOW_ROW, TEXT_SIZE, color, Get(row.name), false);
        // Texts are drawn in front of everything, so those behind the open list have to go.
        if (IsBehindList(place.y))
            continue;
        if (HasValue(row))
            DrawValue(menu, row, place.y, valueColor);
        if (HasList(row))
            DrawArrow(menu, OPEN_ARROW, place.y + TEXT_BELOW_ROW, HALF_ARROW, valueColor, TEXT_PRIORITY);
    }
}

static void DrawBox(OptionMenu *menu, float left, float top, float right, float bottom, unsigned int color, int priority)
{
    TexColorVertex corners[4];
    memset(corners, 0, sizeof(corners));
    for (int i = 0; i < 4; i++) {
        corners[i].color = color;
        corners[i].x = i % 2 ? right : left;
        corners[i].y = i / 2 ? bottom : top;
    }
    Gfx_DrawPoly(corners, 0.0f, 0.0f, 0, 0, -1, Layout_GetLayer(&menu->layout), priority);
}

static void DrawCell(OptionMenu *menu, int index, const LayoutColor &like)
{
    const bool isChosen = s_Index == index;
    const bool isBack = index == GetPage().rowCount;
    const int row = isBack ? GetTableRows() : index % GetTableRows();
    const float left = TABLE_LEFT + (float)(isBack ? 0 : index / GetTableRows()) * TABLE_WIDTH;
    const float right = left + (isBack ? COLUMNS : 1) * TABLE_WIDTH;
    const float top = TABLE_TOP + (float)row * GetCellHeight();
    const float middle = top + GetCellHeight() / 2;
    const int textPriority = LIST_TEXT_PRIORITY - Layout_GetPartPriority(&menu->layout, 0);
    const unsigned int color = GetColor(isChosen ? COLOR_CHOSEN : COLOR_WHITE, like);
    const unsigned int box = isChosen ? COLOR_LIST_BORDER : COLOR_CELL;
    char text[MAX_TEXT];
    DrawBox(menu, left + CELL_GAP, top + CELL_GAP, right - CELL_GAP, top + GetCellHeight() - CELL_GAP,
        (box & 0xFFFFFF) | (box >> 24) * like.rgba[3] / 255 << 24, LIST_TEXT_PRIORITY - 1);
    if (isBack) {
        WriteName(menu, (left + right) / 2, middle, SMALL_SIZE, color, Get(s_BackText), true, LIST_TEXT, textPriority);
        return;
    }
    WriteName(menu, left + CELL_TEXT, middle, SMALL_SIZE, color, Get(GetPage().rows[index].name), false, LIST_TEXT, textPriority);
    GetValueText(GetPage().rows[index], text, sizeof(text));
    WriteName(menu, left + CELL_VALUE, middle, SMALL_SIZE, isChosen ? color : GetColor(COLOR_VALUE, like), text, true, CELL_VALUE_WIDTH, textPriority);
}

static void DrawTable(OptionMenu *menu, const LayoutColor &like)
{
    WidePlace middle(LABEL_MENU_MIDDLE);
    for (int i = 0; i <= GetPage().rowCount; i++)
        DrawCell(menu, i, like);
}

static void DrawList(OptionMenu *menu, const Row &row)
{
    WidePlace middle(LABEL_MENU_MIDDLE);
    const float bottom = s_ListPlace + GetListRow() * (float)GetListRows();
    const float marked = s_ListPlace + GetListRow() * (float)(s_ListIndex - s_ListTop);
    const int textPriority = LIST_TEXT_PRIORITY - Layout_GetPartPriority(&menu->layout, 0);
    int count;
    const int now = FindOption(row, 0, 0, &count);
    DrawBox(menu, LIST_LEFT - LIST_BORDER, s_ListPlace - LIST_BORDER, LIST_RIGHT + LIST_BORDER, bottom + LIST_BORDER,
        COLOR_LIST_BORDER, LIST_TEXT_PRIORITY - 1);
    DrawBox(menu, LIST_LEFT, s_ListPlace, LIST_RIGHT, bottom, COLOR_LIST | 0xFF000000, LIST_TEXT_PRIORITY - 1);
    DrawBox(menu, LIST_LEFT, marked, LIST_RIGHT, marked + GetListRow(), COLOR_LIST_BORDER, LIST_TEXT_PRIORITY - 1);
    for (int i = 0; i < GetListRows(); i++) {
        const int index = s_ListTop + i;
        const float y = s_ListPlace + GetListRow() * ((float)i + 0.5f);
        const unsigned int color = index == s_ListIndex ? COLOR_CHOSEN : index == now ? COLOR_VALUE : COLOR_WHITE;
        char name[MAX_TEXT];
        int value;
        if (!GetOption(row, index, &value, name, sizeof(name)))
            break;
        WriteName(menu, (LIST_LEFT + LIST_RIGHT) / 2, y, GetListRow() < SMALL_ROW ? SMALL_SIZE : TEXT_SIZE, color | 0xFF000000, name, true, LIST_TEXT, textPriority);
        if ((i == 0 && s_ListTop > 0) || (i == GetListRows() - 1 && index < s_ListCount - 1))
            DrawArrow(menu, LIST_ARROW, y, i ? HALF_ARROW : -HALF_ARROW, color | 0xFF000000, LIST_TEXT_PRIORITY);
    }
}

// The English patch puts the row of the data install far outside the picture, but here it is needed.
static void BringBackRow(OptionMenu *menu)
{
    Layout *layout = &menu->layout;
    if (Language_Get() != LANGUAGE_ENGLISH || !layout->mob)
        return;
    const RenderTask &above = layout->mob->layout->tasks[Layout_FindPart(layout, g_OptionBgParts[PC_SETTINGS_ROW - 1])];
    RenderTask &row = layout->mob->layout->tasks[Layout_FindPart(layout, g_OptionBgParts[PC_SETTINGS_ROW])];
    row.position[0] = above.position[0];
    row.matrix.m[12] = above.matrix.m[12];
}

bool PcSettings_Draw(OptionMenu *menu)
{
    LayoutColor like;
    Vec2 place;
    BringBackRow(menu);
    if (s_Page == PAGE_NONE)
        return false;
    GetRowPlace(menu, BACK_ROW, &place, &like);
    if (IsTable() || menu->cursor == BACK_ROW || !HasSides(GetPage().rows[s_Index]) || HasList(GetPage().rows[s_Index]))
        Layout_SetFlags(&menu->layoutB0, g_LayoutHidden);
    Layout_Draw(&menu->layout);
    if (!IsTable())
        Layout_Draw(&menu->layoutB0);
    if (!IsTable()) {
        MenuIndicator_Draw(&menu->indicator);
        DrawRows(menu);
        WriteName(menu, place.x + LABEL_LEFT, place.y + TEXT_BELOW_ROW, TEXT_SIZE,
            GetColor(menu->cursor == BACK_ROW ? COLOR_CHOSEN : COLOR_WHITE, like), Get(s_BackText), false);
    }
    WriteName(menu, TITLE_LEFT, TITLE_TOP, TITLE_SIZE, GetColor(COLOR_WHITE, like), Get(GetPage().name), false);
    if (s_Index != GetPage().rowCount)
        DrawHelp(menu, Get(GetPage().rows[s_Index].help), like);
    // Last, because the mouse goes by the place of what was drawn last.
    if (IsTable())
        DrawTable(menu, like);
    if (s_IsListOpen)
        DrawList(menu, GetPage().rows[s_Index]);
    return true;
}
