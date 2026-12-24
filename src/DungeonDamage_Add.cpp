#include "game/vec.h"
#include "game/game_camera.h"
#include "game/dungeon_damage.h"
#include "game/camera_funcs.h"
#include "game/dungeon_damage_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
extern struct GameCamera *g_Camera;

int DungeonDamage_Add(DungeonDamage *dungeonDamage, void *p1, int p2, int p3, int p4, int p5, int arg6, int arg7)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (!(dungeonDamage->slots[i].flags & 1)) {
            void *cam = &g_Camera->camera;
            struct Vec4 v;
            if (p2 < 0) {
                Mob_Play(dungeonDamage->slots[i].mob, -1, 0, 0);
            } else {
                Mob_Play(dungeonDamage->slots[i].mob, -1, 1, 0);
            }
            Camera_Project((Camera *)cam, (Vec3 *)&v, (Vec3 *)p1);
            dungeonDamage->slots[i].amount = p2;
            dungeonDamage->slots[i].x = v.x;
            dungeonDamage->slots[i].y = v.y;
            dungeonDamage->slots[i].color = p3;
            dungeonDamage->slots[i].flags = 1;
            dungeonDamage->slots[i].delay = p4;
            if (p4 == 0) {
                dungeonDamage->slots[i].flags |= 2;
            }
            if (p5 != 0) {
                dungeonDamage->slots[i].flags |= 4;
            }
            return 1;
        }
    }
    return 0;
}
}
