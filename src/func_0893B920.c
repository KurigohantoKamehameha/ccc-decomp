typedef struct Scroll { int f0; int pad; int lines; int pos; int f10; int w; int h; } Scroll;
typedef struct Item { char pad0[0x1C]; char *text; char pad20[4]; Scroll *scroll; } Item;
typedef struct Clock { int f0; int dt; } Clock;
typedef struct View { char pad0[0xD4]; Clock *clock; } View;
int Text_Parse(char *s, int a, int b, int c, int d, int *e, int *f, int g, int *h, int *i, int j);
char *TextBuf_Reserve(int n);
char *Text_Expand(char *src, char *dst, int n);
int func_0893B920(View *v, Item *it)
{
    Scroll *sc = it->scroll;
    int r = 1;
    int m;
    int n;
    char *buf;
    char *text;
    if (sc == 0 || sc->pos == -1)
        return r;
    sc->pos += v->clock->dt;
    n = Text_Parse(it->text, sc->w, sc->h, -1, -1, 0, 0, 0, 0, &n, 10);
    text = it->text;
    buf = TextBuf_Reserve(n + 1);
    buf = Text_Expand(text, buf, n + 1);
    Text_Parse(buf, sc->w, sc->h, -1, -1, 0, 0, sc->lines, &m, 0, 10);
    m = (m + sc->pad) << 8;
    if (sc->pos >= m)
        sc->pos = -1;
    return r;
}
