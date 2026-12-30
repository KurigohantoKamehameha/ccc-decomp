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

struct T;

bool Backlog_CreateInstance(void)
{
    if (!g_Backlog) {
        T *r = 0;
        T *p = (T *)Mem_New(0x100);
        if (p) {
            Backlog_Ctor((Backlog *)p);
            r = p;
        }
        g_Backlog = (Task *)r;
        Backlog_LoadMob((Backlog *)r);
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

int Backlog_Get(void)
{
    return (int)g_Backlog;
}

void Backlog_SetBuffer(Backlog *p0, int p1)
{
    p0->state = 0;
    p0->log = (void *)(p1);
    if (p1 == 0) {
        return;
    }
    Backlog_ClearLines(p0);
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

int Backlog_IsShown(int arg0)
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

void Backlog_Dtor(int param_1, unsigned int param_2)

{
    if (param_1 != 0) {
        *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&Backlog_vtable;
        *(unsigned char *)(param_1 + 0x34) = 1;
        Mob *mob = *(Mob **)(param_1 + 0x48);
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

int Backlog_Push(Backlog *backlog, int a, int b)
{
    BacklogBuffer *buffer = (BacklogBuffer *)backlog->log;
    int *d = (int *)buffer->lines;
    int *e = d + buffer->capacity;
    d[buffer->head] = a;
    e[buffer->head] = b;
    buffer->head++;
    buffer->count++;
    if (buffer->count > buffer->capacity)
        buffer->count = buffer->capacity;
    buffer->head &= buffer->capacity - 1;
    backlog->state = 1;
    // Original bug: returns nothing, though Backlog_AddBreak passes the result on.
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

void Backlog_Add(int p0, int p1, int p2)
{
    int r0 = Backlog_Get();
    if (r0 == 0) {
        return;
    }
    Backlog_AddLine((Backlog *)r0, p0, p1, p2);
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
    int r0 = Backlog_Get();
    if (r0 == 0) {
        return 0;
    }
    int r1 = Backlog_IsShown(r0);
    return r1;
}

inline void PlaySe(int id, bool b, int c, int d, int e)
{
    Sound_PlaySeIndex(g_Sound, id, b, c, d, e);
}

inline unsigned char Released(Pad *pad, int i)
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
        Mob_Play(((Mob *)backlog->mob), -1, 2, 0);
        break;
    case 11:
        if (((Mob *)backlog->mob)->flags & MOB_ENDED) {
            ((Mob *)backlog->mob)->flags |= MOB_LOOPS;
            Mob_Play(((Mob *)backlog->mob), -1, 0, 0);
            backlog->step = 20;
        }
        break;
    case 20: {
        int dir = 0;
        int old = (int)backlog->scrollOffset;
        Pad *pad = &g_Pad;
        if (Released(pad, 11) || Released(pad, 10)) {
            backlog->step = 30;
            ((Mob *)backlog->mob)->flags &= ~MOB_LOOPS;
            Mob_Play(((Mob *)backlog->mob), -1, 1, 0);
            PlaySe(5, 0, 0, 0x7F, 0x40);
        } else if (Pad_IsFastRepeat((PadRepeat *)pad, 2)) {
            dir = -1;
            backlog->scrollOffset += 24.0f;
        } else if (Pad_IsFastRepeat((PadRepeat *)pad, 4)) {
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
        if (((Mob *)backlog->mob)->flags & MOB_ENDED)
            backlog->step = 31;
        break;
    case 31:
        Field_ClearFlag(FIELD_BACKLOG_OPEN);
        (*(int *)&g_GameState) = 0;
        EffectSystem_SetPaused(0);
        Frame_SetEffectsBeforeUi(0);
        return;
    }
    Mob_Update((Mob *)backlog->mob);
    Mob_UpdateParts(((MobLayout *)((Mob *)backlog->mob)->layout), 0, 0, 0);
    ScrollBar_Update((ScrollBar *)backlog->bar);
    MobPart *it = &((MobPart *)((MobLayout *)((Mob *)backlog->mob)->layout)->parts)[3];
    if (it)
        ScrollBar_SetAlpha((ScrollBar *)backlog->bar, it->color.rgba[3]);
}

typedef struct Res {
    int f0;
    MobLayout *lay;
} Res;

void Backlog_Draw(Backlog *backlog)
{
    int lines = 0;
    int length;
    if (Field_HasFlag(FIELD_BACKLOG_OPEN)) {
        int layer = 4;
        int pri = 1;
        if (((BacklogBuffer *)backlog->log)) {
            Rect rect;
            MobPart *item;
            const char **text;
            const char **name;
            float x, y;
            int state, row, n, i;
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
            GfxCmd_PushScissor(0.0f, 0.0f, &rect, layer, pri);
            y = item->mtx[13] + backlog->scrollOffset;
            x = item->mtx[12] - 30.0f;
            y += backlog->scroll;
            state = backlog->state;
            row = ((BacklogBuffer *)backlog->log)->head;
            switch (state) {
            case 1:
                row -= 2;
                n = ((BacklogBuffer *)backlog->log)->count - 1;
                break;
            case 2:
                row -= 3;
                n = ((BacklogBuffer *)backlog->log)->count - 2;
                break;
            default:
                row -= 1;
                n = ((BacklogBuffer *)backlog->log)->count;
                break;
            }
            color = item->color.rgba[3] << 24 | 0xC4EF01;
            for (i = 0; i < n; i++, row--) {
                int k = row & (((BacklogBuffer *)backlog->log)->capacity - 1);
                if (text[k]) {
                    length = Text_Parse(text[k], -1, -1, -1, -1, 0, &lines, 0, 0, &length, 10);
                    if (y > -272.0f && y < 515.0f) {
                        int left = 144;
                        if (!name[k])
                            left = (int)x;
                        Text_Expand(text[k], TextBuf_Reserve(length + 1), length + 1);
                        Text_DrawFormatted((float)(left + 8), y - (float)(lines * 24) + 8.0f, 1.0f, 1.0f, 15, -1, 0, 0,
                            -1, ((BacklogBuffer *)backlog->log)->font, text[k], 160, color, 0, 0x200000, layer, pri, 0,
                            0);
                        if (name[k])
                            Text_DrawFormatted(x + 8.0f, y - (float)(lines * 24) + 8.0f, 1.0f, 1.0f, 15, -1, 0, 0, -1,
                                ((BacklogBuffer *)backlog->log)->font, name[k], 160, color, 0, 0x200000, layer, pri, 0,
                                0);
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
            GfxCmd_PushScissor(0.0f, 0.0f, &rect, layer, pri);
            ScrollBar_SetLayer(((ScrollBar *)&backlog->bar), layer);
            ScrollBar_SetPriority(((ScrollBar *)&backlog->bar), pri);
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
    OpenRes *res;
};

struct Lo {
    unsigned int f00;
    Lay *lay;
};

static inline void PlaySe(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

void Backlog_Open(Backlog *backlog)
{
    if (!((BacklogBuffer *)backlog->log))
        return;
    int n = ((BacklogBuffer *)backlog->log)->count;
    switch (backlog->state) {
    case 1:
        if (n - 1 <= 0)
            return;
        break;
    case 2:
        if (n - 2 <= 0)
            return;
        break;
    default:
        if (!n)
            return;
        break;
    }
    Field_SetFlag(FIELD_BACKLOG_OPEN);
    (*(int *)&g_GameState) = 1;
    EffectSystem_SetPaused(1);
    backlog->step = 10;
    backlog->scrollMax = 0.0f;
    BacklogBuffer *log = ((BacklogBuffer *)backlog->log);
    const char **lines = log->lines;
    int idx, cnt;
    switch (backlog->state) {
    case 1: {
        int v = log->count;
        idx = log->head - 2;
        cnt = v - 1;
        break;
    }
    case 2:
        idx = log->head - 3;
        cnt = log->count - 2;
        break;
    default:
        cnt = log->count;
        idx = log->head - 1;
        break;
    }
    for (int i = 0; i < cnt; i++, idx--) {
        const char **p = &lines[idx & (((BacklogBuffer *)backlog->log)->capacity - 1)];
        if (*p) {
            int lc = 0;
            int len;
            len = Text_Parse(*p, -1, -1, -1, -1, 0, &lc, 0, 0, &len, 10);
            Text_Expand(*p, TextBuf_Reserve(len + 1), len + 1);
            backlog->scrollMax += lc;
        } else {
            backlog->scrollMax += 1.0f;
        }
    }
    float u = 0.0f, h, z;
    float t = backlog->scrollMax;
    if (t <= 9.0f) {
        z = 0.0f;
        u = z + 1.0f;
        backlog->scrollMax = z;
        h = t;
        h *= 24.0f;
    } else {
        z = t - 9.0f;
        u = z + 1.0f;
        backlog->scrollMax = z;
        h = 9.0f;
        h *= 24.0f;
    }
    Vec4 p;
    p.x = 468.0f;
    p.y = 28.0f;
    ScrollBar_Setup((ScrollBar *)backlog->bar, 216.0f, t * 24.0f, u, 0xFF7BA100, 0xFF2C3312);
    Vec4 *pp = &p;
    ScrollBar_SetPriority((ScrollBar *)backlog->bar, 0xD);
    ScrollBar_SetPos((ScrollBar *)backlog->bar, pp);
    ScrollBar_ToEnd((ScrollBar *)backlog->bar);
    backlog->scrollMax *= 24.0f;
    backlog->scroll = h;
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
