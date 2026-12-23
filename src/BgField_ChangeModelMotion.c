#include "game/bg_field.h"

struct E { unsigned int flags; char p[0xC]; char f10[0x26C - 0x10]; char f26C[4]; int f270; char q[0x6C0 - 0x274]; };

extern char D_08A1FFE4[1];
void *memset(void *, int, unsigned int); int sprintf(char *, const char *, ...); void Motion_Release(void *); void Motion_LoadFileMode4(void *, char *); void Model_AddMotion(void *, void *); void Model_PlayMotion(float, void *, int, int, int, int);
void BgField_ChangeModelMotion(struct BgField *o, int i, int n){ char buf[256]; struct E *e = &((struct E *)o->models)[i]; if (e && (e->flags & 1)) { memset(buf, 0, 0xFF); sprintf(buf, D_08A1FFE4, o->id, n); Motion_Release(e->f26C); Motion_LoadFileMode4(e->f26C, buf); e->f270 = 0; Model_AddMotion(e->f10, e->f26C); Model_PlayMotion(0.0f, e->f10, 0, 0, 1, 0); } }
