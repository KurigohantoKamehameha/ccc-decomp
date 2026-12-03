extern "C" {
typedef struct V V;
typedef struct P P;
struct V { float x, y; int pad[2]; };
struct P { short a; short b; };
extern void Layout_GetPartPos(void *, int, V *); extern void func_088B779C(void *, int, V *);
extern void func_088B8B88(void *s, P *p){ short a = p->a; short b = p->b; if ((a | b) < 0) return; V u, v; u.x = 0.0f; u.y = 0.0f; Layout_GetPartPos(s, a, &u); v.x = 0.0f; v.y = 0.0f; Layout_GetPartPos(s, b, &v); float t = u.y; u.y = v.y; v.y = t; func_088B779C(s, a, &u); func_088B779C(s, b, &v); }

}
