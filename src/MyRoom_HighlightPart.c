typedef union { unsigned int word; unsigned char rgba[4]; } Color;
typedef struct { void *handle; } Layout;
typedef struct { char pad[0x50]; Layout layout; } Obj;
extern char D_089BD0B0[1];
extern Color Layout_GetPartColorNamed(Layout *, const char *);
extern void func_088B7A2C(Layout *, const char *, Color);
void MyRoom_HighlightPart(Obj *o, const char *name, unsigned char both)
{
    Layout *l = &o->layout;
    Color c = Layout_GetPartColorNamed(l, name);
    c.rgba[0] = 0xD;
    c.rgba[1] = 0x30;
    c.rgba[2] = 0x48;
    func_088B7A2C(l, name, c);
    if (both) {
        Color d = Layout_GetPartColorNamed(l, D_089BD0B0);
        d.rgba[0] = 0xD;
        d.rgba[1] = 0x30;
        d.rgba[2] = 0x48;
        func_088B7A2C(l, D_089BD0B0, d);
    }
}
