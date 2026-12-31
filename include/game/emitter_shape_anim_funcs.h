#ifndef GAME_EMITTER_SHAPE_ANIM_FUNCS_H
#define GAME_EMITTER_SHAPE_ANIM_FUNCS_H

#include "game/addr.h"

typedef struct ShapeKeyAnim ShapeKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void EmitterShapeAnim_Init(ShapeKeyAnim *shapeKeyAnim, int keys);
void EmitterShapeAnim_Interpolate(ShapeKeyAnim *shapeKeyAnim, void *outSize, void *outRotation, void *keys, unsigned char stride, void *current, float ratio);
void EmitterShapeAnim_Update(ShapeKeyAnim *shapeKeyAnim, Addr keys);
#ifdef __cplusplus
}
#endif

#endif
