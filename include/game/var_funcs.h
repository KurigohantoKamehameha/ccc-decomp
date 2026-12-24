#ifndef GAME_VAR_FUNCS_H
#define GAME_VAR_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int Var_AddClamp(int id, int add, int lo, int hi);
void Var_CountItemUse(int add);
unsigned int Var_Get(int param_1);
void Var_Set(int param_1, unsigned int param_2);
#ifdef __cplusplus
}
#endif

#endif
