#include "wide.h"

#include "free_camera.h"
#include "photo_mode.h"

#include "game/gfx_cmd.h"
#include "game/layout_funcs.h"
#include "game/mob_layout.h"
#include "game/poem_funcs.h"
#include "game/render_task.h"

extern "C" {
#include "../psp/hardware.h"
#include "../psp/kernel.h"
}

static const float WIDTH = 480.0f;
static const float HEIGHT = 272.0f;
// i_con_win.dat, i_con_sen.dat and i_con_pla.dat
static const int DIALOGUE_LAYOUT = 0x20;
static const int SENTENCE_LAYOUT = 0x23;
static const int PLACE_NAME_LAYOUT = 0x24;
// In points. The text of a dialogue begins further right.
static const float NARRATION_END = 60.0f;
// In vertical blanks
static const int NARRATION_GAP = 10;

void Wide_GetView(float *x, float *y)
{
    int marginX, marginY;
    Hardware_GetMargins(&marginX, &marginY);
    *x = 1.0f + 2.0f * marginX / WIDTH;
    *y = 1.0f + 2.0f * marginY / HEIGHT;
}

void Wide_ReachEdges(float *x, float *y)
{
    int marginX, marginY;
    Hardware_GetMargins(&marginX, &marginY);
    *x += *x <= 0.0f ? -marginX : *x >= WIDTH ? marginX : 0;
    *y += *y <= 0.0f ? -marginY : *y >= HEIGHT ? marginY : 0;
}

void Wide_GetDrawnView(float *x, float *y)
{
    Wide_GetView(x, y);
    *x *= FreeCamera_GetRoom();
    *y *= FreeCamera_GetRoom();
}

bool Wide_HasChanged()
{
    return Hardware_HasNewMargins() != 0;
}

static LabelPlace s_Place = LABEL_MIDDLE;

WidePlace::WidePlace(LabelPlace place) : before(s_Place)
{
    s_Place = place;
}

WidePlace::~WidePlace()
{
    s_Place = before;
}

static bool IsVisible(const RenderTask *task)
{
    return task->type != -1 && (task->flags & RENDER_TASK_SHOWN) && task->color.current.a;
}

// Narration has a frame around the whole screen, and its text begins at the top of that. On a black screen there is only the text.
static bool IsNarration(const MobLayout *layout)
{
    const RenderTask *tasks = (const RenderTask *)layout->parts;
    bool isAtLeft = false, isInWindow = false;
    for (int i = 0; i < layout->count; i++) {
        if (!IsVisible(&tasks[i]))
            continue;
        const int type = tasks[i].type & 0xFFFF;
        if (type == RENDER_TASK_SCREEN_FRAME)
            return true;
        if (type == RENDER_TASK_DIALOG_TEXT && tasks[i].data) {
            isAtLeft |= tasks[i].position[0].base < NARRATION_END;
            isInWindow |= tasks[i].position[0].base >= NARRATION_END;
        }
    }
    return isAtLeft && !isInWindow;
}

static int s_NarratedAt = -NARRATION_GAP;

static LabelPlace PlaceDialogue(const MobLayout *layout, bool isText)
{
    if (!IsNarration(layout))
        return isText ? LABEL_BOTTOM_LEFT : LABEL_BOTTOM;
    s_NarratedAt = Kernel_GetVblankCount();
    return LABEL_TOP;
}

bool Wide_IsNarrating()
{
    return Poem_IsOpen() || Kernel_GetVblankCount() - s_NarratedAt < NARRATION_GAP;
}

LabelPlace Wide_FindPlace(const MobLayout *layout, const RenderTask *task)
{
    bool isDialogue = false, isText = false;
    if (task->type == -1)
        return s_Place;
    switch (task->type & 0xFFFF) {
    case RENDER_TASK_NAME_TEXT:
        return LABEL_EDGE;
    case RENDER_TASK_MOB:
        if (task->data && task->data == (void *)LayoutRes_Get(PLACE_NAME_LAYOUT, 1))
            return LABEL_EDGE;
        isDialogue = task->data &&
            (task->data == (void *)LayoutRes_Get(DIALOGUE_LAYOUT, 1) || task->data == (void *)LayoutRes_Get(SENTENCE_LAYOUT, 1));
        break;
    case RENDER_TASK_DIALOG_TEXT:
    case RENDER_TASK_HIDDEN_TEXT:
        isText = true;
    case RENDER_TASK_NAME_ICON:
    case RENDER_TASK_PORTRAIT:
    case RENDER_TASK_DIALOG_MOB:
        isDialogue = true;
        break;
    }
    return !isDialogue ? s_Place : PlaceDialogue(layout, isText);
}

static int s_MenuAt = -NARRATION_GAP, s_PageAt = -NARRATION_GAP;

static LabelPlace s_MenuPlace;

static bool IsMenu(LabelPlace place)
{
    return place >= LABEL_MENU && place <= LABEL_MENU_BOX;
}

static bool IsNew(int time)
{
    return Kernel_GetVblankCount() - time < NARRATION_GAP;
}

void Wide_ReportPage()
{
    s_PageAt = Kernel_GetVblankCount();
}

void Wide_FollowMenu(PlatformPointer *pointer)
{
    int marginX, marginY;
    if (!IsNew(s_MenuAt) || IsNew(s_PageAt))
        return;
    Hardware_GetMargins(&marginX, &marginY);
    const float right = pointer->x - marginX;
    if (Hardware_GetMenuMove(right, pointer->y, s_MenuPlace) > 0)
        pointer->x = right;
    else if (Hardware_GetMenuMove(pointer->x, pointer->y, s_MenuPlace) < 0)
        pointer->x += marginX;
}

void Wide_MoveToSide(float *x, float *y)
{
    int marginX, marginY;
    Hardware_GetMargins(&marginX, &marginY);
    *x += *x < WIDTH / 2 ? -marginX : marginX;
    *y += *y < HEIGHT / 2 ? -marginY : marginY;
}

bool Wide_IsAtSides()
{
    return s_Place == LABEL_SIDES;
}

LabelPlace Wide_FindPopupPlace()
{
    return IsMenu(s_Place) ? LABEL_DISPLAY : s_Place;
}

void *Wide_Mark(void *room)
{
    *(LabelPlace *)room = s_Place;
    return (char *)room + WIDE_MARK_SIZE;
}

bool Wide_Place(const GfxCmd *command)
{
    LabelPlace place = *(const LabelPlace *)((const char *)command - WIDE_MARK_SIZE);
    const int type = command->type;
    const bool isPicture = type == GFX_CMD_TILED_IMAGE || type == GFX_CMD_POLY || type == GFX_CMD_SPRITE;
    // Limits belong to what comes after them.
    if (type == GFX_CMD_SCISSOR)
        return true;
    if (place != LABEL_MIDDLE && PhotoMode_HidesInterface())
        return false;
    if (IsMenu(place)) {
        s_MenuAt = Kernel_GetVblankCount();
        s_MenuPlace = place;
    }
    if (place == LABEL_MIDDLE && isPicture)
        place = LABEL_PICTURE;
    Label_Place(place == LABEL_DISPLAY ? LABEL_MIDDLE : place);
    return true;
}

void Wide_EndPlaces()
{
    Label_Place(LABEL_MIDDLE);
}
