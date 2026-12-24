#ifndef GAME_MINIMAP_FUNCS_H
#define GAME_MINIMAP_FUNCS_H

typedef struct Marks Marks;
typedef struct Minimap Minimap;
typedef struct MinimapMark MinimapMark;
typedef struct MinimapMarks MinimapMarks;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void Minimap_ClearEnemyFlags(void);
void Minimap_Draw(Minimap *map, Marks *marks, Vec3 *c, int field, int radius, int alpha, int pri, int mode, float X, float Y, float scale);
MinimapMark *Minimap_FindEnemyFlag(MinimapMarks *minimapMarks, int key);
void Minimap_InitGlobal(void);
int Minimap_Load(MinimapMarks *minimapMarks);
void Minimap_Release(MinimapMarks *minimapMarks);
void Minimap_RevealAll(int param_1, unsigned int param_2);
void Minimap_RevealAround(Minimap *m, Vec3 *pos, int area);
void Minimap_SetEnemyFlag(int a, int b, unsigned char v);
#ifdef __cplusplus
}
#endif

#endif
