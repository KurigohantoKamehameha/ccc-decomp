#include "menu_pointer.h"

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
static const int MAX_SPOTS = 8;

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

static Spot s_Spots[MAX_SPOTS];
static int s_SpotCount;
static List s_List;
static int s_IdleSteps = MOST_IDLE_STEPS;
static Mark s_NewMark, s_Mark;
static Sides s_NewSides, s_Sides;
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

void MenuPointer_ReportSpot(float x, float y, float halfWidth, float halfHeight, int button, int isChoice)
{
    const Spot spot = {x, y, halfWidth, halfHeight, button, isChoice != 0};
    if (s_SpotCount < MAX_SPOTS)
        s_Spots[s_SpotCount++] = spot;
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

static const Spot *FindSpot(const PlatformPointer *pointer)
{
    int i;
    for (i = 0; i < s_SpotCount; i++) {
        const Spot *spot = &s_Spots[i];
        if (GetSize(pointer->x - spot->x) <= spot->halfWidth && GetSize(pointer->y - spot->y) <= spot->halfHeight)
            return spot;
    }
    return 0;
}

static void UseSpots(PadRepeat *pad, const PlatformPointer *pointer, bool isClicked)
{
    const Spot *spot = FindSpot(pointer);
    if (spot && (isClicked || (s_HasMoved && spot->isChoice)))
        SetButton(pad, spot->button, PAD_PRESSED);
    if (isClicked && spot && spot->isChoice)
        s_IsConfirmed = true;
    s_HasMoved = false;
}

void MenuPointer_Update(PadRepeat *pad)
{
    static PlatformPointer last;
    static int lastRow;
    PlatformPointer pointer;
    bool isReady, isClicked;
    Platform_GetPointer(&pointer);
    s_HasMoved |= pointer.isThere && last.isThere && (pointer.x != last.x || pointer.y != last.y);
    // Only when nothing moves, row and symbol belong together.
    isReady = s_NewMark.isThere && s_Mark.isThere && GetSize(s_NewMark.y - s_Mark.y) < 0.5f && s_List.row == lastRow && !s_Way;
    lastRow = s_List.row;
    s_Mark = s_NewMark;
    s_NewMark.isThere = s_NewMark.isOnTop = false;
    s_Sides = s_NewSides;
    s_NewSides.areThere = false;
    s_Way = 0;
    isClicked = pointer.isPressed && !last.isPressed;
    // A click is used up until the button is released, or what it opened would take it for an answer.
    s_IsSwallowed = pointer.isPressed && (s_IsSwallowed || (isClicked && (s_SpotCount || (!s_IdleSteps && s_Mark.isThere))));
    if (s_IsSwallowed)
        SetButton(pad, PAD_CIRCLE, PAD_IDLE);
    if (s_SpotCount && s_IdleSteps > 0) {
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
    s_SpotCount = 0;
    last = pointer;
}
