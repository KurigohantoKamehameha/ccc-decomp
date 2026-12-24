#include "game/layout.h"

struct Pair { int a; int b; };
struct Ent { int a; int b; int c; };
struct O { char p0[0x50]; Layout title; Layout poem; char fade[0x34]; int kind; void *effectPack; void *effectPack2; char p150[8]; int step; int count; char p160[8]; unsigned char finished; unsigned char ownsEffects; };
extern void *g_Sound;
extern void *g_TaskList;
extern int g_LayoutHidden;
extern char D_089BD4CC[1], D_089BD4E8[1], D_089BD504[1], D_089BD524[1], D_089BD554[1];
extern struct Pair D_089BD54C[1];
extern struct Ent D_089BD460[9];
void FadeRect_FadeIn(void *); void Sound_LoadBank(void *, int); void *File_Load(char *, int, void *, int, void *, int); void EffectSystem_AddPack(void *, int, int); int EffectSystem_IsOpen(void); void EffectSystem_Open(void);
char *Poem_MakeDatPath(struct O *); char *Poem_MakeMobPath(struct O *); char *Poem_MakeTxbPath(struct O *); int Poem_GetTextId(struct O *);
int LayoutRes_Load(char *, int, int); int ResTable_Add(char *, int); int TexBank_Load(char *, int, int);
void Layout_Setup(Layout *, int, int, int, int, int); void Layout_SetLayer(Layout *, int); void Layout_SetPartNamed(Layout *, int, int); void Layout_SetFlags(Layout *, int); void Layout_ShowPartNamed(Layout *, char *, int);
void List_PushBack(void *, void *); void Task_SetPriority(void *, int);
void Poem_LoadAssets(struct O *o)
{
    char *lay;
    char *anm;
    char *tex;
    int texid;
    unsigned int i;
    int k;
    int on;
    FadeRect_FadeIn(o->fade);
    Sound_LoadBank(g_Sound, 0xB);
    o->effectPack = File_Load(D_089BD4CC, 0, 0, -1, 0, 0);
    on = 1;
    EffectSystem_AddPack(o->effectPack, 1, 0);
    o->effectPack2 = File_Load(D_089BD4E8, 0, 0, -1, 0, 0);
    EffectSystem_AddPack(o->effectPack2, 1, 0);
    if (!EffectSystem_IsOpen()) {
        EffectSystem_Open();
        o->ownsEffects = on;
    }
    lay = Poem_MakeDatPath(o);
    anm = Poem_MakeMobPath(o);
    tex = Poem_MakeTxbPath(o);
    texid = Poem_GetTextId(o);
    if (!LayoutRes_Load(D_089BD504, 0x40E, 1) || !LayoutRes_Load(lay, 0x40F, 1) || !ResTable_Add(D_089BD524, 0x418) ||
        !ResTable_Add(anm, 0x419) || !TexBank_Load(tex, texid, 0))
        return;
    Layout_Setup(&o->title, 0x40E, 0x418, texid, 1, 1);
    Layout_SetLayer(&o->title, 1);
    for (i = 0; i < 1; i++)
        Layout_SetPartNamed(&o->title, D_089BD54C[i].a, D_089BD54C[i].b);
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
    List_PushBack(g_TaskList, o);
    Task_SetPriority(o, 7);
}
