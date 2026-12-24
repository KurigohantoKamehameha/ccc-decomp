#include "game/funcs.h"
#include "game/vec.h"
#include "game/game_camera.h"
#include "game/dungeon_damage.h"

extern "C" {
extern struct GameCamera *g_Camera;
void Camera_Project(void *, struct Vec4 *, void *);

int DungeonDamage_Add(struct DungeonDamage *o, void *p1, int p2, int p3, int p4, int p5)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (!(o->slots[i].flags & 1)) {
            void *cam = &g_Camera->camera;
            struct Vec4 v;
            if (p2 < 0) {
                Mob_Play((int)o->slots[i].mob, -1, 0, 0);
            } else {
                Mob_Play((int)o->slots[i].mob, -1, 1, 0);
            }
            Camera_Project(cam, &v, p1);
            o->slots[i].amount = p2;
            o->slots[i].x = v.x;
            o->slots[i].y = v.y;
            o->slots[i].color = p3;
            o->slots[i].flags = 1;
            o->slots[i].delay = p4;
            if (p4 == 0) {
                o->slots[i].flags |= 2;
            }
            if (p5 != 0) {
                o->slots[i].flags |= 4;
            }
            return 1;
        }
    }
    return 0;
}
}
