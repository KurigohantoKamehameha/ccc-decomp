struct Sizes { int f0, f4, f8; };
struct Settings { int f[8]; };
struct Reader { char pad00[0x28]; char header[0x178]; int f1A0; };
extern void func_0896E918(int, struct Settings *);
extern long long func_089834A8(void *);
extern long long func_089835A0(void *);
extern long long func_08983588(void *);
extern int func_089834C4(void *);
extern int func_089834FC(void *);
extern int func_0898353C(void *);
extern int func_08974E34(struct Sizes *, struct Sizes *, int);

int func_08974F1C(struct Reader *reader, int *total, int *b, int *c, int *a)
{
    struct Sizes in, out;
    struct Settings settings;
    int align, size;
    in.f8 = 0;
    in.f0 = 0;
    in.f4 = 0;
    out.f8 = 0;
    out.f0 = 0;
    out.f4 = 0;
    if (reader != 0) {
        if (func_089834A8(reader->header) != 0)
            in.f4 = func_089834C4(reader->header);
        if (func_089835A0(reader->header) != 0)
            in.f8 = func_089834FC(reader->header);
        if (func_08983588(reader->header) != 0)
            in.f0 = func_0898353C(reader->header);
        align = reader->f1A0;
    } else {
        func_0896E918(0, &settings);
        align = settings.f[6];
    }
    size = func_08974E34(&out, &in, align);
    if (total != 0)
        *total = size;
    if (b != 0)
        *b = out.f4;
    if (a != 0)
        *a = out.f0;
    if (c != 0)
        *c = out.f8;
    return out.f8;
}
