#ifndef GAME_SHAPE_KEYS_FUNCS_H
#define GAME_SHAPE_KEYS_FUNCS_H

extern "C" {
int ShapeKeys_GetRotationOrder(char *p);
unsigned short ShapeKeys_GetShape(char *p);
unsigned short ShapeKeys_IsAttachRotated(char *p);
}

#endif
