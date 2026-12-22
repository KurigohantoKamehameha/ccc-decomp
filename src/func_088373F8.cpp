extern "C" {
int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
struct Unit { int f0; int f4; Unit *f8; char pC[0xC]; int f18; };
int Chara_GetKind(int);
int func_08821E40(int);
int func_0884BDEC(Unit *);
void func_08849554(Unit *, int, void *);
struct T { int kind[2]; int type[2]; };
void func_088373F8(int act, int who, Unit *self, Unit *other)
{
    if (self && other) {
        T z_t;
        T *w2 = &z_t;
        int o = who == 0;
        w2->kind[who] = self->f18;
        w2->kind[o] = other->f18;
        w2->type[who] = Chara_GetKind(self->f0);
        w2->type[o] = Chara_GetKind(other->f0);
        Unit *tgt = 0;
        int msg = -1;
        if (z_t.type[0] == 1 && !func_08821E40(z_t.kind[0])) {
            Rng er;
            if (who == 0) {
                int sel = -1;
                if (z_t.type[1] == 1) {
                    if (act == 2 && er.next() % 2 == 0)
                        sel = 0;
                    else if (other->f8) {
                        if (func_0884BDEC(other))
                            sel = er.next() % 2 + 1;
                        else {
                            sel = 1;
                        }
                    } else if (func_0884BDEC(other))
                        sel = 2;
                } else if (z_t.kind[1] == 0x65 && other->f8) {
                    int x = 0;
                    if (act != 2 || er.next() % 2)
                        x = 1;
                    sel = x;
                } else if (act == 2)
                    sel = 0;
                if (sel == 0) {
                    tgt = self;
                    msg = 10;
                } else if (sel == 1 || sel == 2) {
                    tgt = other;
                    if (sel == 1)
                        tgt = other->f8;
                    msg = act == 1 ? 11 : 12;
                }
            } else if (who == 1) {
                int sel;
                if (z_t.type[1] == 1) {
                    if (self->f8) {
                        sel = (func_0884BDEC(self)) ? er.next() % 2 : 0;
                    } else {
                        sel = 0;
                    }
                } else {
                    sel = 0;
                    if (z_t.kind[1] == 0x65 && other->f8)
                        sel = 1;
                }
                if (sel == 0) {
                    tgt = other;
                    msg = act == 1 ? 11 : 12;
                } else if (sel == 1) {
                    tgt = self->f8;
                    msg = act == 1 ? 0x17 : 0x18;
                }
            }
        }
        if (tgt && msg != -1)
            func_08849554(tgt, msg, 0);
    }
}
}
