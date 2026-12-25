#ifndef GAME_VOLATILE_MEM_FUNCS_H
#define GAME_VOLATILE_MEM_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int VolatileMem_IsLocked(void);
unsigned int VolatileMem_Lock(unsigned int *base, unsigned int *size);
void VolatileMem_Unlock(void);
#ifdef __cplusplus
}
#endif

#endif
