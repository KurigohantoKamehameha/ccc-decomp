#include "game/screen_state.h"
#include "game/layout.h"
#include "game/task_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/osioki_funcs.h"
#include "game/layout_funcs.h"
#include "game/osioki_paths_funcs.h"
#include "game/osioki_globals.h"
#include "game/task_globals.h"

extern "C" {
struct O {
    char p[0x44];
    void *vt;
    char q[0x50 - 0x48];
    char l[7][0x60];
    char text[0xC];
    char state[0x20];
    int mode;
    int modeStep;
    int charaId;
    char r[0x330 - 0x328];
    float offsetX;
    float offsetY;
    char s[0x340 - 0x338];
    int f340;
    int hpAnim;
    int hp;
    int damage;
    char hearts[0x5D0];
    int effectPack;
    int f924;
    int f928;
    int effect;
    unsigned char openedEffects;
};

extern char Osioki_vtable[1];
extern const ScreenStateFunc Osioki_LoadPack_method;
void __vec_new(void *, int, int, void *);
void OsiokiState_Ctor(void *);

void *Osioki_Ctor(void *oArg, int k)
{
    O *o = (O *)oArg;
    int i;
    Task_Ctor((Task *)o, 0);
    o->vt = Osioki_vtable;
    Layout_Init((Layout *)o->l[0]);
    Layout_Init((Layout *)o->l[1]);
    Layout_Init((Layout *)o->l[2]);
    Layout_Init((Layout *)o->l[3]);
    Layout_Init((Layout *)o->l[4]);
    Layout_Init((Layout *)o->l[5]);
    Layout_Init((Layout *)o->l[6]);
    FileBuf_Ctor((FileRef *)o->text);
    OsiokiState_Ctor(o->state);
    o->mode = -1;
    o->modeStep = 0;
    o->charaId = k;
    o->offsetX = 0.0f;
    o->offsetY = 0.0f;
    o->f340 = 0;
    o->hpAnim = -1;
    o->hp = 3;
    o->damage = 0;
    __vec_new(o->hearts, 3, 0x1F0, OsiokiPaths_Ctor);
    o->effectPack = 0;
    o->f924 = 6;
    o->f928 = 6;
    o->effect = 0;
    o->openedEffects = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)o);
    Task_SetPriority((Task *)o, 7);
    Osioki_SetState((ScreenState *)o->state, Osioki_LoadPack_method, 0);
    g_OsiokiHp = o->hp;
    return o;
}
}
