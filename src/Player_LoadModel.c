#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor.h"
typedef struct { char pad[8]; int id, model; char gap10[0xCB6]; short option; } Save;
extern Save g_Save;
extern char g_SavedPlayerPos[1];
extern float g_SavedPlayerYaw;
extern Actor *Chara_LoadModel(void *,void *,int,int,int,int,void *,short,void *,int,int,void *,void *,void *,void *);
extern Actor *Actor_FindByKind(int);
void Player_LoadModel(int model)
{
    Save *save = &g_Save;
    int id = save->id;
    if (id != -1) {
        Actor *actor = Chara_LoadModel(0, 0, id, -1, -1, 1, 0, save->option, 0, model, 1, 0, 0, 0, 0);
        if (actor) {
            Actor *other;
            Actor_SetPosVec(actor, g_SavedPlayerPos);
            Actor_SetRotY(actor, g_SavedPlayerYaw);
            other = Actor_FindByKind(1);
            if (other) {
                other->leader = actor;
                actor->partner = other;
            }
        }
    }
    save->model = model;
    Var_Set(0x12, model);
}
