typedef union { unsigned int word; unsigned char rgba[4]; } Color;
typedef struct { void *handle; } Layout;
typedef struct { char pad[0x50]; Layout layout; } Obj;
extern char D_089BD0B0[1];
extern Color func_088B79C0(Layout *, const char *);
extern void func_088B7A2C(Layout *, const char *, Color);
void func_088CF800(Obj *o, const char *name, unsigned char both)
{
    Layout *l = &o->layout;
    Color c = func_088B79C0(l, name);
    c.rgba[0] = 0xD;
    c.rgba[1] = 0x30;
    c.rgba[2] = 0x48;
    func_088B7A2C(l, name, c);
    if (both) {
        Color d = func_088B79C0(l, D_089BD0B0);
        d.rgba[0] = 0xD;
        d.rgba[1] = 0x30;
        d.rgba[2] = 0x48;
        func_088B7A2C(l, D_089BD0B0, d);
    }
}
