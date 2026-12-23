struct Q { int v[4]; };
struct S { char pad[0x630]; int m; };
extern "C" void Actor_GetHeadPos(S *, Q *); extern "C" int Actor_GetRotation(S *); extern "C" void LookAt_StartMode(void *, int, Q *, int);
extern "C" void Actor_StartLookAtMode(S *s, int b){ Q q; int *m = &s->m; Actor_GetHeadPos(s, &q); LookAt_StartMode(m, b, &q, Actor_GetRotation(s)); }
