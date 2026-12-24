#include "game/actor_funcs.h"
#include "game/save.h"

extern "C" {
extern Vec3W g_SavedPlayerPos;
extern float g_SavedPlayerYaw;
void *CharaData_Find(int);
void CharaData_Free(void *);
void CharaPack_ReleaseByCharaId(int);
void Chara_ReleaseResources(Actor *, int);

void Player_ReleaseModel(void)
{
    int id = g_Save.playerId;
    if (id != -1) {
        Actor *player = Actor_FindById(id);
        if (player) {
            Vec3W pos;
            Vec3W *current = (Vec3W *)Actor_BackupPos(player);
            if (current)
                pos = *current;
            g_SavedPlayerPos = pos;
            g_SavedPlayerYaw = Actor_GetYaw(player);
            Chara_ReleaseResources(player, 1);
            void *entry = CharaData_Find(id);
            if (entry) {
                CharaData_Free(entry);
                CharaPack_ReleaseByCharaId(id);
            }
        }
    }
}
}
