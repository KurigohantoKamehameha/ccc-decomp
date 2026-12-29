#ifndef GAME_SG_LINES_FUNCS_H
#define GAME_SG_LINES_FUNCS_H

typedef struct SgLine SgLine;

#ifdef __cplusplus
extern "C" {
#endif
void SgLines_Clear(SgLine (*rows)[2]);
SgLine *SgLines_Ctor(SgLine *lines);
#ifdef __cplusplus
}
#endif

#endif
