#ifndef GAME_LOOK_AT_NPC_FUNCS_H
#define GAME_LOOK_AT_NPC_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int LookAtNpc_FindInTable1(int charaId, int *ids, int *count);
int LookAtNpc_FindInTable2(int charaId, int *ids, int *count);
unsigned int LookAtNpc_HasParams(int charaId);
#ifdef __cplusplus
}
#endif

#endif
