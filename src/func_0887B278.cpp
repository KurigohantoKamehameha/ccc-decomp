struct __attribute__((aligned(16))) P { float x, y, z, w; P() {} P(float a, float b, float c) { x = a; y = b; z = c; } };
struct Lay { int f0; void *mob; };
struct Color { unsigned char b[4]; Color() {} Color(int v) { *(int *)this = v; } };
struct S { char p[0x48]; Lay *lay, *list; int f50, state, mode, sub; char q[0x10]; char dlg[4]; };
extern "C" {
extern char D_089B6350[1], D_089B6358[1], D_089B6360[1];
int Mob_FindPart(void *, const char *);
int Mob_GetPartColor(void *, int);
void Mob_SetPartColor(void *, int, int);
void func_088E4AC0(void *, int, float, float);
void func_088E4D58(void *, int, P *);
void PopupDialog_Draw(void *);
inline void GetPos(Lay *l, P *p, int part) { func_088E4D58(l->mob, part, p); }
void func_0887B278(S *s)
{
    Color c;
    P p;
    int part = -1;
    switch (s->mode) {
    case 0:
        part = Mob_FindPart(s->lay->mob, D_089B6350);
        break;
    case 1:
        part = Mob_FindPart(s->lay->mob, D_089B6358);
        break;
    }
    if (part > -1) {
        c = Color(Mob_GetPartColor(s->lay->mob, part));
        c.b[0] = 0xD;
        c.b[1] = 0x30;
        c.b[2] = 0x48;
        Mob_SetPartColor(s->lay->mob, part, *(int *)&c);
    }
    func_088E4AC0(s->lay->mob, 0, 0, 0);
    if (s->state == 10) {
        int id = Mob_FindPart(s->lay->mob, D_089B6360);
        p.x = 0;
        p.y = 0;
        p.z = 0;
        P *q = &p;
        if (id != -1)
            GetPos(s->lay, q, id);
        func_088E4AC0(s->list->mob, 0, p.x, p.y + s->mode * 20);
    }
    if (s->sub >= 1 && s->sub == 2)
        PopupDialog_Draw(s->dlg);
}
}
