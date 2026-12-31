#include "game/ref.h"
#include "game/addr.h"
#include "game/by_language.h"
#include "game/render_task.h"
#include "game/backlog.h"
#include "game/backlog_buffer.h"
#include "game/backlog_funcs.h"
#include "game/backlog_globals.h"
#include "game/effect_system_funcs.h"
#include "game/field_funcs.h"
#include "game/field_scene.h"
#include "game/frame_funcs.h"
#include "game/gfx_cmd_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/rect.h"
#include "game/save.h"
#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/text_buf_funcs.h"
#include "game/text_funcs.h"
#include "game/vec.h"
#ifdef CCC_PORT
#include "backlog_voice.h"
#endif

struct T;

bool Backlog_CreateInstance(void)
{
    if (!g_Backlog) {
        T *backlog = 0;
        T *created = (T *)Mem_New(0x100);
        if (created) {
            Backlog_Ctor((Backlog *)created);
            backlog = created;
        }
        g_Backlog = (Task *)backlog;
        Backlog_LoadMob((Backlog *)backlog);
    }
    return g_Backlog != 0;
}

void Backlog_DestroyInstance(void)
{
    if (g_Backlog) {
        delete g_Backlog;
        g_Backlog = 0;
    }
}

Addr Backlog_Get(void)
{
    return (Addr)g_Backlog;
}

void Backlog_SetBuffer(Backlog *backlog, Addr log)
{
    backlog->state = 0;
    backlog->log = (void *)(log);
    if (log == 0) {
        return;
    }
    Backlog_ClearLines(backlog);
}

void Backlog_AddLine(Backlog *backlog, int text, int voice, int kind)
{
    if (backlog->lastLineKind == 0 && kind == 1)
        Backlog_Push(backlog, 0, 0);
    Backlog_Push(backlog, text, voice);
    backlog->lastLineKind = kind;
}

struct EE {
    int a;
    int b;
    int c;
};

void Backlog_ClearLines(Backlog *backlog)
{
    struct EE *log = ((struct EE *)backlog->log);
    if (log) {
        log->a = 0;
        log->c = 0;
    }
    backlog->state = 0;
    backlog->lastLineKind = -1;
}

void Backlog_ClearFlag(Backlog *backlog)
{
    backlog->state = 0;
}

int Backlog_IsShown(Addr unused)
{
    return Field_HasFlag(FIELD_BACKLOG_OPEN);
}

Backlog *Backlog_Ctor(Backlog *backlog)
{
    Task_Ctor((Task *)backlog, 0);
    backlog->vtable = Backlog_vtable;
    ScrollBar_Ctor((ScrollBar *)backlog->bar);
    backlog->log = 0;
    backlog->lineHeight = 16.0f;
    backlog->scroll = 33.0f;
    backlog->scrollOffset = 0.0f;
    backlog->state = 0;
    backlog->lastLineKind = -1;
    Task_AddChild(g_RootTask, (Task *)backlog);
    Task_SetPriority((Task *)backlog, 4);
    return backlog;
}

void Backlog_Dtor(Addr param_1, unsigned int param_2)

{
    if (param_1 != 0) {
        *(REF(unsigned char) *)(param_1 + 0x44) = (unsigned char *)&Backlog_vtable;
        *(unsigned char *)(param_1 + 0x34) = 1;
        Mob *mob = *(REF(Mob) *)(param_1 + 0x48);
        if (mob)
            Mob_Delete(mob);
        ScrollBar_Dtor((ScrollBar *)(param_1 + 0x50), 2);
        Task_Dtor((Task *)param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free((void *)param_1);
        }
    }
}

void Backlog_LoadMob(Backlog *backlog)
{
    MobLayout *layout = (MobLayout *)LayoutRes_Get(0x25, 1);
    Mob_SetPriority((Script *)layout, 0xD);
    Mob *mob = Mob_CreateOrFail(1, (Script *)layout, -1, 0, 0);
    backlog->mob = mob;
    mob->packs[0] = 0x10;
    MobPart *part = &layout->parts[3];
    part->flags |= RENDER_TASK_LINKED_FRAME;
    part->frame = -1;
}

int Backlog_Push(Backlog *backlog, Addr a, int b)
{
    BacklogBuffer *buffer = (BacklogBuffer *)backlog->log;
    int *lines = (int *)buffer->lines;
    int *e = lines + buffer->capacity;
#ifdef CCC_PORT
    BacklogVoice_NoteLine((const char *)a);
#endif
    lines[buffer->head] = a;
    e[buffer->head] = b;
    buffer->head++;
    buffer->count++;
    if (buffer->count > buffer->capacity)
        buffer->count = buffer->capacity;
    buffer->head &= buffer->capacity - 1;
    backlog->state = 1;
    // Original bug: returns nothing, though Backlog_AddBreak passes the result on.
#ifdef CCC_PORT
    return 0;
#endif
}

void Backlog_Create(void)
{
    Backlog_CreateInstance();
}

void Backlog_Destroy(void)
{
    Backlog_DestroyInstance();
}

void Backlog_SetCurrentBuffer(int a)
{
    void *p = (void *)Backlog_Get();
    if (p)
        Backlog_SetBuffer((Backlog *)p, a);
}

void Backlog_Add(int text, int voice, int kind)
{
    Addr backlog = Backlog_Get();
    if (backlog == 0) {
        return;
    }
    Backlog_AddLine((Backlog *)backlog, text, voice, kind);
}

void Backlog_EndBlock(int a)
{
    void *p = (void *)Backlog_Get();
    if (p)
        Backlog_AddBreak((Backlog *)p, a);
}

void Backlog_ClearCurrent(void)
{
    void *p = (void *)Backlog_Get();
    if (p)
        Backlog_ClearLines((Backlog *)p);
}

void Backlog_Clear(void)
{
    void *p = (void *)Backlog_Get();
    if (p)
        Backlog_ClearFlag((Backlog *)p);
}

void Backlog_OpenCurrent(void)
{
    void *p = (void *)Backlog_Get();
    if (p)
        Backlog_Open((Backlog *)p);
}

int Backlog_IsOpen(void)
{
    Addr backlog = Backlog_Get();
    if (backlog == 0) {
        return 0;
    }
    int isShown = Backlog_IsShown(backlog);
    return isShown;
}

inline void PlaySe(int id, bool isCommon, int unused, int volume, int pan)
{
    Sound_PlaySeIndex(g_Sound, id, isCommon, unused, volume, pan);
}

inline unsigned char IsPressed(Pad *pad, int i)
{
    return pad->btn[i].pressed == 0;
}

void Backlog_Update(Backlog *backlog)
{
    if (!Field_HasFlag(FIELD_BACKLOG_OPEN))
        return;
    switch (backlog->step) {
    case 10:
        Frame_SetEffectsBeforeUi(1);
        backlog->step = 11;
        Mob_Play(backlog->mob, -1, 2, 0);
        break;
    case 11:
        if (backlog->mob->flags & MOB_ENDED) {
            backlog->mob->flags |= MOB_LOOPS;
            Mob_Play(backlog->mob, -1, 0, 0);
            backlog->step = 20;
        }
        break;
    case 20: {
#ifdef CCC_PORT
        BacklogVoice_Update();
#endif
        int dir = 0;
        int old = (int)backlog->scrollOffset;
        Pad *pad = &g_Pad;
        if (IsPressed(pad, PAD_SQUARE) || IsPressed(pad, PAD_CROSS)) {
            backlog->step = 30;
            backlog->mob->flags &= ~MOB_LOOPS;
            Mob_Play(backlog->mob, -1, 1, 0);
            PlaySe(5, 0, 0, 0x7F, 0x40);
#ifdef CCC_PORT
            BacklogVoice_Stop();
#endif
        } else if (Pad_IsFastRepeat((PadRepeat *)pad, PAD_UP)) {
            dir = -1;
            backlog->scrollOffset += 24.0f;
        } else if (Pad_IsFastRepeat((PadRepeat *)pad, PAD_DOWN)) {
            dir = 1;
            backlog->scrollOffset -= 24.0f;
        }
        if (dir) {
            if (backlog->scrollMax <= backlog->scrollOffset) {
                backlog->scrollOffset = backlog->scrollMax;
                if (backlog->scrollMax > 9.0f)
                    ((MobPart *)((MobLayout *)((Mob *)backlog->mob)->layout)->parts)[4].flags |= RENDER_TASK_NO_IMAGE;
            } else {
                if (backlog->scrollMax > 9.0f)
                    ((MobPart *)((MobLayout *)((Mob *)backlog->mob)->layout)->parts)[4].flags &= ~RENDER_TASK_NO_IMAGE;
            }
            if (backlog->scrollOffset <= 0.0f) {
                backlog->scrollOffset = 0.0f;
                if (backlog->scrollMax > 9.0f)
                    ((MobPart *)((MobLayout *)((Mob *)backlog->mob)->layout)->parts)[5].flags |= RENDER_TASK_NO_IMAGE;
            } else {
                if (backlog->scrollMax > 9.0f)
                    ((MobPart *)((MobLayout *)((Mob *)backlog->mob)->layout)->parts)[5].flags &= ~RENDER_TASK_NO_IMAGE;
            }
            if ((float)old != backlog->scrollOffset) {
                if (dir < 0)
                    ScrollBar_ScrollUp((ScrollBar *)backlog->bar, 1);
                else
                    ScrollBar_ScrollDown((ScrollBar *)backlog->bar, 1);
                PlaySe(2, 1, 0, 0x7F, 0x40);
            }
        }
        break;
    }
    case 30:
        if (backlog->mob->flags & MOB_ENDED)
            backlog->step = 31;
        break;
    case 31:
        Field_ClearFlag(FIELD_BACKLOG_OPEN);
        (*(int *)&g_GameState) = 0;
        EffectSystem_SetPaused(0);
        Frame_SetEffectsBeforeUi(0);
        return;
    }
    Mob_Update(backlog->mob);
    Mob_UpdateParts(((MobLayout *)((Mob *)backlog->mob)->layout), 0, 0, 0);
    ScrollBar_Update((ScrollBar *)backlog->bar);
    MobPart *textPart = &((MobPart *)((MobLayout *)((Mob *)backlog->mob)->layout)->parts)[3];
    if (textPart)
        ScrollBar_SetAlpha((ScrollBar *)backlog->bar, textPart->color.rgba[3]);
}

typedef struct Res {
    int f0;
    REF(MobLayout) lay;
} Res;

void Backlog_Draw(Backlog *backlog)
{
    int lines = 0;
    int length;
    if (Field_HasFlag(FIELD_BACKLOG_OPEN)) {
        int layer = 4;
        int priority = 1;
        if (backlog->log) {
            Rect rect;
            MobPart *item;
            REF(const char) * text;
            REF(const char) * name;
            float x, y;
            int state, row, lineCount, i;
            unsigned int color;
            ((Res *)backlog->mob)->lay->layer = layer;
            {
                int zero = 0;
                ((MobPart *)((Res *)backlog->mob)->lay->parts)->priority = zero;
            }
            Mob_Draw((Script *)(((Res *)backlog->mob)->lay), 0, 0.0f, 0.0f);
            item = ((MobPart *)((Res *)backlog->mob)->lay->parts) + 3;
            text = ((BacklogBuffer *)backlog->log)->lines;
            name = text + ((BacklogBuffer *)backlog->log)->capacity;
            rect.x = 0;
            rect.y = (int)(item->mtx[13] - 8.0f);
            rect.w = 480;
            rect.h = 243;
            GfxCmd_PushScissor(0.0f, 0.0f, &rect, layer, priority);
            y = item->mtx[13] + backlog->scrollOffset;
            x = item->mtx[12] - 30.0f;
            y += backlog->scroll;
            state = backlog->state;
            row = ((BacklogBuffer *)backlog->log)->head;
            switch (state) {
            case 1:
                row -= 2;
                lineCount = ((BacklogBuffer *)backlog->log)->count - 1;
                break;
            case 2:
                row -= 3;
                lineCount = ((BacklogBuffer *)backlog->log)->count - 2;
                break;
            default:
                row -= 1;
                lineCount = ((BacklogBuffer *)backlog->log)->count;
                break;
            }
            color = item->color.rgba[3] << 24 | 0xC4EF01;
#ifdef CCC_PORT
            const unsigned int normalColor = color;
            BacklogVoice_StartLines();
#endif
            for (i = 0; i < lineCount; i++, row--) {
                int index = row & (((BacklogBuffer *)backlog->log)->capacity - 1);
                if (text[index]) {
                    length = Text_Parse(text[index], -1, -1, -1, -1, 0, &lines, 0, 0, &length, 10);
#ifdef CCC_PORT
                    color = BacklogVoice_DrawLine(text[index], y - (float)(lines * 24) + 8.0f, lines * 24, normalColor);
#endif
                    if (y > -272.0f && y < 515.0f) {
                        int left = BY_LANGUAGE(144, 118);
                        if (!name[index])
                            left = (int)x;
                        Text_Expand(text[index], TextBuf_Reserve(length + 1), length + 1);
                        Text_DrawFormatted((float)(left + 8), y - (float)(lines * 24) + 8.0f, 1.0f, 1.0f, 15, -1, 0, 0,
                            -1, BY_LANGUAGE(((BacklogBuffer *)backlog->log)->font, 80), text[index], 160, color, 0,
                            0x200000, layer, priority, 0, 0);
                        if (name[index])
                            Text_DrawFormatted(x + 8.0f, y - (float)(lines * 24) + 8.0f, 1.0f, 1.0f, 15, -1, 0, 0, -1,
                                ((BacklogBuffer *)backlog->log)->font, name[index], 160, color, 0, 0x200000, layer,
                                priority, 0, 0);
                    }
                    y -= (float)(lines * 24);
                } else {
                    y -= 24.0f;
                }
            }
            rect.x = 0;
            rect.y = 0;
            rect.w = 480;
            rect.h = 272;
            GfxCmd_PushScissor(0.0f, 0.0f, &rect, layer, priority);
            ScrollBar_SetLayer(((ScrollBar *)&backlog->bar), layer);
            ScrollBar_SetPriority(((ScrollBar *)&backlog->bar), priority);
        }
        ScrollBar_Draw(((ScrollBar *)&backlog->bar));
    }
}

extern int Backlog_AddBreak(Backlog *p0, int p1)
{
    int r0 = Backlog_Push(p0, 0, 0);
    if (p1 == 0) {
        return r0;
    }
    p0->state = 0x2;
    return r0;
}

struct OpenRes {
    char pad00[0x780];
    unsigned int part4Flags;
    char pad784[0x1DC];
    unsigned int part5Flags;
};

struct Lay {
    char pad00[0x88];
    REF(OpenRes) res;
};

struct Lo {
    unsigned int f00;
    REF(Lay) lay;
};

static inline void PlaySe(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

void Backlog_Open(Backlog *backlog)
{
    if (!backlog->log)
        return;
    int count = ((BacklogBuffer *)backlog->log)->count;
    switch (backlog->state) {
    case 1:
        if (count - 1 <= 0)
            return;
        break;
    case 2:
        if (count - 2 <= 0)
            return;
        break;
    default:
        if (!count)
            return;
        break;
    }
    Field_SetFlag(FIELD_BACKLOG_OPEN);
    (*(int *)&g_GameState) = 1;
    EffectSystem_SetPaused(1);
    backlog->step = 10;
    backlog->scrollMax = 0.0f;
    BacklogBuffer *log = ((BacklogBuffer *)backlog->log);
    REF(const char) *lines = log->lines;
    int index, shown;
    switch (backlog->state) {
    case 1: {
        int total = log->count;
        index = log->head - 2;
        shown = total - 1;
        break;
    }
    case 2:
        index = log->head - 3;
        shown = log->count - 2;
        break;
    default:
        shown = log->count;
        index = log->head - 1;
        break;
    }
    for (int i = 0; i < shown; i++, index--) {
        REF(const char) *line = &lines[index & (((BacklogBuffer *)backlog->log)->capacity - 1)];
        if (*line) {
            int lineCount = 0;
            int length;
            length = Text_Parse(*line, -1, -1, -1, -1, 0, &lineCount, 0, 0, &length, 10);
            Text_Expand(*line, TextBuf_Reserve(length + 1), length + 1);
            backlog->scrollMax += lineCount;
        } else {
            backlog->scrollMax += 1.0f;
        }
    }
    float steps = 0.0f, height, hidden;
    float total = backlog->scrollMax;
    if (total <= 9.0f) {
        hidden = 0.0f;
        steps = hidden + 1.0f;
        backlog->scrollMax = hidden;
        height = total;
        height *= 24.0f;
    } else {
        hidden = total - 9.0f;
        steps = hidden + 1.0f;
        backlog->scrollMax = hidden;
        height = 9.0f;
        height *= 24.0f;
    }
    Vec4 line;
    line.x = 468.0f;
    line.y = 28.0f;
    ScrollBar_Setup((ScrollBar *)backlog->bar, 216.0f, total * 24.0f, steps, 0xFF7BA100, 0xFF2C3312);
    Vec4 *pp = &line;
    ScrollBar_SetPriority((ScrollBar *)backlog->bar, 0xD);
    ScrollBar_SetPos((ScrollBar *)backlog->bar, pp);
    ScrollBar_ToEnd((ScrollBar *)backlog->bar);
    backlog->scrollMax *= 24.0f;
    backlog->scroll = height;
    backlog->lineHeight = 16.0f;
    backlog->scrollOffset = 0.0f;
    if (backlog->scrollMax <= 9.0f) {
        ((Lo *)backlog->mob)->lay->res->part4Flags |= RENDER_TASK_NO_IMAGE;
    } else {
        ((Lo *)backlog->mob)->lay->res->part4Flags &= ~RENDER_TASK_NO_IMAGE;
    }
    ((Lo *)backlog->mob)->lay->res->part5Flags |= RENDER_TASK_NO_IMAGE;
    PlaySe(0, false);
}
