#include "menu_pointer.h"
#include "wide.h"

#include "../platform/platform.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/pad_buttons.h"
#include "game/pad_repeat.h"

// How far apart the rows are in nearly all menus. For the others it is learned as soon as the cursor moves.
static const float USUAL_HEIGHT = 21.0f;
static const float LEAST_HEIGHT = 8.0f;
static const float MOST_HEIGHT = 80.0f;
static const int LEAST_ALPHA = 0x40;
// Its place is that of its upper left corner.
static const float HALF_INDICATOR = 8.0f;
// A menu may be busy with an animation for a moment.
static const int MOST_IDLE_STEPS = 15;
static const int MOST_PRESSES = 60;
static const int MOST_CORRECTIONS = 3;
static const int NOTHING = -1;
static const int MAX_SPOTS = 10;
// Of a click between two commands of a battle, which are not taken all the time
static const int MOST_WAITING = 8;
static const int MOST_ABSENCE = 30;

struct List {
    const void *id;
    int chosen, count, row, rows;
};

struct Mark {
    bool isThere;
    bool isOnTop;
    float x, y;
};

struct Sides {
    bool areThere;
    float left, middle;
};

struct Spot {
    float x, y, halfWidth, halfHeight;
    int button;
    bool isChoice;
};

// A picture that names a button, or one with its left and one with its right half. The numbers are those of the game.
struct Prompt {
    int image, button, otherButton;
    // Only the lower part of some, such as half for a 2
    int part;
};

// Pictures in a row, each with another tab in front
struct Tabs {
    int image, count;
};

struct ShownTabs {
    float left, width, top, bottom;
    int image, chosen, count;
};

static const Prompt PROMPTS[] = {
    {0x1320006, PAD_CIRCLE, PAD_CIRCLE}, {0x1320007, PAD_TRIANGLE, PAD_TRIANGLE}, {0x1320008, PAD_SQUARE, PAD_SQUARE}, {0x1320009, PAD_SQUARE, PAD_SQUARE},
    {0x1300005, PAD_CIRCLE, PAD_CIRCLE}, {0x1300006, PAD_TRIANGLE, PAD_TRIANGLE}, {0x1300007, PAD_SQUARE, PAD_SQUARE}, {0x1300008, PAD_SQUARE, PAD_SQUARE},
    {0x1300027, PAD_CIRCLE, PAD_CIRCLE}, {0x1300028, PAD_CROSS, PAD_CROSS},    {0x130002A, PAD_CIRCLE, PAD_CIRCLE}, {0x1350005, PAD_SQUARE, PAD_SQUARE},
    {0x1350006, PAD_SQUARE, PAD_SQUARE}, {0x1360022, PAD_SQUARE, PAD_SQUARE},   {0x1360023, PAD_SQUARE, PAD_SQUARE}, {0x1360024, PAD_R, PAD_R},
    {0x1360025, PAD_R, PAD_R},      {0x13B000E, PAD_SQUARE, PAD_SQUARE},   {0x13D002D, PAD_CROSS, PAD_CROSS},  {0x13D0084, PAD_CIRCLE, PAD_CIRCLE},
    {0x2580031, PAD_CROSS, PAD_CROSS}, {0x2EE0001, PAD_CIRCLE, PAD_CROSS}, {0x1F40024, PAD_CROSS, PAD_CIRCLE, 2},
};
static const Tabs TABS[] = {{0x135000C, 2}, {0x13D0078, 4}};
static const int TAB_PAUSE = 12;
static const int GRID_PAUSE = 3;
// A scrolling list is busy for this long at most.
static const int MOST_GRID_ABSENCE = 60;

struct Grid {
    MenuGrid shape;
    int column, row;
};

static Grid s_Grid;
static bool s_HasGrid;
static int s_WantedColumn = NOTHING, s_WantedRow;
static int s_GridPause, s_GridAbsence;
static Spot s_Prompts[MAX_SPOTS];
static int s_PromptCount;
static ShownTabs s_Tabs;
static bool s_HasTabs;
static int s_WantedTab = NOTHING;
static int s_TabPause, s_TabPresses;
static Spot s_Spots[MAX_SPOTS];
static int s_SpotCount;
// For how many steps there were no spots of a battle, and for how many a click still counts
static int s_SpotAbsence = MOST_ABSENCE;
static int s_WaitingSteps;
static bool s_IsInBattle;
static List s_List;
static int s_IdleSteps = MOST_IDLE_STEPS;
static Mark s_NewMark, s_Mark;
static Sides s_NewSides, s_Sides;
static MenuRows s_NewRows, s_Rows;
static float s_Height = USUAL_HEIGHT;
static bool s_IsHeightKnown;
// Where the symbol was for which row, to learn the height
static int s_KnownRow = NOTHING;
static float s_KnownY;
static int s_Target = NOTHING;
static bool s_HasMoved;
// Whether the entry there gets confirmed as well, and whether that happens now
static bool s_Confirms;
static bool s_IsConfirmed;
static bool s_IsSwallowed;
static int s_Presses;
static int s_Corrections;
// The way of the press in this step: -1, 1 or 0
static int s_Way;

extern "C" void Kernel_Log(const char *, ...);
static float GetSize(float value)
{
    return value < 0 ? -value : value;
}

static void Forget(void)
{
    s_Target = NOTHING;
    s_HasMoved = s_Confirms = s_IsConfirmed = false;
    s_Presses = 0;
}

void MenuPointer_ReportList(const void *list, int chosen, int count, int row, int rows)
{
    const List now = {list, chosen, count, row, rows < count ? rows : count};
    if (list != s_List.id || count != s_List.count) {
        Forget();
        s_Height = USUAL_HEIGHT;
        s_IsHeightKnown = false;
        s_KnownRow = NOTHING;
    }
    s_List = now;
    // A menu tells its list before it looks at the buttons.
    s_List.chosen += s_Way;
    s_List.row += s_Way;
    s_IdleSteps = 0;
}

void MenuPointer_ReportMark(float x, float y)
{
    if (s_NewMark.isOnTop)
        return;
    s_NewMark.isThere = true;
    s_NewMark.x = x;
    s_NewMark.y = y;
}

void MenuPointer_ReportRows(const MenuRows *rows)
{
    s_NewRows = *rows;
}

void MenuPointer_ReportSpot(float x, float y, float halfWidth, float halfHeight, int button, int isChoice)
{
    const Spot spot = {x, y, halfWidth, halfHeight, button, isChoice != 0};
    if (s_SpotCount < MAX_SPOTS)
        s_Spots[s_SpotCount++] = spot;
}

void MenuPointer_ReportBattleSpot(float x, float y, float halfWidth, float halfHeight, int button, int isChoice)
{
    Wide_MoveToSide(&x, &y);
    MenuPointer_ReportSpot(x, y, halfWidth, halfHeight, button, isChoice);
    s_IsInBattle = true;
}

void MenuPointer_ReportPicture(int image, int alpha, float left, float top, float right, float bottom)
{
    unsigned int i;
    if (alpha < LEAST_ALPHA)
        return;
    if (Wide_IsAtSides()) {
        const float oldX = (left + right) / 2, oldY = (top + bottom) / 2;
        float x = oldX, y = oldY;
        Wide_MoveToSide(&x, &y);
        left += x - oldX;
        right += x - oldX;
        top += y - oldY;
        bottom += y - oldY;
    }
    for (i = 0; i < sizeof(PROMPTS) / sizeof(PROMPTS[0]); i++) {
        if (PROMPTS[i].image == image && s_PromptCount + 1 < MAX_SPOTS) {
            const float halfHeight = (bottom - top) / (PROMPTS[i].part ? PROMPTS[i].part * 2 : 2);
            const float quarter = (right - left) / 4, y = bottom - halfHeight;
            const Spot spot = {left + quarter, y, quarter, halfHeight, PROMPTS[i].button, false};
            const Spot other = {right - quarter, y, quarter, halfHeight, PROMPTS[i].otherButton, false};
            s_Prompts[s_PromptCount++] = spot;
            s_Prompts[s_PromptCount++] = other;
        }
    }
    for (i = 0; i < sizeof(TABS) / sizeof(TABS[0]); i++) {
        const int chosen = image - TABS[i].image;
        if (chosen >= 0 && chosen < TABS[i].count) {
            const ShownTabs tabs = {left, (right - left) / TABS[i].count, top, bottom, TABS[i].image, chosen, TABS[i].count};
            s_Tabs = tabs;
            s_HasTabs = true;
        }
    }
}

void MenuPointer_ReportGrid(const MenuGrid *shape, int column, int row)
{
    s_Grid.shape = *shape;
    s_Grid.column = column;
    s_Grid.row = row;
    s_HasGrid = true;
}

void MenuPointer_ReportSides(float left, float middle)
{
    s_NewSides.areThere = true;
    s_NewSides.left = left;
    s_NewSides.middle = middle;
}

void MenuPointer_ReportIndicator(Layout *indicator)
{
    Vec2 place;
    if (!indicator->partCount || Layout_GetPartColor(indicator, 0).rgba[3] < LEAST_ALPHA)
        return;
    Layout_GetPartPos(indicator, 0, &place);
    MenuPointer_ReportMark(indicator->pos.x + place.x + HALF_INDICATOR, indicator->pos.y + place.y + HALF_INDICATOR);
}

void MenuPointer_ReportPopup(Layout *indicator)
{
    s_NewMark.isThere = false;
    MenuPointer_ReportIndicator(indicator);
    s_NewMark.isOnTop = s_NewMark.isThere;
}

// Returns whether the height is another one than before.
static bool LearnHeight(void)
{
    const float old = s_Height;
    if (s_Rows.count)
        return false;
    if (s_KnownRow != NOTHING && s_KnownRow != s_List.row) {
        const float height = GetSize(s_Mark.y - s_KnownY) / GetSize((float)(s_List.row - s_KnownRow));
        // A gap between two rows makes the way longer, so the shortest one counts.
        if (height >= LEAST_HEIGHT && height <= MOST_HEIGHT && (!s_IsHeightKnown || height < s_Height)) {
            s_Height = height;
            s_IsHeightKnown = true;
        }
    }
    s_KnownRow = s_List.row;
    s_KnownY = s_Mark.y;
    return GetSize(s_Height - old) > 1.0f;
}

// The entry under the pointer, or NOTHING. Rows go over the whole width of the picture.
static int FindEntry(const PlatformPointer *pointer)
{
    if (s_Rows.count) {
        for (int i = 0; i < s_Rows.count && pointer->x >= s_Rows.left && pointer->x < s_Rows.right; i++) {
            if (GetSize(pointer->y - s_Rows.middles[i]) <= s_Rows.halfHeight)
                return s_List.chosen - s_List.row + i;
        }
        return NOTHING;
    }
    const float way = (pointer->y - s_Mark.y) / s_Height;
    const int row = s_List.row + (int)(way < 0 ? way - 0.5f : way + 0.5f);
    if (row < 0 || row > s_List.rows)
        return NOTHING;
    // Some lists have a gap before their last row.
    return s_List.chosen - s_List.row + (row == s_List.rows ? row - 1 : row);
}

static void SetButton(PadRepeat *pad, int button, int state)
{
    pad->buttons[button].state = state;
    pad->buttons[button].time = state == PAD_PRESSED;
}

static int GetConfirmButton(const PlatformPointer *pointer)
{
    if (!s_Sides.areThere || pointer->x < s_Sides.left)
        return PAD_CIRCLE;
    return pointer->x < s_Sides.middle ? PAD_LEFT : PAD_RIGHT;
}

// Decides where to go, once the cursor stands still.
static void Follow(const PlatformPointer *pointer)
{
    const bool isNew = LearnHeight();
    if (s_HasMoved || (isNew && s_Target != NOTHING)) {
        const int entry = FindEntry(pointer);
        s_HasMoved = false;
        s_Presses = s_Corrections = 0;
        if (entry == NOTHING)
            s_Confirms = false;
        s_Target = entry;
    }
    // Rows that are not equally far apart are only right once the cursor is near. A list that scrolls moves under the pointer.
    if (s_Target == s_List.chosen && s_List.rows == s_List.count && s_Corrections < MOST_CORRECTIONS) {
        const int entry = FindEntry(pointer);
        if (entry != NOTHING && entry != s_Target) {
            s_Target = entry;
            s_Corrections++;
        }
    }
    if (s_Target == s_List.chosen) {
        s_IsConfirmed = s_Confirms;
        if (!s_Confirms)
            s_Target = NOTHING;
    }
}

// They can overlap, and then the nearest one counts.
static const Spot *FindSpot(const Spot *spots, int count, const PlatformPointer *pointer)
{
    const Spot *nearest = 0;
    float least = 0;
    int i;
    for (i = 0; i < count; i++) {
        const Spot *spot = &spots[i];
        const float x = (pointer->x - spot->x) / spot->halfWidth, y = (pointer->y - spot->y) / spot->halfHeight;
        const float way = x * x + y * y;
        if (GetSize(x) <= 1.0f && GetSize(y) <= 1.0f && (!nearest || way < least)) {
            nearest = spot;
            least = way;
        }
    }
    return nearest;
}

// A click that came a moment too early counts as soon as the battle takes the next command.
static bool IsLateClick(bool isClicked)
{
    s_SpotAbsence = s_IsInBattle ? 0 : s_SpotAbsence + 1;
    if (!s_IsInBattle) {
        s_WaitingSteps = isClicked && s_SpotAbsence < MOST_ABSENCE ? MOST_WAITING : s_WaitingSteps - (s_WaitingSteps > 0);
        return false;
    }
    const bool isLate = s_WaitingSteps > 0;
    s_IsInBattle = false;
    s_WaitingSteps = 0;
    return isLate;
}

static void UseSpots(PadRepeat *pad, const PlatformPointer *pointer, bool isClicked)
{
    const Spot *spot = FindSpot(s_Spots, s_SpotCount, pointer);
    if (spot && (isClicked || (s_HasMoved && spot->isChoice)))
        SetButton(pad, spot->button, PAD_PRESSED);
    if (isClicked && spot && spot->isChoice)
        s_IsConfirmed = true;
    s_HasMoved = false;
}

// Returns whether the pointer is on a tab.
static bool ChooseTab(const PlatformPointer *pointer)
{
    if (s_HasTabs && pointer->y >= s_Tabs.top && pointer->y < s_Tabs.bottom && pointer->x >= s_Tabs.left &&
        pointer->x < s_Tabs.left + s_Tabs.width * (float)s_Tabs.count) {
        s_WantedTab = (int)((pointer->x - s_Tabs.left) / s_Tabs.width);
        s_TabPause = s_TabPresses = 0;
        return true;
    }
    return false;
}

static void FollowTabs(PadRepeat *pad)
{
    if (s_WantedTab == NOTHING || s_TabPause-- > 0)
        return;
    if (!s_HasTabs || s_Tabs.chosen == s_WantedTab || s_TabPresses++ >= s_Tabs.count) {
        s_WantedTab = NOTHING;
        return;
    }
    SetButton(pad, s_Tabs.chosen < s_WantedTab ? PAD_R : PAD_L, PAD_PRESSED);
    s_TabPause = TAB_PAUSE;
}

static int GetWay(int from, int to, int back, int forth)
{
    return to < from ? back : forth;
}

static void UseGrid(PadRepeat *pad, const PlatformPointer *pointer, bool isClicked)
{
    const MenuGrid *shape = &s_Grid.shape;
    const float x = (pointer->x - shape->left) / shape->width, y = (pointer->y - shape->top) / shape->height;
    if ((s_HasMoved && !shape->scrolls) || isClicked) {
        const bool isInside = x >= 0 && y >= 0 && x < (float)shape->columns && y < (float)shape->rows;
        s_WantedColumn = isInside ? (int)x : NOTHING;
        s_WantedRow = (int)y;
        s_Confirms = isInside && isClicked;
        s_HasMoved = false;
        if (shape->hasPages && isClicked && y >= 0 && y < (float)shape->rows && !isInside)
            SetButton(pad, x < 0 ? PAD_L : PAD_R, PAD_PRESSED);
    }
    if (s_WantedColumn == NOTHING || s_GridPause-- > 0)
        return;
    s_GridPause = GRID_PAUSE;
    if (s_WantedColumn != s_Grid.column)
        SetButton(pad, GetWay(s_Grid.column, s_WantedColumn, PAD_LEFT, PAD_RIGHT), PAD_PRESSED);
    else if (s_WantedRow != s_Grid.row)
        SetButton(pad, GetWay(s_Grid.row, s_WantedRow, PAD_UP, PAD_DOWN), PAD_PRESSED);
    else {
        if (s_Confirms)
            SetButton(pad, PAD_CIRCLE, PAD_PRESSED);
        s_WantedColumn = NOTHING;
        s_GridPause = 0;
        Forget();
    }
}

void MenuPointer_Update(PadRepeat *pad)
{
    static PlatformPointer last;
    static int lastRow;
    PlatformPointer pointer;
    bool isReady, isClicked, isForTab;
    const Spot *prompt = 0;
    const bool hasBox = s_NewMark.isOnTop;
    Platform_GetPointer(&pointer);
    if (!hasBox)
        Wide_FollowMenu(&pointer);
    s_Rows = s_NewRows;
    s_NewRows.count = 0;
    // A box in front has rows of its own.
    if (hasBox)
        s_Rows.count = 0;
    if (s_Rows.count && s_List.row >= 0 && s_List.row < s_Rows.count) {
        s_NewMark.isThere = true;
        s_NewMark.y = s_Rows.middles[s_List.row];
    }
    s_HasMoved |= pointer.isThere && last.isThere && (pointer.x != last.x || pointer.y != last.y);
    // Only when nothing moves, row and symbol belong together.
    isReady = s_NewMark.isThere && s_Mark.isThere && GetSize(s_NewMark.y - s_Mark.y) < 0.5f && s_List.row == lastRow && !s_Way;
    lastRow = s_List.row;
    s_Mark = s_NewMark;
    s_NewMark.isThere = s_NewMark.isOnTop = false;
    s_Sides = s_NewSides;
    s_NewSides.areThere = false;
    s_Way = 0;
    isClicked = pointer.isPressed && (!last.isPressed || pointer.clicks != last.clicks);
    isClicked |= IsLateClick(isClicked);
    if (isClicked && !hasBox)
        prompt = FindSpot(s_Prompts, s_PromptCount, &pointer);
    isForTab = isClicked && !hasBox && !prompt && ChooseTab(&pointer);
    // A click is used up until the button is released, or what it opened would take it for an answer.
    s_IsSwallowed = pointer.isPressed && (s_IsSwallowed || (isClicked && (prompt || isForTab || s_HasGrid || s_SpotCount || (!s_IdleSteps && s_Mark.isThere))));
    if (s_IsSwallowed)
        SetButton(pad, PAD_CIRCLE, PAD_IDLE);
    if (prompt || isForTab) {
        if (prompt)
            SetButton(pad, prompt->button, PAD_PRESSED);
        Forget();
    } else if (s_HasGrid && !hasBox) {
        UseGrid(pad, &pointer, isClicked);
    } else if (s_SpotCount && s_IdleSteps > 0) {
        UseSpots(pad, &pointer, isClicked);
        if (s_IsConfirmed)
            SetButton(pad, PAD_CIRCLE, PAD_PRESSED);
        s_IsConfirmed = false;
    } else if (++s_IdleSteps > 1 || !s_Mark.isThere) {
        if (s_IdleSteps > MOST_IDLE_STEPS)
            Forget();
    } else {
        if (isClicked)
            s_Confirms = s_HasMoved = true;
        if (isReady)
            Follow(&pointer);
        if (s_IsConfirmed) {
            SetButton(pad, GetConfirmButton(&pointer), PAD_PRESSED);
            Forget();
        }
        if (s_Target != NOTHING && s_Target != s_List.chosen && s_Presses++ < MOST_PRESSES) {
            s_Way = s_Target < s_List.chosen ? -1 : 1;
            SetButton(pad, s_Way < 0 ? PAD_UP : PAD_DOWN, PAD_PRESSED);
        }
    }
    FollowTabs(pad);
    s_GridAbsence = s_HasGrid ? 0 : s_GridAbsence + 1;
    if (s_GridAbsence > MOST_GRID_ABSENCE)
        s_WantedColumn = NOTHING;
    s_SpotCount = s_PromptCount = 0;
    s_HasTabs = s_HasGrid = false;
    last = pointer;
}
