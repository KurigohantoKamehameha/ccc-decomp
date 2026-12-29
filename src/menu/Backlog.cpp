#include "game/field_scene.h"
#include "game/backlog.h"
#include "game/backlog_buffer.h"
#include "game/backlog_funcs.h"
#include "game/backlog_globals.h"
#include "game/effect_system_funcs.h"
#include "game/field_funcs.h"
#include "game/frame_funcs.h"
#include "game/gfx_cmd_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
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

extern "C" {
int Text_Parse(const char *, int, int, int, int, int *, int *, int, int, int *, int);
void Text_Expand(const char *, char *, int);
void Text_DrawFormatted(float, float, float, float, int, int, int, int, int, int, const char *, int, unsigned int, int,
    int, int, int, int, int);
}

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

void Backlog_AddLine(void *arg0, int arg1, int arg2, int arg3)
{
    if ((*(int *)((char *)arg0 + 0xEC)) == 0) {
        if (arg3 == 1) {
            Backlog_Push((Backlog *)arg0, 0, 0);
        }
    }
    Backlog_Push((Backlog *)arg0, arg1, arg2);
    (*(int *)((char *)arg0 + 0xEC)) = arg3;
}

struct EE {
    int a;
    int b;
    int c;
};

void Backlog_ClearLines(Backlog *backlog)
{
    struct EE *e = ((struct EE *)backlog->log);
    if (e) {
        e->a = 0;
        e->c = 0;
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
    Task_AddChild((Task *)g_RootTask, (Task *)backlog);
    Task_SetPriority((Task *)backlog, 4);
    return backlog;
}

int Mob_Delete();

void Backlog_Dtor(int param_1, unsigned int param_2)

{
    if (param_1 != 0) {
        *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&Backlog_vtable;
        *(unsigned char *)(param_1 + 0x34) = 1;
        if (*(int *)(param_1 + 0x48) != 0) {
            Mob_Delete();
        }
        ScrollBar_Dtor((void *)(param_1 + 0x50), 2);
        Task_Dtor((Task *)param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free((void *)param_1);
        }
    }
}

struct F {
    int flags;
    int frame;
};

void Backlog_LoadMob(Backlog *backlog)
{
    struct MobLayout *layout = (MobLayout *)LayoutRes_Get(0x25, 1);
    struct Mob *mob;
    struct F *f;
    Mob_SetPriority((Script *)layout, 0xD);
    mob = Mob_CreateOrFail(1, (Script *)layout, -1, 0, 0);
    backlog->mob = mob;
    *mob->packs = 0x10;
    f = (struct F *)(((char *)layout->parts) + 0x5A0);
    f->flags |= 0x400;
    f->frame = -1;
}

void Backlog_Push(Backlog *backlog, int a, int b)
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
    Backlog_AddLine((void *)r0, p0, p1, p2);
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

struct It {
    unsigned flags;
    char p[387];
    unsigned char alpha;
    char q[88];
};

struct Btn {
    int held;
    int pressed;
};

struct Pad {
    int f0, f4;
    Btn btn[12];
};

extern "C" {
extern Pad g_Pad;
}

inline void PlaySe(int id, bool b, int c, int d, int e)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, b, c, d, e);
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
        if (((Mob *)backlog->mob)->flags & 2) {
            ((Mob *)backlog->mob)->flags |= 1;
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
            ((Mob *)backlog->mob)->flags &= ~1;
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
                    ((It *)((MobLayout *)((Mob *)backlog->mob)->layout)->parts)[4].flags |= 4;
            } else {
                if (backlog->scrollMax > 9.0f)
                    ((It *)((MobLayout *)((Mob *)backlog->mob)->layout)->parts)[4].flags &= ~4;
            }
            if (backlog->scrollOffset <= 0.0f) {
                backlog->scrollOffset = 0.0f;
                if (backlog->scrollMax > 9.0f)
                    ((It *)((MobLayout *)((Mob *)backlog->mob)->layout)->parts)[5].flags |= 4;
            } else {
                if (backlog->scrollMax > 9.0f)
                    ((It *)((MobLayout *)((Mob *)backlog->mob)->layout)->parts)[5].flags &= ~4;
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
        if (((Mob *)backlog->mob)->flags & 2)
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
    ScrollBar_Update((BarData *)backlog->bar);
    It *it = &((It *)((MobLayout *)((Mob *)backlog->mob)->layout)->parts)[3];
    if (it)
        ScrollBar_SetAlpha((ScrollBar *)backlog->bar, it->alpha);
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
            GfxCmd_PushScissor(&rect, layer, pri, 0.0f, 0.0f);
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
            GfxCmd_PushScissor(&rect, layer, pri, 0.0f, 0.0f);
            ScrollBar_SetLayer(((ScrollBar *)&backlog->bar), layer);
            ScrollBar_SetPriority(((ScrollBar *)&backlog->bar), pri);
        }
        ScrollBar_Draw(((ScrollBar *)&backlog->bar));
    }
}
