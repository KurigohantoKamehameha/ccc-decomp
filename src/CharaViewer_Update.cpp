#include "game/save.h"
#include "game/chara_viewer.h"
struct Actor { char pad[0x1C04]; virtual void Refresh(); };


extern "C" Actor *Actor_FindById(int);
extern "C" int MenuInput_IsLHeld(void);
extern "C" int MenuInput_IsRHeld(void);
extern "C" void Actor_SetShapeEnabled(Actor *, int);
extern "C" void CharaViewer_Update(CharaViewer *u)
{
    if (u->active) {
        int id = g_Save.playerId;
        if (id != -1) {
            Actor *a = Actor_FindById(id);
            if (a) {
                if (MenuInput_IsLHeld()) u->angle += 0.2f;
                else if (MenuInput_IsRHeld()) u->angle -= 0.2f;
                a->Refresh();
                Actor_SetShapeEnabled(a, 0);
            }
        }
    }
}
