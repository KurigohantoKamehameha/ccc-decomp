#ifndef GAME_TRAIL_FUNCS_H
#define GAME_TRAIL_FUNCS_H

#include "game/addr.h"

typedef struct Rgba Rgba;
typedef struct Trail Trail;
typedef struct TrailView TrailView;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void Trail_AddPoint(Trail *trail, float *matrix, float width, float maxLen);
int Trail_BuildTexVertices(Trail *trail, TrailView *out, Rgba *color, int arg3);
int Trail_BuildVertices(Trail *trail, TrailView *out, Rgba *rgba, int arg3);
int Trail_CountActive(Trail *trail);
void Trail_Delete(Trail *trail);
void Trail_Draw(void *trail, unsigned char count, Addr matrix, int type, void *color, float width, float maxLen);
void Trail_DrawStrip(Trail *trail, unsigned char type, unsigned char count, unsigned char *color);
void Trail_DropOldest(Trail *trail, float arg1);
int Trail_IsDone(Trail *trail);
void Trail_MarkDirty(Trail *trail);
Trail *Trail_New(int count, const Vec3 *axis);
#ifdef __cplusplus
}
#endif

#endif
