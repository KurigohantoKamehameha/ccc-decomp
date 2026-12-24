struct Ent { int id, start, end; unsigned char stop; int f10; };
struct Eff { char p[0x90]; short flags; };
struct Obj { int flags; void *f4; };
struct S { char p[0x48]; int f48, f4C; char q[8]; int f58, f5C; Obj *f60, *f64; char r[0xC]; Eff *f74[6]; char t[0x1C]; int fA8, fAC; };
extern "C" {
extern const Ent g_TitleEffects[6];
int rand(void);
void Title_UpdateMenu(S *);
void Title_UpdateLoadSave(S *);
void Title_CheckInstall(S *);
Eff *EffectSystem_Create(int, bool);
void Effect_RequestEnd(Eff *);
void Effect_Delete(Eff *);
void Mob_Update(Obj *);
void Mob_UpdateParts(void *, int, int, int);
void Title_DrawPressStart(S *);
}
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" void Title_Update(S *s)
{
    switch (s->f48) {
    case 0:
        Title_UpdateMenu(s);
        break;
    case 1:
        Title_UpdateLoadSave(s);
        break;
    case 2:
        Title_CheckInstall(s);
        break;
    }
    if (s->f48 == 0) {
        if (s->fAC == 0)
            EffectSystem_Create(0x203234E, 1);
        for (unsigned int i = 0; i < 6; i++) {
            if (s->fAC == g_TitleEffects[i].start && !s->f74[i]) {
                s->f74[i] = EffectSystem_Create(g_TitleEffects[i].id, 1);
                if (i == 5)
                    s->f74[i]->flags |= 0x4000;
                break;
            }
        }
        for (unsigned int i = 0; i < 6; i++) {
            if (s->fAC == g_TitleEffects[i].end && s->f74[i]) {
                if (g_TitleEffects[i].stop) {
                    Effect_RequestEnd(s->f74[i]);
                    s->f74[i] = 0;
                } else {
                    Effect_Delete(s->f74[i]);
                    s->f74[i] = 0;
                }
            }
        }
        s->fAC++;
    }
    if (s->f4C != 0x32 && s->f58 && --s->f58 == 0) {
        Rng g;
        s->f58 = g.next() % 150 + 250;
    }
    Mob_Update(s->f60);
    Mob_UpdateParts(s->f60->f4, 0, 0, 0);
    if (!(s->f48 == 1 || s->f48 == 2)) {
        Mob_Update(s->f64);
        Mob_UpdateParts(s->f64->f4, 0, 0, 0);
        Title_DrawPressStart(s);
    }
    if (++s->fA8 == 0x28)
        s->fA8 = 0;
    if (s->f64 && (s->f64->flags & 0x40))
        s->fAC = 0;
}
