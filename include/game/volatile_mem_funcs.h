#ifndef GAME_VOLATILE_MEM_FUNCS_H
#define GAME_VOLATILE_MEM_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int VolatileMem_IsLocked(void);
unsigned int VolatileMem_Lock(unsigned int *param_1, unsigned int *param_2);
void VolatileMem_Unlock(void);
#ifdef __cplusplus
}
#endif

#endif
