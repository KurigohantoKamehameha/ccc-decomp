struct Param { short f0, a, b, c, f8, d, e, f, g, result; };
struct State { Param *p; int id; };
struct Equip { char pad[0x44]; int value; };
extern "C" int CharaId_Kind(int);
extern "C" Equip *Equip_Find(int, int);
extern "C" void MasterParam_CalcMaxMp(State *s)
{
    State unused;
    State *pu = &unused;
    State local = *s;
    Param *p = local.p;
    if (p && !CharaId_Kind(local.id)) {
        p->result = (int)(p->b + (p->a * p->c) / 100.0f);
        if (p->d != -1 && p->e != -1) {
            Equip *e = Equip_Find(p->d, p->e);
            if (e)
                p->result += e->value != -1 ? e->value : 0;
        }
        if (p->f != -1 && p->g != -1) {
            Equip *e = Equip_Find(p->f, p->g);
            if (e)
                p->result += e->value != -1 ? e->value : 0;
        }
    }
}
