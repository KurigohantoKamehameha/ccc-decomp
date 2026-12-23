#include "game/layout.h"

typedef struct {
    int field0;
    void *mob;
    char pad8[0x14];
    int *motion;
} Display;

typedef struct {
    char pad[0x48];
    Display *display;
    char pad4C[4];
    Layout scene;
    char file[0xC];
    char padBC[0x134];
    int field1F0;
} Menu;

extern const char D_089B7DC8[1], D_089B7DEC[1], D_089B7E10[1], D_089B7E38[1];
extern const char D_089B7E58[1], D_089B7E64[1], D_089B7E70[1];
extern void FileBuf_Load(void *, const char *);
extern int TexBank_Load(const char *, int, int);
extern void *LayoutRes_Load(const char *, int, int);
extern int ResTable_Add(const char *, int);
extern void *LayoutRes_Get(int, int);
extern void Mob_MoveRootParts(void *, float *);
extern void Mob_SetFrame(void *, int);
extern void Mob_SetPriority(void *, int);
extern void Mob_SetPartFlags(void *, int);
extern Display *Mob_CreateOrFail(int, void *, int, int, int);
extern void MenuIndicator_Init(void *);
extern void Layout_SetPriority(Layout *, int);
extern void Layout_SetLayer(Layout *, int);
extern int Mob_FindPart(void *, const char *);
extern void Mob_SetPartFrame(void *, int, int);
extern void Mob_SetPartImage(void *, int, int, int);

void ModeSelect_LoadAssets(Menu *menu)
{
    float position[4];
    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;
    menu->field1F0 = 0;

    FileBuf_Load(menu->file, D_089B7DC8);
    TexBank_Load(D_089B7DEC, 0x105, 0);
    LayoutRes_Load(D_089B7E10, 0x4B, 1);
    int motion = 0x22;
    ResTable_Add(D_089B7E38, 0x22);
    Mob_MoveRootParts(LayoutRes_Get(0x4B, 1), position);
    Mob_SetFrame(LayoutRes_Get(0x4B, 1), 0x105);
    Mob_SetPriority(LayoutRes_Get(0x4B, 1), 0xB);
    Mob_SetPartFlags(LayoutRes_Get(0x4B, 1), 0x200);
    void *layout = LayoutRes_Get(0x4B, 1);
    menu->display = Mob_CreateOrFail(1, layout, -1, 0, 0);
    *menu->display->motion = motion;

    Layout *scene = &menu->scene;
    MenuIndicator_Init(scene);
    Layout_SetPriority(scene, 0xB);
    Layout_SetLayer(scene, 0);

    int part = Mob_FindPart(menu->display->mob, D_089B7E58);
    if (part != -1) {
        Mob_SetPartFrame(menu->display->mob, part, 0x134);
        Mob_SetPartImage(menu->display->mob, part, 0, 0x134000C);
    }
    part = Mob_FindPart(menu->display->mob, D_089B7E64);
    if (part != -1) {
        Mob_SetPartFrame(menu->display->mob, part, 0x134);
        Mob_SetPartImage(menu->display->mob, part, 0, 0x134000C);
    }
    part = Mob_FindPart(menu->display->mob, D_089B7E70);
    if (part != -1) {
        Mob_SetPartFrame(menu->display->mob, part, 0x134);
        Mob_SetPartImage(menu->display->mob, part, 0, 0x1340011);
    }
}
