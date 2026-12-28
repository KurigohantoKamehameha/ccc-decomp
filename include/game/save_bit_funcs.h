#ifndef GAME_SAVE_BIT_FUNCS_H
#define GAME_SAVE_BIT_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int SaveBit_Get(int charaIndex, int bitIndex, int row);
void SaveBit_Set(int charaIndex, int bitIndex, int row);
#ifdef __cplusplus
}
#endif

#endif
