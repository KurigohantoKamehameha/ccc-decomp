#ifndef GAME_SG_LINE_FUNCS_H
#define GAME_SG_LINE_FUNCS_H

typedef struct SgLine SgLine;

#ifdef __cplusplus
extern "C" {
#endif
void SgLine_Clear(SgLine *line);
void *SgLine_Ctor(void *p, int b, int c, int d);
#ifdef __cplusplus
}
#endif

#endif
