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

// Narration has a frame around the whole screen, and its text begins at the top of that.
static bool IsNarration(const MobLayout *layout)
{
    const RenderTask *tasks = (const RenderTask *)layout->parts;
    for (int i = 0; i < layout->count; i++) {
        if (tasks[i].type != -1 && (tasks[i].type & 0xFFFF) == RENDER_TASK_SCREEN_FRAME && (tasks[i].flags & RENDER_TASK_SHOWN) &&
            tasks[i].color.current.a)
            return true;
    }
    return false;
}

static int s_NarratedAt = -NARRATION_GAP;

static LabelPlace PlaceDialogue(const MobLayout *layout)
{
    if (!IsNarration(layout))
        return LABEL_BOTTOM;
    s_NarratedAt = Kernel_GetVblankCount();
    return LABEL_TOP;
}

bool Wide_IsNarrating()
{
    return Poem_IsOpen() || Kernel_GetVblankCount() - s_NarratedAt < NARRATION_GAP;
}

LabelPlace Wide_FindPlace(const MobLayout *layout, const RenderTask *task)
{
    bool isDialogue = false;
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
    case RENDER_TASK_NAME_ICON:
    case RENDER_TASK_PORTRAIT:
    case RENDER_TASK_DIALOG_MOB:
        isDialogue = true;
        break;
    }
    return !isDialogue ? s_Place : PlaceDialogue(layout);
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
    if (place == LABEL_MIDDLE && isPicture)
        place = LABEL_PICTURE;
    Label_Place(place == LABEL_DISPLAY ? LABEL_MIDDLE : place);
    return true;
}

void Wide_EndPlaces()
{
    Label_Place(LABEL_MIDDLE);
}
