#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) V { float x, y; int z, w; V() {} V(float a, float b) { x = a; y = b; } };
union Color { int word; unsigned char rgba[4]; };
struct Surf { V pos; char p[0x10]; Color color; char q[0x10]; int f34; char r[0xC]; virtual ~Surf(); virtual void Draw(); };
struct S { char p[0x50]; char lay[0x60], layB[0x60]; Surf s110[10], s430[10], s750[2]; char ind[0x60]; char f850[0xC]; char f85C[0x18]; int f874, f878, f87C, f880; char q[0xC]; int f890, f894, f898[2]; };
extern const float D_089B85D8, D_089B85DC; extern float D_089BB8B0; extern int D_089BB8A4, D_089B8710[1];
extern const char D_089B8630[1], D_089B8628[1], D_089B8638[1], D_089B88CC[1], D_089B88D4[1];
extern const char *D_08A28CB0, *D_08A28CB4, *D_08A28CB8, *D_08A28CBC, *D_08A28CC0, *D_08A28CC4, *D_08A28CC8, *D_08A28CCC, *D_08A28CD0, *D_08A28CD4, *D_08A28CD8, *D_08A28CDC, *D_08A28CE0, *D_08A28CE4, *D_08A28CE8, *D_08A28CEC, *D_08A28CF0, *D_08A28CF4, *D_08A28CF8, *D_08A28CFC, *D_08A28D00;
int OptionMenu_IsState(void *, const char *); int Number_CountDigits(int); int Layout_FindPart(void *, const char *); void Layout_GetPartPos(void *, int, V *); Color Layout_GetPartColorNamed(void *, const char *); void Layout_SetPartColorNamed(void *, const char *, Color); V func_089986A8(const V *, const V *); V func_08998730(const V *, float); void Number_DrawEx(int *, V *, V *, int, int, int, int, int, int, bool, int); const char *Chunk_Find(void *, int); void Layout_DrawWrappedText(void *, V *, V *, const char *, int, int, int, int, int, int, int); void Layout_ShowPartNamed(void *, const char *, int); void Layout_Draw(void *); void MenuIndicator_Draw(void *);
}
inline V DigitSize() { V r(D_089B85D8, D_089B85DC); return r; }
inline V Add(const V &a, const V &b) { V r = func_089986A8(&a, &b); return r; }
inline V &operator+=(V &a, const V &b) { a = Add(a, b); return a; }
inline V Scale(const V &a, float k) { V r = func_08998730(&a, k); return r; }
inline int Alpha(int k) { return (k >> 24) & 0xFF; }
inline void SetFade(Surf &s, int k) { int a = Alpha(k); s.color.word = a << 24 | ((s.color.word >> 16) & 0xFF) << 16 | ((s.color.word >> 8) & 0xFF) << 8 | (s.color.word & 0xFF); }
inline void SetRgb(Color &c, unsigned char r, unsigned char g, unsigned char b) { c.rgba[0] = r; c.rgba[1] = g; c.rgba[2] = b; }
inline void Pc(Surf &a, const Color &c) { a.color.word = c.word; }
inline void PaintA(S *s, const Color &c) { Pc(s->s750[0], c); for (int i = 0; i < 10; i++) Pc(s->s430[i], c); }
inline void PaintB(S *s, const Color &c) { Pc(s->s750[1], c); for (int i = 0; i < 10; i++) Pc(s->s110[i], c); }
inline void Dark(Color &c) { c.rgba[0] = 13; c.rgba[1] = 48; c.rgba[2] = 72; }
extern "C" void OptionMenu_Draw(S *s)
{
    if (OptionMenu_IsState(s->f85C, D_089B8630) || OptionMenu_IsState(s->f85C, D_089B8628) || OptionMenu_IsState(s->f85C, D_089B8638)) {
        {
        int v1 = s->f87C;
        V p1(0.0f, 0.0f);
        int d1 = Number_CountDigits(v1);
        if (d1 == 2) {
            Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A28CB8), &p1);
        } else if (d1 == 1) {
            V t;
            V a(0.0f, 0.0f);
            Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A28CBC), &a);
            V b(0.0f, 0.0f);
            Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A28CB8), &b);
            p1 = Scale(t = Add(a, b), 0.5f);
        }
        Color c1 = Layout_GetPartColorNamed(s->lay, D_08A28CB8);
        if (v1 > 0) {
            V z;
            p1.x += D_089B85D8 * 2.0f;
            p1.x -= 3.0f;
            p1.y -= 2.0f;
            Color k;
            k.word = c1.word;
            if (s->f890 == 2) SetRgb(k, 13, 48, 72);
            Number_DrawEx(D_089B8710, &(z = DigitSize()), &p1, v1, d1 - 1, 1, k.word, 1, 15, 0, 0);
            s->s750[0].f34 |= D_089BB8A4;
        } else {
            s->s750[0].f34 &= ~D_089BB8A4;
            Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A28CBC), &p1);
            p1 += V(-10.0f, 0.0f);
            s->s750[0].pos = p1;
            SetFade(s->s750[0], c1.word);
        }
        }
        {
        int v2 = s->f880;
        V p2(0.0f, 0.0f);
        int d2 = Number_CountDigits(v2);
        if (d2 == 2) {
            Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A28CC0), &p2);
        } else if (d2 == 1) {
            V t;
            V a(0.0f, 0.0f);
            Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A28CC4), &a);
            V b(0.0f, 0.0f);
            Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A28CC0), &b);
            p2 = Scale(t = Add(a, b), 0.5f);
        }
        Color c2 = Layout_GetPartColorNamed(s->lay, D_08A28CC0);
        if (v2 > 0) {
            V z;
            p2.x += D_089B85D8 * 2.0f;
            p2.x -= 3.0f;
            p2.y -= 2.0f;
            Color k;
            k.word = c2.word;
            if (s->f890 == 3) SetRgb(k, 13, 48, 72);
            Number_DrawEx(D_089B8710, &(z = DigitSize()), &p2, v2, d2 - 1, 1, k.word, 1, 15, 0, 0);
            s->s750[1].f34 |= D_089BB8A4;
        } else {
            s->s750[1].f34 &= ~D_089BB8A4;
            Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_08A28CC4), &p2);
            p2 += V(-10.0f, 0.0f);
            s->s750[1].pos = p2;
            SetFade(s->s750[1], c2.word);
        }
        }
        {
        V un;
        int i = s->f874 << 1;
        int a = s->f898[i];
        int b = s->f898[i + 1];
        V pt(0.0f, 0.0f);
        V sz(D_089BB8B0, D_089BB8B0);
        const char *text = Chunk_Find(s->f850, s->f890);
        Layout_GetPartPos(s->lay, Layout_FindPart(s->lay, D_089B88CC), &pt);
        pt.x -= 8.0f;
        Layout_DrawWrappedText(s->lay, &pt, &sz, text, a, b, s->f894, 0x50, -1, 0, 3);
        int &fr = s->f894;
        fr++;
        const char *nm = D_089B88D4;
        if (s->f890 == 7) Layout_ShowPartNamed(s->lay, nm, 0);
        else Layout_ShowPartNamed(s->lay, nm, 1);
        }
    }
    if (s->f890 != 2) {
        Color c = Layout_GetPartColorNamed(s->lay, D_08A28CB0);
        int k = c.rgba[3] << 24 | 0x71F7FF;
        c.word = k;
        Layout_SetPartColorNamed(s->lay, D_08A28CB0, c);
        PaintA(s, c);
    }
    if (s->f890 != 3) {
        Color c = Layout_GetPartColorNamed(s->lay, D_08A28CB4);
        int k = c.rgba[3] << 24 | 0x71F7FF;
        c.word = k;
        Layout_SetPartColorNamed(s->lay, D_08A28CB4, c);
        PaintB(s, c);
    }
    switch (s->f890) {
    case 0: {
        Color c0 = Layout_GetPartColorNamed(s->lay, D_08A28CC8);
        Dark(c0);
        Layout_SetPartColorNamed(s->lay, D_08A28CC8, c0);
        Color c1 = Layout_GetPartColorNamed(s->lay, D_08A28CCC);
        Dark(c1);
        Layout_SetPartColorNamed(s->lay, D_08A28CCC, c1);
        break;
    }
    case 1: {
        Color c0 = Layout_GetPartColorNamed(s->lay, D_08A28CD0);
        Dark(c0);
        Layout_SetPartColorNamed(s->lay, D_08A28CD0, c0);
        Color c1 = Layout_GetPartColorNamed(s->lay, D_08A28CD4);
        Dark(c1);
        Layout_SetPartColorNamed(s->lay, D_08A28CD4, c1);
        break;
    }
    case 2: {
        Color c0 = Layout_GetPartColorNamed(s->lay, D_08A28CD8);
        Dark(c0);
        Layout_SetPartColorNamed(s->lay, D_08A28CD8, c0);
        Color c1 = Layout_GetPartColorNamed(s->lay, D_08A28CDC);
        Dark(c1);
        Layout_SetPartColorNamed(s->lay, D_08A28CDC, c1);
        PaintA(s, c0);
        break;
    }
    case 3: {
        Color c0 = Layout_GetPartColorNamed(s->lay, D_08A28CE0);
        Dark(c0);
        Layout_SetPartColorNamed(s->lay, D_08A28CE0, c0);
        Color c1 = Layout_GetPartColorNamed(s->lay, D_08A28CE4);
        Dark(c1);
        Layout_SetPartColorNamed(s->lay, D_08A28CE4, c1);
        PaintB(s, c0);
        break;
    }
    case 4: {
        Color c0 = Layout_GetPartColorNamed(s->lay, D_08A28CE8);
        Dark(c0);
        Layout_SetPartColorNamed(s->lay, D_08A28CE8, c0);
        Color c1 = Layout_GetPartColorNamed(s->lay, D_08A28CEC);
        Dark(c1);
        Layout_SetPartColorNamed(s->lay, D_08A28CEC, c1);
        break;
    }
    case 5: {
        Color c0 = Layout_GetPartColorNamed(s->lay, D_08A28CF0);
        Dark(c0);
        Layout_SetPartColorNamed(s->lay, D_08A28CF0, c0);
        Color c1 = Layout_GetPartColorNamed(s->lay, D_08A28CF4);
        Dark(c1);
        Layout_SetPartColorNamed(s->lay, D_08A28CF4, c1);
        break;
    }
    case 6: {
        Color c0 = Layout_GetPartColorNamed(s->lay, D_08A28CF8);
        Dark(c0);
        Layout_SetPartColorNamed(s->lay, D_08A28CF8, c0);
        Color c1 = Layout_GetPartColorNamed(s->lay, D_08A28CFC);
        Dark(c1);
        Layout_SetPartColorNamed(s->lay, D_08A28CFC, c1);
        break;
    }
    case 7: {
        Color c0 = Layout_GetPartColorNamed(s->lay, D_08A28D00);
        Dark(c0);
        Layout_SetPartColorNamed(s->lay, D_08A28D00, c0);
        break;
    }
    }
    Layout_Draw(s->lay);
    Layout_Draw(s->layB);
    MenuIndicator_Draw(s->ind);
    for (int i = 0; i < 10; i++) {
        s->s110[i].Draw();
        s->s430[i].Draw();
    }
    for (int i = 0; i < 2; i++) s->s750[i].Draw();
}
