#ifndef GAME_PRIM_FILTER_FUNCS_H
#define GAME_PRIM_FILTER_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void PrimFilter_Capture(void);
void PrimFilter_ClearFlags(unsigned int flags);
void *PrimFilter_GetBuffer(void);
void PrimFilter_InitBuffer(void);
void PrimFilter_SetFlags(unsigned int flags);
#ifdef __cplusplus
}
#endif

#endif
