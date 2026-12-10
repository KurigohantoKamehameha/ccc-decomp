typedef struct Scroll { unsigned int flags; int pad; int lines; int pos; int f10; int w; int h; } Scroll;
typedef struct Item { char pad0[0x1C]; char *text; char pad20[4]; Scroll *scroll; char pad28[0x38 - 0x28]; float x; char pad3C[0x58 - 0x3C]; float y; } Item;
int Text_Parse(char *s, int a, int b, int c, int d, int *e, int *f, int g, int *h, int *i, int j);
char *TextBuf_Reserve(int n);
char *Text_Expand(char *src, char *dst, int n);
int DialogBox_DrawFullScreenArrow(void *v, Item *it, float *x, float *y)
{
    Scroll *sc = it->scroll;
    int m;
    int w;
    int h;
    int n;
    char *buf;
    char *text;
    n = Text_Parse(it->text, sc->w, sc->h, -1, -1, 0, 0, 0, 0, &n, 10);
    text = it->text;
    buf = TextBuf_Reserve(n + 1);
    buf = Text_Expand(text, buf, n + 1);
    Text_Parse(buf, sc->w, sc->h, -1, -1, &w, &h, sc->lines, &m, 0, sc->w);
    if (sc->flags & 2) {
        w >>= 1;
        *x = it->x + w;
    } else {
        *x = it->x + w;
    }
    if (sc->flags & 4) {
        *y = it->y;
        *y -= (h * 14) >> 1;
        *y += h * sc->h;
    } else {
        *y = it->y + h * sc->h;
    }
    return 1;
}
