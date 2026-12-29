#ifndef GAME_VAR_FUNCS_H
#define GAME_VAR_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int Var_AddClamp(int id, int add, int lo, int hi);
void Var_CountItemUse(int add);
unsigned int Var_Get(int id);
void Var_Set(int id, unsigned int value);
#ifdef __cplusplus
}
#endif

#endif
