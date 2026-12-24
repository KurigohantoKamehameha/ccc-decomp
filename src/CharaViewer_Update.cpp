#include "game/save.h"
#include "game/chara_viewer.h"
#include "game/actor_funcs.h"

struct ViewerActor {
    char pad[0x1C04];
    virtual void Refresh();
};

extern "C" int MenuInput_IsLHeld(void);
extern "C" int MenuInput_IsRHeld(void);

extern "C" void CharaViewer_Update(CharaViewer *charaViewer)
{
    if (charaViewer->active) {
        int id = g_Save.playerId;
        if (id != -1) {
            Actor *a = Actor_FindById(id);
            if (a) {
                if (MenuInput_IsLHeld())
                    charaViewer->angle += 0.2f;
                else if (MenuInput_IsRHeld())
                    charaViewer->angle -= 0.2f;
                ((ViewerActor *)a)->Refresh();
                Actor_SetShapeEnabled(a, 0);
            }
        }
    }
}
