struct V { float x, y; int pad[2]; };
struct P { short a; short b; };
extern "C" void Layout_GetPartPos(void *, int, V *); extern "C" void func_088B779C(void *, int, V *);
extern "C" void func_088B8AD0(void *s, P *p){ short a = p->a; short b = p->b; if ((a | b) < 0) return; V u, v; u.x = 0.0f; u.y = 0.0f; Layout_GetPartPos(s, a, &u); v.x = 0.0f; v.y = 0.0f; Layout_GetPartPos(s, b, &v); float t = u.x; u.x = v.x; v.x = t; func_088B779C(s, a, &u); func_088B779C(s, b, &v); }
