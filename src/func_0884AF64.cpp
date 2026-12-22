struct Mo { int f0; int *P() { return &f0; } char _4[0x84]; int f88; char _8[0x154]; int f1E0; };
struct Md { int f0; char _4[0xC]; Mo f10; char _1[0x4C]; int f240; char _2[0x20]; int f264; char _3[4]; int f26C, f270, f274; char _5[0x448]; int F10() { return f10.f0; } };
struct Script { int a[2]; int f8; char _c[0xD4]; };
struct Dir { int n; char e[288][0x30]; char pad[0x208]; };
struct S { Md* f0; Script* f4; unsigned char f8; char pad9[0x4B]; int f54[8]; int f74; int f78; };
extern "C" { extern const char D_089B10FC[1]; extern const char D_089B110C[1]; extern const char D_089B1124[1]; extern const char D_089B113C[1]; extern const char D_089B1144[1]; extern const char D_089B1148[1]; extern const char D_089B1158[1]; extern const char D_089B115C[1]; extern const char D_089B1164[1]; extern const char D_089B116C[1]; extern const char D_089B1174[1]; extern const char D_089B1178[1]; extern const char D_089B118C[1]; extern const char D_089B11A4[1]; extern const char D_089B11B4[1]; extern const char D_089B11C4[1]; extern const char D_089B11D8[1]; extern const char D_089B11E8[1];
int sprintf(char *, const char *, ...); void *Mem_New(int); void Script_Init(void *); int func_0896B24C(int); void Script_LoadFile(Script *, char *); int Script_RunAt(Script *, int); void FieldDirectory_Ctor(Dir *); void FieldDirectory_Dtor(Dir *, int); int func_08961608(void); Md *func_089617F0(void);
void func_088FD4DC(Mo *, Mo *, int, int); void func_088FD518(Mo *, Mo *); void func_088FCFEC(Mo *, float); void func_088FB654(Mo *, float, int, int, int, int); int func_0895D8AC(int, Dir *); void func_088E4284(char *, char *); char *func_088E1BEC(char *); void *memset(void *, int, unsigned); int strcmp(const char *, const char *);
void func_088FB358(Mo *, char *, int, int); void Model_ShowShape(Mo *, const char *, int); void func_08907858(int *, char *); void func_088FB4EC(Mo *, int *); void func_0890AD38(int *, char *); void func_088FB5A0(Mo *, int *); void func_0890A7F8(int *, char *); void func_088FB5B0(Mo *, int *); void func_088FAB60(int *, char *); void func_088FB5A8(Mo *, int *);
int File_Load(char *, int, int, int, int, int); void func_08961D74(int); void func_0884B664(S *); void func_0884ADE4(S *); }
inline Script *NewScript() { Script *r = 0; void *p = Mem_New(0xE0); if (p) { Script_Init(p); r = (Script *)p; } return r; }
extern "C" void func_0884AF64(S *s, int id)
{
    int idValue = id;
    char b0[0x100], b1[0x100];
    s->f78 = id;
    sprintf(b0, D_089B10FC, (s->f8 = 0, idValue));
    s->f4 = NewScript();
    if (func_0896B24C(idValue))
        sprintf(b1, D_089B110C, idValue);
    else
        sprintf(b1, D_089B1124, idValue);
    Script_LoadFile(s->f4, b1);
    s->f4->f8 = Script_RunAt(s->f4, s->f4->f8);
    Dir dir;
    FieldDirectory_Ctor(&dir);
    if (func_08961608() == idValue) {
        Md *src = func_089617F0();
        for (int i = 0; i < 5; i++) {
            Md *d = &s->f0[i];
            if (d && src && (src[i].f0 & 1)) {
                d->f0 = src[i].f0;
                func_088FD4DC(&d->f10, &src[i].f10, src[i].f10.P()[0], 0);
                func_088FD518(&d->f10, &src[i].f10);
                func_088FCFEC(&d->f10, 0.1f);
                if (d->f10.f88)
                    func_088FB654(&d->f10, 0.0f, 0, 0, 1, 0);
            }
        }
    } else if (func_0895D8AC(idValue, &dir)) {
        char b2[0x100];
        sprintf(b2, D_089B1124, idValue);
        func_088E4284(b2, b1);
        int n1 = 0, n2 = 0, n3 = 0, n4 = 0, nm = 0;
        int mx = 5;
        for (int i = 0; i < dir.n; i++) {
            char *name = dir.e[i];
            char *ext = func_088E1BEC(name);
            if (ext) {
                char b3[0x100];
                memset(b3, 0, 0xFF);
                sprintf(b3, D_089B113C, b1, name);
                if (!strcmp(ext, D_089B1144)) {
                    if (nm <= mx) {
                        Md *d = &s->f0[nm];
                        if (nm == 0)
                            func_088FB358(&d->f10, b3, 0x12, 0);
                        else
                            func_088FB358(&d->f10, b3, 2, 0);
                        if (idValue == 0xAC && i == 0)
                            Model_ShowShape(&d->f10, D_089B1148, 0);
                        func_088FCFEC(&d->f10, 0.1f);
                        d->f0 |= 1;
                        s->f54[i] = d->f10.f1E0;
                        nm++;
                    }
                } else if (!strcmp(ext, D_089B1158)) {
                    if (n2 <= mx) {
                        Md *d = &s->f0[nm - 1];
                        func_08907858(&d->f26C, b3);
                        d->f270 = 0;
                        func_088FB4EC(&d->f10, &d->f26C);
                        func_088FB654(&d->f10, 0.0f, 0, 0, 1, 0);
                        n2++;
                    }
                } else if (!strcmp(ext, D_089B115C)) {
                    if (n1 <= mx) {
                        Md *d = &s->f0[nm - 1];
                        func_0890AD38(&d->f240, b3);
                        func_088FB5A0(&d->f10, &d->f240);
                        n1++;
                    }
                } else if (!strcmp(ext, D_089B1164)) {
                    if (n3 <= mx) {
                        Md *d = &s->f0[nm - 1];
                        func_0890A7F8(&d->f274, b3);
                        func_088FB5B0(&d->f10, &d->f274);
                        n3++;
                    }
                } else if (!strcmp(ext, D_089B116C)) {
                    if (n4 <= mx) {
                        Md *d = &s->f0[nm - 1];
                        func_088FAB60(&d->f264, b3);
                        func_088FB5A8(&d->f10, &d->f264);
                        n4++;
                    }
                } else if (!strcmp(ext, D_089B1174)) {
                    s->f74 = 0;
                    s->f74 = File_Load(b3, 0, 0, -1, 0, 0);
                }
            }
        }
    }
    func_08961D74(idValue);
    if (idValue == 0x9D) {
        Md *d = &s->f0[1];
        if (d) {
            Model_ShowShape(&d->f10, D_089B1178, 0);
            Model_ShowShape(&d->f10, D_089B118C, 0);
            Model_ShowShape(&d->f10, D_089B11A4, 0);
            Model_ShowShape(&d->f10, D_089B11B4, 0);
            Model_ShowShape(&d->f10, D_089B11C4, 0);
            Model_ShowShape(&d->f10, D_089B11D8, 0);
            Model_ShowShape(&d->f10, D_089B11E8, 0);
        }
    }
    if (idValue == 0x9E || idValue == 0x9F || idValue == 0xA0 || idValue == 0xA1)
        s->f0[1].f0 &= ~1;
    func_0884B664(s);
    func_0884ADE4(s);
    FieldDirectory_Dtor(&dir, 2);
}
