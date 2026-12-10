typedef struct Au { int f0; int f4; } Au;
typedef struct Stream { void *f0; Au *au; } Stream;
typedef struct Ctx { void *buf; } Ctx;
typedef struct Detail { int f0; int f4; int w; int h; int f10[12]; } Detail;
extern int D_08ADFD58;
int func_08917538(void *b);
int sceMpegGetAvcAu(void *mpeg, void *a, Au *au, int *attr);
void func_089173B4(void *b, int *out);
int sceMpegAvcDecodeYCbCr(void *mpeg, Au *au, int *buf, int *init);
int sceMpegAvcDecodeDetail(void *mpeg, Detail *d);
void func_08917408(void *b, int w, int h);
void func_08916B60(Ctx *c, int pts);
void func_08916BBC(Ctx *c, int *out);
void func_089175AC(void *b, int v);
void func_089174D0(void *b);
int Movie_DecodeVideo(void *mpeg, Stream *st, Ctx *c)
{
    int buf;
    int x;
    int init;
    int attr;
    Detail d;
    int r;
    if (func_08917538(c->buf) == 0) {
        r = 1;
    } else if ((r = sceMpegGetAvcAu(mpeg, st->f0, st->au, &attr)) == 0) {
        func_089173B4(c->buf, &buf);
        D_08ADFD58 = buf;
        r = sceMpegAvcDecodeYCbCr(mpeg, st->au, &D_08ADFD58, &init);
        if (r == 0) {
            if (init != 0) {
                r = sceMpegAvcDecodeDetail(mpeg, &d);
                if (r != 0)
                    goto end;
            }
            func_08917408(c->buf, d.w, d.h);
            func_08916B60(c, st->au->f4);
            r = 0;
            if (init == 1) {
                func_08916BBC(c, &x);
                func_089175AC(c->buf, x);
                func_089174D0(c->buf);
                r = 0;
            }
        }
    }
end:
    return r;
}
