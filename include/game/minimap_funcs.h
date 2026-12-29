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
void Minimap_Draw(Minimap *map, Marks *marks, float X, float Y, Vec3 *c, int field, float scale, int radius, int alpha, int pri, int mode);
MinimapMark *Minimap_FindEnemyFlag(MinimapMarks *minimapMarks, int key);
void Minimap_InitGlobal(void);
int Minimap_Load(MinimapMarks *minimapMarks);
void Minimap_Release(MinimapMarks *minimapMarks);
void Minimap_RevealAll(Minimap *minimap, unsigned int area);
void Minimap_RevealAround(Minimap *m, Vec3 *pos, int area);
void Minimap_SetEnemyFlag(int a, int b, unsigned char v);
#ifdef __cplusplus
}
#endif

#endif
