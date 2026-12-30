#ifndef GAME_SG_LINE_FUNCS_H
#define GAME_SG_LINE_FUNCS_H

typedef struct SgLine SgLine;

#ifdef __cplusplus
extern "C" {
#endif
void SgLine_Clear(SgLine *line);
void *SgLine_Ctor(void *line, int unused0, int unused1, int unused2);
#ifdef __cplusplus
}
#endif

#endif
