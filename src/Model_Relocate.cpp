#include "game/model_data.h"
#include "game/model.h"

#define Rel(v, a) ((v) ? (v) + (int)(a) : 0)
struct C3 { int p[2]; int f8; };
struct B3 { int n; int p[2]; int fC, f10; };
struct A3 { int p[2]; int n; int fC; };
struct G3 { char p[32]; int n; int f24; int f28; char q[12]; };
struct Ent { char p[164]; int child; int sibling; char q[48]; int fDC; char r[4]; int nextSibling; char s[8]; };
struct Tex { char p[48]; };

struct Hit { Ent *e; int id; };
struct HS { int cnt; Hit h[256]; };
extern "C" { void TexData_Relocate(Tex *); void Model_RelocateMorph(Model *); int Model_FindChildBones(Model *, Ent *, Hit *, int *); }
extern "C" void Model_Relocate(Model *s)
{
    if (((ModelData *)s->data)->flags & 2) return;
    ((ModelData *)s->data)->materials = (ModelMaterial *)(Rel(((int)((ModelData *)s->data)->materials), ((int *)&((ModelData *)s->data)->materials)));
    ((ModelData *)s->data)->bones = (ModelBone *)(Rel(((int)((ModelData *)s->data)->bones), ((int *)&((ModelData *)s->data)->bones)));
    ((ModelData *)s->data)->textures = (ModelTexture *)(Rel(((int)((ModelData *)s->data)->textures), ((int *)&((ModelData *)s->data)->textures)));
    { Ent *e = (Ent *)((int)((ModelData *)s->data)->bones);
    for (int i = 0; i < ((ModelData *)s->data)->boneCount; i++, e++) {
        if (e->fDC & 2) e->sibling = Rel(e->sibling, &e->sibling);
    }
    }
    Tex *t = (Tex *)((int)((ModelData *)s->data)->textures);
    for (int i = 0; i < ((ModelData *)s->data)->textureCount; i++) TexData_Relocate(&t[i]);
    ((ModelData *)s->data)->meshes = (ModelMesh *)(Rel(((int)((ModelData *)s->data)->meshes), ((int *)&((ModelData *)s->data)->meshes)));
    G3 *g = (G3 *)((int)((ModelData *)s->data)->meshes);
    for (int i = 0; i < ((ModelData *)s->data)->meshCount; i++) {
        g[i].f28 = Rel(g[i].f28, &g[i].f28);
        A3 *a = (A3 *)g[i].f28;
        for (int j = 0; j < g[i].n; j++) {
            a[j].fC = Rel(a[j].fC, &a[j].fC);
            B3 *b = (B3 *)a[j].fC;
            for (int k = 0; k < a[j].n; k++) {
                b[k].fC = Rel(b[k].fC, &b[k].fC);
                b[k].f10 = Rel(b[k].f10, &b[k].f10);
                C3 *c = (C3 *)b[k].f10;
                for (int m = 0; m < b[k].n; m++) c[m].f8 = Rel(c[m].f8, &c[m].f8);
            }
        }
    }
    if (((ModelData *)s->data)->flags & 1) {
        ((ModelData *)s->data)->f4C = (void *)(Rel(((int)((ModelData *)s->data)->f4C), ((int *)&((ModelData *)s->data)->f4C)));
        Model_RelocateMorph(s);
    }
    { Ent *e = (Ent *)((int)((ModelData *)s->data)->bones);
    for (int i = 0; i < ((ModelData *)s->data)->boneCount; i++, e++) e->nextSibling = -1; }
    Ent *e;
    HS q;
    q.cnt = 0;
    for (int i = 0; i < 256; i++) { q.h[i].e = 0; q.h[i].id = -1; }
    e = (Ent *)((int)((ModelData *)s->data)->bones);
    for (int i = 0; i < ((ModelData *)s->data)->boneCount; i++, e++) {
        if (Model_FindChildBones(s, e, q.h, &q.cnt) == 1) {
            if (i != q.h[0].id) e->child = q.h[0].id;
            for (int j = 0; j < q.cnt - 1; j++) q.h[j].e->nextSibling = q.h[j + 1].id;
        }
    }
    ((ModelData *)s->data)->flags |= 2;
}
