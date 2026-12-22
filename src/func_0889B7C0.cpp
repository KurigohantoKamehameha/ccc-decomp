struct Color { unsigned char r, g, b, a; Color() {} Color(int x) { *(int *)this = x; } int V() const { return *(const int *)this; } bool Gray() const { return r == 0x96 && g == 0x96 && b == 0x96; } };
struct __attribute__((aligned(16))) P2 { float x, y; };
struct S { char p[0x50]; char lay[0x60]; char ind[0x60]; char f110[0x30]; char f140[0x20]; int f160; char q[0xC]; char f170[0x130]; int f2A0; };
extern "C" {
extern const char *const D_08A28D74[5], *const D_08A28D88[5];
extern const char D_089B8F38[1], D_089B9080[1];
extern void *D_08A29B10;
extern float D_08B64FA0;
extern P2 D_08B64F60;
void func_088BA9B8(void *);
Color Layout_GetPartColorNamed(void *, const char *);
void func_088B7A2C(void *, const char *, int);
void Layout_Draw(void *);
void PopupDialog_Draw(void *);
void func_088B8848(void *, int);
int func_088B8228(void *);
void func_088B81F8(void *, int);
void MenuIndicator_Draw(void *);
int func_08914714(void);
int Layout_FindPart(void *, const char *);
Color func_088B7CF0(void *, int);
int func_0889B788(S *);
const char *Chunk_Find(void *, int);
void Layout_DrawTextNamed(void *, const char *, const P2 *, const char *, const P2 *, int, unsigned int, unsigned int, unsigned char);
void func_0889B7C0(S *s)
{
    if (s->f2A0 == 4)
        func_088BA9B8(s->f110);
    int *sel = &s->f160;
    unsigned int i = 0;
    while (i <= 4) {
        if (i == *sel) {
            const char *name = D_08A28D74[i];
            Color c = Layout_GetPartColorNamed(s->lay, name);
            if (!(c.r == 0x96 && c.g == 0x96 && c.b == 0x96)) {
                c.r = 0xD;
                c.g = 0x30;
                c.b = 0x48;
                func_088B7A2C(s->lay, name, c.V());
            }
            break;
        }
        ++i;
    }
    for (unsigned int i = 0; i <= 4; ++i) {
        if (i == *sel) {
            const char *name = D_08A28D88[i];
            Color c = Layout_GetPartColorNamed(s->lay, name);
            if (!(c.r == 0x96 && c.g == 0x96 && c.b == 0x96)) {
                c.r = 0xD;
                c.g = 0x30;
                c.b = 0x48;
                func_088B7A2C(s->lay, name, c.V());
            }
            break;
        }
    }
    Layout_Draw(s->lay);
    PopupDialog_Draw(s->f170);
    func_088B8848(s->ind, 0xE);
    func_088B81F8(s->ind, func_088B8228(s->lay));
    MenuIndicator_Draw(s->ind);
    if (D_08A29B10 && !func_08914714()) {
        int k = *sel;
        P2 p;
        Color c = func_088B7CF0(s->lay, Layout_FindPart(s->lay, D_089B8F38));
        if (c.r == 0x96 && c.g == 0x96 && c.b == 0x96 && k == 0)
            k = 5;
        if (func_0889B788(s) && k == 1)
            k = 2;
        const char *text = Chunk_Find(s->f140, k);
        p.y = 0;
        p.x = -D_08B64FA0;
        P2 *pPtr = &p;
        Layout_DrawTextNamed(s->lay, D_089B9080, &D_08B64F60, text, pPtr, 0, 3, -1, 0);
    }
}
}
