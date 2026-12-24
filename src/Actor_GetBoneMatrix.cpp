#include "game/actor.h"

extern "C" void Model_GetWorldMatrixById(void *, int, void *);
extern "C" void *memcpy(void *, const void *, unsigned);
extern "C" int Actor_GetBoneMatrix(struct Actor *s, int a, void *dst){ char buf[0x40]; Model_GetWorldMatrixById(&s->resource.flags, a, buf); memcpy(dst, buf, 0x40); return 1; }
