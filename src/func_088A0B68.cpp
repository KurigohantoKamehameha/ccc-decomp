extern "C" {
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct Info { int a, b, c, d, e; unsigned char f, g, h; Uc i; };
struct T { int w[0x40]; };
struct __attribute__((aligned(16))) V { float x, y; V() {} V(float a, float b) { x = a; y = b; } };
union Color { int word; unsigned char rgba[4]; };
struct Ind { char p[0x24]; int count; char q[0x38]; };
struct S { char p[0x50]; char l50[0x60], lB0[0x60], l110[0x60], l170[0x60], l1D0[0x60]; char seq[0x10]; int state; Info info; char f25C[4]; Ind ind; char f2C0[0x32E0]; T t; char q[0x44]; int f36E4, f36E8, f36EC; char f36F0; };
extern int D_08A29338; extern const char D_089B91F0[1], D_089B9218[1];
T func_088A46D8(void); void func_088A3DE8(T *, int); void Layout_Setup(void *, int, int, int, unsigned char, unsigned char); void func_088B81F8(void *, int); void Layout_SetFlags(void *, int); void Layout_ClearFlags(void *, int); void func_0889DD4C(S *); void func_088A2680(void *, int, int); void MenuIndicator_Init(Ind *); void func_088B7D88(Ind *, int, Color); void func_088B7470(Ind *, V *); void func_088B8848(Ind *, int); void Layout_PlayMotion(void *, int, unsigned char, unsigned char); void func_089A30C0(void *, int); const char *Sg_GetCharaPakName(S *, int); void Pak_Request(const char *, int, int, int, int); void func_088B6D34(void *); void func_089A30C8(void *, Info *); int Layout_IsMotionStop(void *); void func_089A3080(void *, const char *, int); int Pak_PendingCount(void); bool func_088A219C(S *, int);
}
inline void Tint3(S *s, Ind *d, Color c) { for (int i = 0; i < s->ind.count; i++) func_088B7D88(d, i, c); }
extern "C" void func_088A0B68(S *s)
{
    Info info = s->info;
    if (!info.f) return;
    switch (s->state) {
    case 0: {
        T t = func_088A46D8();
        V p;
        s->t = t;
        func_088A3DE8(&t, 2);
        Layout_Setup(s->l50, 0x429, 0x429, 0x258, 0, 1);
        func_088B81F8(s->l50, 2);
        char *m = s->lB0;
        Layout_Setup(m, 0x42A, 0x42A, 0x258, 0, 1);
        func_088B81F8(m, 1);
        Layout_SetFlags(m, D_08A29338);
        m = s->l110;
        Layout_Setup(m, 0x42B, 0x42B, 0x258, 0, 1);
        func_088B81F8(m, 1);
        Layout_SetFlags(m, D_08A29338);
        func_0889DD4C(s);
        Info c = s->info;
        int v = s->t.w[0x24 + c.a];
        func_088A2680(s->f2C0, c.a, v);
        MenuIndicator_Init(&s->ind);
        Color k;
        k.word = 0;
        Tint3(s, &s->ind, k);
        p.x = 0.0f;
        p.y = 0.0f;
        func_088B7470(&s->ind, &p);
        func_088B81F8(&s->ind, 2);
        func_088B8848(&s->ind, 14);
        if (s->f36E4 == 0) {
            Layout_PlayMotion(s->l50, 0, 0, 0);
            func_089A30C0(s->seq, 1);
        } else {
            int id = s->f36E8;
            const char *name = Sg_GetCharaPakName(s, id);
            if (name) {
                Pak_Request(name, 0, -1, 0, 0);
                Layout_PlayMotion(s->l50, 5, 1, 0);
                func_088B6D34(s->l50);
                Info b = s->info;
                b.a = id;
                func_089A30C8(s->seq, &b);
                func_089A30C0(s->seq, 2);
            } else {
                func_089A30C0(s->seq, 10);
            }
        }
        break;
    }
    case 1:
        if (Layout_IsMotionStop(s->l50)) func_089A3080(s->seq, D_089B91F0, 0);
        break;
    case 2:
        if (Layout_IsMotionStop(s->l50) && Pak_PendingCount() == 0) {
            if (func_088A219C(s, s->f36E8)) {
                s->f36F0 = 0;
                Layout_SetFlags(s->l170, D_08A29338);
                func_089A30C0(s->seq, 3);
            } else {
                func_089A30C0(s->seq, 10);
            }
        }
        break;
    case 3:
        if (Layout_IsMotionStop(s->l170)) func_089A30C0(s->seq, 4);
        break;
    case 4:
        s->f36F0 = 1;
        Layout_ClearFlags(s->l170, D_08A29338);
        func_089A3080(s->seq, D_089B91F0, 0);
        break;
    case 10:
        func_089A3080(s->seq, D_089B9218, 0);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
}
