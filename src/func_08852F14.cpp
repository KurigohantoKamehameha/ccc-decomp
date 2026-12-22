extern "C" {
int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
struct Unit { int f0; int f4; union { Unit *f8; int i8; }; char pC[0xC]; int f18; };
struct Battle { char pad0[0x54]; unsigned int f54; char pad58[0x9C]; Unit* units[4]; char pad104[0x300]; int f404; };
extern void *g_Sound;
extern int D_089B13CC[1][2];
int Flag_Get(int);
int func_0884E1BC(Battle *, int);
void Sound_PlayVoice(void *, int, bool, bool, void *, int);
int Chara_GetKind(int);
int func_0884BDB4(void);
float func_08826FE4(int);
int func_08821E40(int);
void func_08815FFC(int, int, void *, int);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline bool Has(Unit **u, int i) { bool r = At(u, i) != 0; return r; }
inline int Pick(Rng &r, const int *t, int k) { int n = k; return t[r.next() % n]; }
struct T { int kind[2]; int type[2]; };
inline int Sp(int k) { if (k == 0x11 || k == 0x12 || k == 0x13 || k == 0x14) return 1; return 0; }
void func_08852F14(Battle *b, int who)
{
    b->f404 = -1;
    if (who == 0 && Flag_Get(0x41))
        return;
    int k = func_0884E1BC(b, who);
    if (k != -1) {
        b->f404 = k;
        int z = 0;
        int id = D_089B13CC[k][who];
        Sound_PlayVoice(g_Sound, id, 1, z, 0, 0x7F);
    } else {
        T t;
        Unit *u;
        struct T *w = &t;
        for (int i = 0; i < 2; i++) {
            if (Has(b->units, i)) {
                u = At(b->units, i);
                t.kind[i] = u->f18;
                u = At(b->units, i);
                t.type[i] = Chara_GetKind(u->f0);
            } else {
                t.kind[i] = -1;
                t.type[i] = -1;
            }
        }
        int sp = Sp(t.kind[0]);
        Unit **us = b->units;
        Rng r;
        if (sp || t.kind[0] == 0x26 || t.kind[0] == 0x1E || t.kind[0] == 0x1F) {
            Unit *m;
            Unit *tgt = 0;
            int line = -1;
            if (who == 0) {
                int q = func_0884BDB4();
                if (!(func_08826FE4(us[0]->f0) < 30.0f)) {
                    tgt = us[0];
                    int kd = t.kind[0];
                    if (kd == 0x26) {
                        int a[2] = { 0x6A, 0x6B };
                        line = Pick(r, a, 2);
                    } else if (kd == 0x1E || kd == 0x1F)
                        line = 0x6A;
                    else if (q) {
                        int a[3] = { 0x6A, 0x6B, 0x6C };
                        line = Pick(r, a, 3);
                    } else {
                        int a[3] = { 0x6D, 0x6E, 0x6F };
                        line = Pick(r, a, 3);
                    }
                }
            } else if (t.type[1] == 1 && !func_08821E40(t.kind[1])) {
                line = 0x6A;
                if (b->f54 & 8)
                    tgt = us[1];
                else if (us[1]->f8) {
                    tgt = r.next() % 2 == 0 ? us[1] : us[1]->f8;
                } else
                    tgt = us[1];
            } else if (t.kind[1] == 0x65) {
                m = us[1];
                if (m->i8)
                    tgt = m->f8;
            }
            if (tgt && line != -1) {
                b->f404 = 5;
                func_08815FFC(tgt->f18, line, 0, 0x7F);
            }
        }
    }
}
}
