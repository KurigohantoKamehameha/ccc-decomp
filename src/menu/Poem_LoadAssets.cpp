#include "game/addr.h"
#include "game/unsized.h"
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

extern struct Pair g_PoemTitleParts[UNSIZED];
extern struct Ent g_PoemSequences[9];

void Poem_LoadAssets(Poem *poem)
{
    char *layoutPath;
    char *motionPath;
    char *texturePath;
    int bank;
    unsigned int i;
    int kind;
    int yes;
    FadeRect_FadeIn((FadeRect *)poem->fade);
    Sound_LoadBank(g_Sound, 0xB);
    poem->effectPacks[0] = File_Load("effect/field/ef050060.efc", 0, 0, -1, 0, 0);
    yes = 1;
    EffectSystem_AddPack((Addr)poem->effectPacks[0], 1, 0);
    poem->effectPacks[1] = File_Load("effect/field/ef050560.efc", 0, 0, -1, 0, 0);
    EffectSystem_AddPack((Addr)poem->effectPacks[1], 1, 0);
    if (!EffectSystem_IsOpen()) {
        EffectSystem_Open();
        poem->ownsEffects = yes;
    }
    layoutPath = (char *)Poem_MakeDatPath(poem);
    motionPath = (char *)Poem_MakeMobPath(poem);
    texturePath = (char *)Poem_MakeTxbPath(poem);
    bank = Poem_GetTextId(poem);
    if (!LayoutRes_Load("interface/poem/cpt_title.dat", 0x40E, (int)1) || !LayoutRes_Load(layoutPath, 0x40F, (int)1) ||
        !ResTable_Add("interface/poem/cpt_title.mob", 0x418) || !ResTable_Add(motionPath, 0x419) ||
        !TexBank_Load(texturePath, bank, 0))
        return;
    Layout_Setup(&poem->title, 0x40E, 0x418, bank, 1, 1);
    Layout_SetLayer(&poem->title, 1);
    for (i = 0; i < 1; i++)
        Layout_SetPartNamed(&poem->title, (const char *)AS_POINTER(g_PoemTitleParts[i].a), g_PoemTitleParts[i].b);
    Layout_SetFlags(&poem->title, g_LayoutHidden);
    Layout_Setup(&poem->poem, 0x40F, 0x419, bank, 1, 1);
    Layout_SetLayer(&poem->poem, 1);
    Layout_SetFlags(&poem->poem, g_LayoutHidden);
    Layout_ShowPartNamed(&poem->poem, "light", 0);
    kind = poem->kind;
    if (kind >= 0 && (unsigned int)kind < 9) {
        poem->count = g_PoemSequences[kind].b;
    } else {
        poem->count = 0;
        poem->step = 0;
        poem->finished = yes;
    }
    Task_AddChild(g_RootTask, (Task *)poem);
    Task_SetPriority((Task *)poem, 7);
}
}
