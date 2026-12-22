struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct Actor { char p[0x40]; int f40, f44; char q[0x9C]; int fE4; char r[0x938]; V pos; };
struct Grid { char p[0x24]; short w, h; float ox, oz; };
struct Cell { int n; int idx[6]; };
struct Ref { char p[0x24]; int f24; };
struct Ent { char p[24]; Ref *ref; };
struct Map { void **objs; Grid *grid; void *res; int fC, f10; Ent *ents; int f18, f1C; Cell *cells; };
struct Fld { int f0, flags, f8; Map *map; };
struct GS { int f0, flags; };
struct Pt { int z, x, w; };
extern "C" { extern GS g_GameState; extern void *g_Sound; char *Field_Get(void); int func_088F5A58(void *); bool func_0896B468(void); bool func_0896B53C(void); bool func_0896B610(void); void Sound_PlaySeIndex(void *, int, bool, int, int, int); void func_0895B178(int, V *); void func_08966CB4(int, int, int, int); void FieldTrap_SpawnPoison(Actor *); void func_0896B4B8(void); void FieldTrap_SpawnStanTrap(Actor *); void func_0896B58C(void); void func_08960318(Fld *); void func_0896B660(void); void func_0896B6A0(void); void func_08960354(Fld *); }
inline void Se(int id, bool f = false) { Sound_PlaySeIndex(g_Sound, id, f, 0, 0x7F, 0x40); }
extern "C" void func_089644BC(Fld *o, Actor *a, float size)
{
    if (!(o->flags & 4) || !(g_GameState.flags & 0x40) || !(o->flags & 1) || !o->map) return;
    if (!(Field_Get() + 0x160)) return;
    Grid *g = o->map->grid;
    float ox = g->ox, oz = g->oz;
    int c1 = (int)((a->pos.x - ox) / size);
    int h = g->h;
    int c0 = g->w;
    int c2 = (int)((a->pos.z - oz) / size);
    func_088F5A58(o->map->res);
    if (c1 < 0 || c1 >= c0 || c2 < 0 || c2 >= h) return;
    Map *m = o->map;
    Ent *ents = m->ents;
    Cell *cells = m->cells;
    if (!ents) return;
    int k = c0 * c2 + c1;
    for (int i = 0; i < 1; i++) {
        int fl = ents[cells[k].idx[i]].ref->f24;
        if (fl & 0x1000000) {
            if (func_0896B468()) continue;
            int fx = 0x22C3000;
            Se(0x20F);
            func_0895B178(fx, &a->pos);
            func_0895B178(0x2000050, &a->pos);
            func_08966CB4(-1, 3, 0, 0);
            FieldTrap_SpawnPoison(a);
            func_0896B4B8();
            a->f40 |= 0x20;
            a->f44 |= 0x80;
        } else if (fl & 0x2000000) {
            if (func_0896B53C()) continue;
            int fx = 0x22C3000;
            Se(0x210);
            func_0895B178(fx, &a->pos);
            func_0895B178(0x200005A, &a->pos);
            a->fE4 = 0x3C;
            FieldTrap_SpawnStanTrap(a);
            a->f40 |= 0x20;
            a->f44 |= 0x100;
            func_0896B58C();
            func_08966CB4(-1, 4, 0, 0);
        } else if (fl & 0x4000000) {
            if (func_0896B610()) continue;
            int fx = 0x22C300A;
            Se(0x211);
            func_0895B178(fx, &a->pos);
            func_08960318(o);
            func_0896B660();
            func_08966CB4(-1, 0x2E, 0, 0);
        } else {
            if (!func_0896B610()) continue;
            func_0896B6A0();
            func_08960354(o);
        }
    }
}