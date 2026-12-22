struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) V3 { float x, y, z; };
struct Save { char p0[8]; int f8; char pC[0x30]; int f3C; char p40[3760 - 0x40]; char fEB0[1]; };
struct A { char p[12]; int kind; char q[4]; int id; int f18; char r[4]; int f20, f24; };
struct O { int state; char p[444]; void *list; };
extern "C" { extern Save g_Save; extern const char D_089BD878[]; A *Actor_FindByName(const char *); int func_0880BBD0(A *); int func_08823EF8(int); int func_08829600(A *); V *func_08809AB4(A *); V *func_08809BA8(A *); void func_0881A650(A *, unsigned char); int func_0881E868(int); void func_0881E1C0(int); void Var_Set(int, int); void func_08814B3C(int);
void func_088147E8(int, int, int, int, int, int, unsigned char, void *, int, int, int, int, int, int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void func_08809508(A *, V *); void func_088095D8(A *, V *); int func_088D7638(void *, int); int func_088D773C(void *, int); void func_088DAA68(void *, int, int); void func_088D6548(void *, int); void func_088DA0D8(void *); void func_088DA388(void *, int); }
extern "C" { int func_08961568(void); void func_08961538(void); void func_089614A0(void); int func_08961608(void); void func_0896144C(int, int, int); void func_088D6684(void *); void func_08814A9C(int); void func_08814EC4(int, V *); void func_08814F6C(int, V *); int func_088D7678(void *, int); void func_088DAF9C(O *, int, int, int, int); }
extern "C" void func_088D87AC(O *o, int kind)
{
    A *a = Actor_FindByName(D_089BD878);
    if (a) {
        V pos, rot;
        int f18 = a->f18;
        int k = a->kind;
        int id = a->id;
        int f24 = a->f24;
        int n = func_0880BBD0(a);
        int n2 = func_08823EF8(id);
        int m = func_08829600(a);
        int f20 = a->f20;
        V *p = func_08809AB4(a);
        if (p) pos = *p;
        V *q = func_08809BA8(a);
        if (q) rot = *q;
        int x = -1;
        char *w = 0;
        func_0881A650(a, 1);
        int r = func_0881E868(id);
        if (r) func_0881E1C0(r);
        switch (k) {
        case 1:
            w = g_Save.fEB0;
            Var_Set(0x13, kind);
            x = 1;
        }
        if (func_08961568()) {
            func_08961538();
            func_089614A0();
            func_0896144C(func_08961608(), -1, kind);
        }
        if (f20 & 2) {
            func_088D6684(o->list);
            func_08814A9C(id);
            func_088147E8(f18, k, id, x, f24, n2, 1, w, m, 0, kind, n, -1, 0, 0, 0, 0, 0, 1);
        } else {
            func_08814B3C(id);
            func_088147E8(f18, k, id, x, f24, n2, 1, w, m, 0, kind, n, -1, 0, 0, 0, 0, 0, 0);
        }
        func_08814EC4(k, &pos);
        func_08814F6C(k, &rot);
        for (int i = 0; i < 60; i++) {
            int id = i + 25;
            if (func_088D7638(o->list, id)) {
                func_088DAA68(o->list, id, 0);
                func_088D6548(o->list, id);
                int s = func_088D7678(o->list, id);
                if (func_088D773C(o->list, id) == kind) func_088DAF9C(o, s, 0, kind, 0);
            }
        }
        o->state = 2;
    }
}
