#include "game/actor_flag_groups.h"
#include "game/save.h"
#include "game/types.h"

typedef struct {
    char pad00[0x20];
    int enabled;
} RenderSettings;

typedef struct {
    FlagActor base;
    char pad4C[0x24];
    int mode;
    char pad74[0x948 - 0x74];
    RenderSettings *settings;
    char pad94C[0x10];
    unsigned drawFlags;
    int active;
    char pad964[0xA24 - 0x964];
    float y;
} RenderActor;

extern int func_08996A84(void);
extern void func_0899699C(int);
extern void sceGuBlendFunc(int, int, int, int, int);
extern void sceGuTexFunc(int, int);
extern void sceGuDisable(int, int);
extern void sceGuEnable(int);
extern void sceGuAmbient(unsigned);
extern void sceGuDepthMask(int);
extern void Vfpu_Mat4Identity(Mat4 *);
extern void sceGuSetMatrix(int, Mat4 *);
extern int Field_HasFlag(unsigned);
extern int func_088092C8(int, int, float);
extern void sceGuSetAllStatus(int);

void func_08817378(void)
{
    Mat4 matrix;
    int saved = func_08996A84();
    func_0899699C(9);
    func_0899699C(5);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuTexFunc(0, 1);
    sceGuDisable(7, 0);
    sceGuEnable(1);
    sceGuAmbient(0xFF9B9B9B);
    sceGuDepthMask(1);
    Vfpu_Mat4Identity(&matrix);
    sceGuSetMatrix(2, &matrix);
    int i;
    for (i = 0; i < 4; ++i) {
        ActorNode *head = &g_ActorMgr.groups[i].head;
        ActorNode *node;
        for (node = head->next; node != head; node = node->next) {
            RenderActor *actor = (RenderActor *)node->actor;
            int draw = 0;
            if (actor->base.flags[1] & 0x4000) continue;
            if (actor->base.status & 0x8004) continue;
            if (actor->mode == 5) continue;
            if (actor->settings->enabled == 1) draw = 1;
            else if (Field_HasFlag(0x200)) draw = 1;
            else if (actor->active) {
                if (g_GameState.area == 156 || g_GameState.area == 157) draw = 0;
                else draw = (actor->drawFlags & 0x80000000u) != 0;
            }
            if (draw) func_088092C8((int)actor, 0, actor->y);
        }
    }
    sceGuSetAllStatus(saved);
}
