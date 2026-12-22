struct __attribute__((aligned(16))) M { float m[16]; };
struct V3 { float x, y, z; };
struct Trail { void *seg; int n; };
struct Vtx { V3 pos; float u, v; unsigned char a; };
struct G16 { unsigned c; V3 pos; };
struct G24 { float u, v; unsigned c; V3 pos; };
extern "C" { int func_0893FA78(Trail *); Vtx *func_089479AC(unsigned); void func_08947A50(void *); void func_0899699C(int); void Vfpu_Mat4Identity(M *); void sceGuSetMatrix(int, M *); int func_0893FAB4(Trail *, Vtx *, unsigned char *, int); int func_0893FC30(Trail *, Vtx *, unsigned char *, int); void *sceGuGetMemory(int); void sceGuDrawArray(int, int, int, void *, void *); }
inline unsigned Col(unsigned char *c) { unsigned r = c[1] << 8 | c[0]; r |= c[3] << 24; r |= c[2] << 16; return r; }
inline unsigned Col2(unsigned char *c) { unsigned r = c[1] << 16 | c[0]; r |= c[3] << 24; r |= c[2] << 16; return r; }
extern "C" void func_089403B0(Trail *o, unsigned char type, unsigned char n, unsigned char *c)
{
    M m;
    int i;
    G24 *g;
    if (func_0893FA78(o) < 2 || n <= 0 || c[3] == 0) return;
    Vtx *v = func_089479AC(o->n * 48);
    if (v) {
        func_0899699C(5);
        Vfpu_Mat4Identity(&m);
        sceGuSetMatrix(2, &m);
        switch (type) {
        case 0: {
            int cnt = func_0893FAB4(o, v, c, n);
            G16 *g = (G16 *)sceGuGetMemory(cnt * sizeof(G16));
            int last = cnt - 2;
            for (i = 0; i < cnt; i++) {
                g[i].c = Col(c);
                g[i].pos = v[i].pos;
            }
            sceGuDrawArray(4, 0x19C, last, 0, g);
            break;
        }
        case 1: {
            int cnt = func_0893FC30(o, v, c, n);
            g = (G24 *)sceGuGetMemory(cnt * sizeof(G24));
            int last = cnt - 2;
            for (i = 0; i < cnt; i++) {
                g[i].u = v[i].u;
                g[i].v = v[i].v;
                g[i].c = Col2(c);
                g[i].pos = v[i].pos;
            }
            sceGuDrawArray(4, 0x19F, last, 0, g);
            break;
        }
        case 2: {
            int cnt = func_0893FC30(o, v, c, n);
            g = (G24 *)sceGuGetMemory(cnt * sizeof(G24));
            for (i = 0; i < cnt; i++) {
                g->u = v->u;
                g->v = v->v;
                g->c = Col(c);
                g->pos = v->pos;
            }
            sceGuDrawArray(4, 0x19F, cnt, 0, g);
            break;
        }
        }
    }
    func_08947A50(v);
}
