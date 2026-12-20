typedef struct It { char p[0x10]; int f10; char q[0x38 - 0x14]; float x; char r[0x58 - 0x3C]; float y; char s[0x187 - 0x5C]; unsigned char a; char t[0x1E0 - 0x188]; } It;
typedef struct Mdl { char p[0x88]; It *it; } Mdl;
typedef struct O { int a; Mdl *mdl; } O;
typedef struct Pos { float x, y, z, w; } Pos;
int Mob_FindPart(Mdl *, const char *);
void func_088942EC(Pos *, int, int, int, unsigned int, int, int);
void DayResult_DrawTextAtPart(void *u, O *o, int x, int y, const char *name, int s, int c)
{
    int i = Mob_FindPart(o->mdl, name);
    It *it;
    Pos p;
    if (i == -1) return;
    it = &o->mdl->it[i];
    p.x = it->x + x + 8.0f;
    p.y = it->y + y - 2.0f;
    func_088942EC(&p, s, 1, 1, (it->a << 24) | (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF), 0, it->f10);
}
