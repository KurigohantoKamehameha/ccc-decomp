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
#include "game/layout_globals.h"
#include "game/sound_globals.h"
#include "game/task_globals.h"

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

extern struct Pair g_PoemTitleParts[1];
extern struct Ent g_PoemSequences[9];

void Poem_LoadAssets(Poem *poem)
{
    char *lay;
    char *anm;
    char *tex;
    int texid;
    unsigned int i;
    int k;
    int on;
    FadeRect_FadeIn((FadeRect *)poem->fade);
    Sound_LoadBank((Sound *)g_Sound, 0xB);
    poem->effectPacks[0] = File_Load("effect/field/ef050060.efc", 0, 0, -1, 0, 0);
    on = 1;
    EffectSystem_AddPack((int)poem->effectPacks[0], 1, 0);
    poem->effectPacks[1] = File_Load("effect/field/ef050560.efc", 0, 0, -1, 0, 0);
    EffectSystem_AddPack((int)poem->effectPacks[1], 1, 0);
    if (!EffectSystem_IsOpen()) {
        EffectSystem_Open();
        poem->ownsEffects = on;
    }
    lay = (char *)Poem_MakeDatPath(poem);
    anm = (char *)Poem_MakeMobPath(poem);
    tex = (char *)Poem_MakeTxbPath(poem);
    texid = Poem_GetTextId(poem);
    if (!LayoutRes_Load("interface/poem/cpt_title.dat", 0x40E, (void *)1) || !LayoutRes_Load(lay, 0x40F, (void *)1) ||
        !ResTable_Add("interface/poem/cpt_title.mob", 0x418) || !ResTable_Add(anm, 0x419) ||
        !TexBank_Load(tex, texid, 0))
        return;
    Layout_Setup(&poem->title, 0x40E, 0x418, texid, 1, 1);
    Layout_SetLayer(&poem->title, 1);
    for (i = 0; i < 1; i++)
        Layout_SetPartNamed(&poem->title, (const char *)g_PoemTitleParts[i].a, g_PoemTitleParts[i].b);
    Layout_SetFlags(&poem->title, g_LayoutHidden);
    Layout_Setup(&poem->poem, 0x40F, 0x419, texid, 1, 1);
    Layout_SetLayer(&poem->poem, 1);
    Layout_SetFlags(&poem->poem, g_LayoutHidden);
    Layout_ShowPartNamed(&poem->poem, "light", 0);
    k = poem->kind;
    if (k >= 0 && (unsigned int)k < 9) {
        poem->count = g_PoemSequences[k].b;
    } else {
        poem->count = 0;
        poem->step = 0;
        poem->finished = on;
    }
    Task_AddChild((Task *)g_RootTask, (Task *)poem);
    Task_SetPriority((Task *)poem, 7);
}
}
