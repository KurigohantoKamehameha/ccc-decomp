typedef struct Seg { float a[3]; float b[3]; float len; unsigned char on; } Seg;
typedef struct Trail { Seg *seg; unsigned int n; } Trail;
typedef struct Vtx { float pos[3]; char pad[8]; unsigned char a; } Vtx;
typedef struct Col { unsigned char r, g, b, a; } Col;
void sceVfpuMemcpy(void *, const void *, int);
void Vfpu_Vec3Sub(void *, const void *, const void *);
int func_0893FAB4(Trail *t, Vtx *v, Col *c)
{
    float inv = 0.0f;
    int cnt = 0;
    unsigned int i;
    for (i = 0; i < t->n; i++) {
        if (t->seg[i].on) {
            inv = 1.0f / t->seg[i].len;
            break;
        }
    }
    for (i = 0; i < t->n; i++) {
        if (t->seg[i].on) {
            unsigned char a;
            sceVfpuMemcpy(&v[cnt], t->seg[i].a, 12);
            Vfpu_Vec3Sub(&v[cnt + 1], t->seg[i].a, t->seg[i].b);
            a = c->a * (1.0f - t->seg[i].len * inv);
            v[cnt].a = a;
            v[cnt + 1].a = a;
            cnt += 2;
        }
    }
    return cnt;
}
