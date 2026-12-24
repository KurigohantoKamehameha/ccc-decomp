#ifndef GAME_ANIM_ARC_FUNCS_H
#define GAME_ANIM_ARC_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int AnimArc_GetEntry(void *a, void *out, int idx);
char *AnimArc_GetEntryData(char *base, void *h, int idx);
int AnimArc_ReadEntry(char *b, void *r, void *out, int idx);
int AnimArc_ReadHeader(const void *s, void *d);
#ifdef __cplusplus
}
#endif

#endif
