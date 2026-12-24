#ifndef GAME_PRIM_FILTER_FUNCS_H
#define GAME_PRIM_FILTER_FUNCS_H

extern "C" {
void PrimFilter_Capture(void);
void PrimFilter_ClearFlags(unsigned int m);
void *PrimFilter_GetBuffer(void);
void PrimFilter_InitBuffer(void);
void PrimFilter_SetFlags(unsigned int m);
}

#endif
