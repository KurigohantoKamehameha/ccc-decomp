struct S { char pad[0x3F0]; int x; };
extern "C" void Model_GetWorldMatrixById(void *, int, void *);
extern "C" void *memcpy(void *, const void *, unsigned);
extern "C" int Actor_GetBoneMatrix(struct S *s, int a, void *dst){ char buf[0x40]; Model_GetWorldMatrixById(&s->x, a, buf); memcpy(dst, buf, 0x40); return 1; }
