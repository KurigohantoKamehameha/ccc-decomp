#ifndef GAME_EMITTER_SHAPE_ANIM_FUNCS_H
#define GAME_EMITTER_SHAPE_ANIM_FUNCS_H

typedef struct ShapeKeyAnim ShapeKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void EmitterShapeAnim_Init(ShapeKeyAnim *shapeKeyAnim, int k);
void EmitterShapeAnim_Interpolate(ShapeKeyAnim *shapeKeyAnim, void *o1, void *o2, void *q, unsigned char m, void *c, float f);
void EmitterShapeAnim_Update(ShapeKeyAnim *shapeKeyAnim, int k);
#ifdef __cplusplus
}
#endif

#endif
