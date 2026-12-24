#include "game/layout.h"
#include "game/poem.h"
#include "game/effect_system_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/file_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/poem_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
struct Pair {
    int a;
    int b;
};

struct Ent {
    int a;
    int b;
    int c;
};

extern void *g_Sound;
extern void *g_RootTask;
extern int g_LayoutHidden;
extern char D_089BD4CC[1], D_089BD4E8[1], D_089BD504[1], D_089BD524[1], D_089BD554[1];
extern struct Pair D_089BD54C[1];
extern struct Ent D_089BD460[9];
void EffectSystem_AddPack(void *, int, int);
void Task_AddChild(void *, void *);

void Poem_LoadAssets(Poem *o)
{
    char *lay;
    char *anm;
    char *tex;
    int texid;
    unsigned int i;
    int k;
    int on;
    FadeRect_FadeIn((FadeRect *)o->fade);
    Sound_LoadBank((Sound *)g_Sound, 0xB);
    o->effectPacks[0] = File_Load(D_089BD4CC, 0, 0, -1, 0, 0);
    on = 1;
    EffectSystem_AddPack(o->effectPacks[0], 1, 0);
    o->effectPacks[1] = File_Load(D_089BD4E8, 0, 0, -1, 0, 0);
    EffectSystem_AddPack(o->effectPacks[1], 1, 0);
    if (!EffectSystem_IsOpen()) {
        EffectSystem_Open();
        o->ownsEffects = on;
    }
    lay = (char *)Poem_MakeDatPath(o);
    anm = (char *)Poem_MakeMobPath(o);
    tex = (char *)Poem_MakeTxbPath(o);
    texid = Poem_GetTextId(o);
    if (!LayoutRes_Load(D_089BD504, 0x40E, (void *)1) || !LayoutRes_Load(lay, 0x40F, (void *)1) || !ResTable_Add(D_089BD524, 0x418) ||
        !ResTable_Add(anm, 0x419) || !TexBank_Load(tex, texid, 0))
        return;
    Layout_Setup(&o->title, 0x40E, 0x418, texid, 1, 1);
    Layout_SetLayer(&o->title, 1);
    for (i = 0; i < 1; i++)
        Layout_SetPartNamed(&o->title, (const char *)D_089BD54C[i].a, D_089BD54C[i].b);
    Layout_SetFlags(&o->title, g_LayoutHidden);
    Layout_Setup(&o->poem, 0x40F, 0x419, texid, 1, 1);
    Layout_SetLayer(&o->poem, 1);
    Layout_SetFlags(&o->poem, g_LayoutHidden);
    Layout_ShowPartNamed(&o->poem, D_089BD554, 0);
    k = o->kind;
    if (k >= 0 && (unsigned int)k < 9) {
        o->count = D_089BD460[k].b;
    } else {
        o->count = 0;
        o->step = 0;
        o->finished = on;
    }
    Task_AddChild(g_RootTask, o);
    Task_SetPriority((Backlog *)o, 7);
}
}
