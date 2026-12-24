#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor_flag_groups.h"
#include "game/save.h"
#include "game/types.h"
#include "game/actor_funcs.h"

extern "C" {
extern int sceGuGetAllStatus(void);
extern void sceGuDisable(int);
extern void sceGuBlendFunc(int, int, int, int, int);
extern void sceGuTexFunc(int, int);
extern void sceGuSetStatus(int, int);
extern void sceGuEnable(int);
extern void sceGuAmbient(unsigned);
extern void sceGuDepthMask(int);
extern void sceGuSetMatrix(int, Mat4 *);
extern void sceGuSetAllStatus(int);

void ActorMgr_DrawBlobShadows(void)
{
    Mat4 matrix;
    int saved = sceGuGetAllStatus();
    sceGuDisable(9);
    sceGuDisable(5);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuTexFunc(0, 1);
    sceGuSetStatus(7, 0);
    sceGuEnable(1);
    sceGuAmbient(0xFF9B9B9B);
    sceGuDepthMask(1);
    Vfpu_Mat4Identity(&matrix);
    sceGuSetMatrix(2, &matrix);
    int i;
    for (i = 0; i < 4; ++i) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            int draw = 0;
            if (actor->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            if (actor->flags & (ACTOR_CULLED | ACTOR_NO_SHADOW))
                continue;
            if (actor->fadeStep == 5)
                continue;
            if (actor->settings->blobShadow == 1)
                draw = 1;
            else if (Field_HasFlag(0x200))
                draw = 1;
            else if (actor->onGround) {
                if (g_GameState.area == 156 || g_GameState.area == 157)
                    draw = 0;
                else
                    draw = (actor->groundAttr & 0x80000000u) != 0;
            }
            if (draw)
                Actor_DrawBlobShadow(actor, 0, actor->position.y);
        }
    }
    sceGuSetAllStatus(saved);
}
}
