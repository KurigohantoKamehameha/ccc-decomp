#ifndef GAME_SHAPE_KEYS_FUNCS_H
#define GAME_SHAPE_KEYS_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int ShapeKeys_GetRotationOrder(char *p);
unsigned short ShapeKeys_GetShape(char *p);
unsigned short ShapeKeys_IsAttachRotated(char *p);
#ifdef __cplusplus
}
#endif

#endif
