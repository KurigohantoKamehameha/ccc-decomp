#ifdef __cplusplus
extern "C" {
#endif
typedef struct Part { char pad00[0x10]; int f10; char pad14[0x173]; unsigned char f187; char pad188[0x48]; float f1D0; float f1D4; char pad1D8[8]; } Part;
typedef struct Res { char pad00[0x88]; Part *parts; } Res;
typedef struct Obj { int f00; Res *res; } Obj;
int Text_Draw(float, float, float, float, int, int, const char *, int, int, int, int, int, int, int, int);
int Mob_FindPart(Res *, const char *);
void Select_DrawTextAtPart(int id, Obj *o, int x, int y, const char *name, const char *text, int rgb) {
    int i = Mob_FindPart(o->res, name);
    if (i == -1) return; {
        Part *p = &o->res->parts[i]; float px = p->f1D0; float py = p->f1D4;
        int c = (p->f187 << 24) | (((rgb >> 16) & 0xFF) << 16) | (((rgb >> 8) & 0xFF) << 8) | (rgb & 0xFF);
        Text_Draw(p->f1D0 + x, p->f1D4 + 8.0f + y + 1.0f, 1.0f, 1.0f, 0xF, -1, text, 0, c, 0, 0x200000, 0, p->f10, 0, 0);
    }
}
#ifdef __cplusplus
}
#endif
