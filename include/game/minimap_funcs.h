#ifndef GAME_MINIMAP_FUNCS_H
#define GAME_MINIMAP_FUNCS_H

#include "game/addr.h"

typedef struct Marks Marks;
typedef struct Minimap Minimap;
typedef struct MinimapMark MinimapMark;
typedef struct MinimapMarks MinimapMarks;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void Minimap_ClearEnemyFlags(void);
void Minimap_Draw(Minimap *map, Marks *marks, float screenX, float screenY, Vec3 *c, int field, float scale, int radius, int alpha, int priority, int mode);
MinimapMark *Minimap_FindEnemyFlag(MinimapMarks *minimapMarks, int key);
void Minimap_InitGlobal(void);
int Minimap_Load(MinimapMarks *minimapMarks);
void Minimap_Release(MinimapMarks *minimapMarks);
void Minimap_RevealAll(Minimap *minimap, unsigned int area);
void Minimap_RevealAround(Minimap *m, Vec3 *pos, int area);
void Minimap_SetEnemyFlag(Addr marks, int flagId, unsigned char on);
#ifdef __cplusplus
}
#endif

#endif
