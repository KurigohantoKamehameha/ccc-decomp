#ifndef GAME_TRAIL_FUNCS_H
#define GAME_TRAIL_FUNCS_H

typedef struct Rgba Rgba;
typedef struct Trail Trail;
typedef struct TrailView TrailView;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void Trail_AddPoint(Trail *trail, float *m, float width, float maxLen);
int Trail_BuildTexVertices(Trail *s, TrailView *out, Rgba *col, int arg3);
int Trail_BuildVertices(Trail *t, TrailView *v, Rgba *rgba, int arg3);
int Trail_CountActive(Trail *v);
void Trail_Delete(Trail *p0);
void Trail_Draw(void *trail, unsigned char count, int matrix, int type, void *color, float width, float maxLen);
void Trail_DrawStrip(Trail *o, unsigned char type, unsigned char n, unsigned char *c);
void Trail_DropOldest(Trail *s, float arg1);
int Trail_IsDone(Trail *p0);
void Trail_MarkDirty(Trail *p0);
Trail *Trail_New(int n, const Vec3 *v);
#ifdef __cplusplus
}
#endif

#endif
