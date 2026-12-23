#include "game/vec.h"
#include "game/field_obj.h"
struct M { char p[0x10]; float x, y, z; };
struct R1 { struct M *m; };

extern "C" void Model_BuildMatrix(struct M *);
static inline void SetPos(struct M *m, struct Vec3WA *v){ if (v) { m->x = v->x; m->y = v->y; m->z = v->z; } Model_BuildMatrix(m); }
template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v < lo ? lo : hi < v ? hi : v; }
extern "C" void FieldObj_UpdateMove(struct FieldObj *s){
 if (s->fadeDuration) { if (s->fadeTime != s->fadeDuration) { struct Vec3WA v; v.x = s->fadeFrom.x + (s->fadeTo.x - s->fadeFrom.x) / s->fadeDuration * s->fadeTime; v.y = s->fadeFrom.y + (s->fadeTo.y - s->fadeFrom.y) / s->fadeDuration * s->fadeTime; v.z = s->fadeFrom.z + (s->fadeTo.z - s->fadeFrom.z) / s->fadeDuration * s->fadeTime; s->position = v;
 if (((struct R1 *)s->f4C) && ((struct R1 *)s->f4C)->m) { struct Vec3WA *q = &s->position; SetPos(((struct R1 *)s->f4C)->m, q); }; }
 s->fadeTime++; s->fadeTime = Clamp(s->fadeDuration, 0, s->fadeTime); } }
