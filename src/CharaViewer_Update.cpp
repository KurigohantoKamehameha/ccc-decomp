#include "game/save.h"
#include "game/chara_viewer.h"
#include "game/actor_funcs.h"
#include "game/chara_viewer_funcs.h"
#include "game/menu_input_funcs.h"

struct ViewerActor {
    char pad[0x1C04];
    virtual void Refresh();
};

void CharaViewer_Update(CharaViewer *charaViewer)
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
