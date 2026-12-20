#include "game/asset_selection.h"
#include "game/save.h"
struct Layout { int f0; void *f4; };
struct Menu { char pad[0x48]; Layout *layout; char pad4C[0x15C - 0x4C]; unsigned int flags; };
extern "C" {
extern char D_089BBD48[];
int func_088B9E00(Layout *, const char *);
AssetSelection func_088A3E14(void);
void func_088BA1C8(Layout *, int, unsigned char);
void func_088E4AC0(void *, int, float, float);
void func_088C294C(Menu *);
void func_088A3D44(AssetSelection *, int);
void func_088C19B0(Menu *);
void DungeonHud_DrawMessage(Menu *);
bool func_08805724();
void DungeonHud_DrawOverlay(Menu *);
void func_088C1E50(Menu *);
void func_088C211C(Menu *);
void func_088C226C(Menu *);

void DungeonHud_Draw(Menu *m)
{
    if (!(g_GameState.flags & 0x10))
        return;
    if (!(m->flags & 1))
        return;
    if (m->flags & 0x20)
        return;
    if (!(m->flags & 4)) {
        int idx = func_088B9E00(m->layout, D_089BBD48);
        AssetSelection sel;
        sel = func_088A3E14();
        func_088BA1C8(m->layout, idx, sel.valid);
        func_088E4AC0(m->layout->f4, 0, 0.0f, 0.0f);
        func_088C294C(m);
        func_088A3D44(&sel, 2);
    }
    if (!(m->flags & 0x10)) {
        func_088C19B0(m);
        DungeonHud_DrawMessage(m);
    }
    if (m->flags & 4)
        return;
    if (m->flags & 8) {
        if (!func_08805724() && !(m->flags & 2))
            DungeonHud_DrawOverlay(m);
    } else if (!(m->flags & 2)) {
        func_088C1E50(m);
    }
    func_088C211C(m);
    func_088C226C(m);
}
}
