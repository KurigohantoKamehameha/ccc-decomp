#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_pack_funcs.h"
#include "game/player_funcs.h"

extern "C" {
extern Vec3W g_SavedPlayerPos;
extern float g_SavedPlayerYaw;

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
                CharaData_Free((CharacterData *)entry);
                CharaPack_ReleaseByCharaId(id);
            }
        }
    }
}
}
