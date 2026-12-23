extern "C" {

#include "game/save.h"
#include "game/pad.h"
struct Model { int f0; int handle; };
struct MapData { char pad0[0x14A0]; unsigned int flags; };
struct Map { char pad0[0x88]; MapData *data; };
struct Holder { int f0; Map *map; };
struct DungeonHud { char pad0[0x48]; Holder *holder; };
extern DungeonHud *g_DungeonHud;
struct Hud { char pad0[0x48]; Model *a; Model *b; char pad50[0x15C - 0x50]; unsigned int flags; };
bool func_08805724();
void func_088E6D64(Model *m);
void DungeonLog_Update(Hud *h);
void DungeonHud_UpdateMessage(Hud *h);
void DungeonHud_UpdateGauges(Hud *h);
void func_088E48E4(int handle, int a, int b, int c);
static inline bool Pad_NoPress() { return g_Pad.btn[0].pressed == 0; }
void DungeonHud_Update(Hud *h)
{
    if ((g_GameState.flags & 0x10) == 0)
        return;
    if ((h->flags & 1) == 0 || (h->flags & 0x20) != 0)
        return;
    if (g_GameState.f0 == 0) {
        if (!func_08805724() && Pad_NoPress()) {
            h->flags ^= 8;
            g_DungeonHud->holder->map->data->flags ^= 4;
        }
        func_088E6D64(h->b);
        DungeonLog_Update(h);
        DungeonHud_UpdateMessage(h);
    }
    if ((h->flags & 4) == 0) {
        func_088E6D64(h->a);
        DungeonHud_UpdateGauges(h);
        func_088E48E4(h->a->handle, 0, 0, 0);
    }
    func_088E48E4(h->b->handle, 0, 0, 0);
}

}
