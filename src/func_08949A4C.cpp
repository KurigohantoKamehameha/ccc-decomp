#include "game/vec.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Model { char pad[0xF8]; void *bones; } Model;
typedef struct Node { char pad0[0x30]; float x, y, z; } Node;
typedef struct Obj { char pad0[0x9C]; Vec3 a; Vec3 b; char padB4[0x18A]; short id; short f240; short link; } Obj;
typedef struct Key { int f0; int name; char pad8[0xCD]; unsigned char b0 : 1, mode : 2, b3 : 5; } Key;
Model *func_08944184(void);
int func_089560B4(int);
Obj *func_0894D820(int);
Node *func_0894D8B0(int);
void func_08998788(Vec3 *, float, float, float);
void Vfpu_Vec3Add(Vec3 *, Vec3 *, Vec3 *);
void func_0893F9D4(void *, Vec3 *);
void func_0893F978(void *, Mat4A *);
void func_08946EA0(Vec3 *, Vec3 *, Mat4A *);
void func_089440D4(Vec3A *, void *, int);
void func_08944084(Mat4A *, void *, int);
void func_08949A4C(Obj *o, Vec3 *out, Key *k, int unused, Model *m) {
    unsigned char mode = k->mode;
    Model *md;
    Vec3 v;
    void *w;
    int id;
    if (!mode) { out->x = 0.0f; out->y = 0.0f; out->z = 0.0f; return; }
    md = func_08944184();
    v = m ? o->b : o->a;
    id = func_089560B4(k->name);
    switch (id) {
    case 6: {
        Obj *q = func_0894D820(o->link);
        if (q) {
            Node *p = func_0894D8B0(q->id);
            Vec3 t;
            float x = p->x, y = p->y, z = p->z; func_08998788(&t, x, y, z);
            Vfpu_Vec3Add(&v, &v, &t);
        }
        break;
    }
    case 21:
        w = md->bones;
        if (w) {
            if (mode == 1) { Vec3 t; func_0893F9D4(w, &t); Vfpu_Vec3Add(&v, &t, &v); }
            else if (mode == 2) { Mat4A t; func_0893F978(w, &t); func_08946EA0(&v, &v, &t); }
        }
        break;
    default:
        if ((unsigned)id >= 0x1A && (unsigned)id < 0x402) {
            w = md->bones;
            if (w) {
                if (mode == 1) { Vec3A t; func_089440D4(&t, w, id - 0x1A); Vfpu_Vec3Add(&v, (Vec3 *)&t, &v); }
                else if (mode == 2) { Mat4A t; func_08944084(&t, w, id - 0x1A); func_08946EA0(&v, &v, &t); }
            }
        }
        break;
    }
    *out = v;
}
#ifdef __cplusplus
}
#endif
