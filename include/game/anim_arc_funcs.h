#ifndef GAME_ANIM_ARC_FUNCS_H
#define GAME_ANIM_ARC_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int AnimArc_GetEntry(void *arc, void *out, int index);
char *AnimArc_GetEntryData(char *base, void *header, int index);
int AnimArc_ReadEntry(char *base, void *header, void *out, int index);
int AnimArc_ReadHeader(const void *src, void *dst);
#ifdef __cplusplus
}
#endif

#endif
