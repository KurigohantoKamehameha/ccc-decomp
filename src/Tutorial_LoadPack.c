typedef struct { char pad[0x48]; int current, pending, f50, f54, visible, f5C, f60, f64, f68; } Tutorial;
extern const char *D_08A29214[1];
extern const char D_089BB858[1];
extern int sprintf(char *, const char *, ...);
extern void Pak_Request(char *, int, int, void *, void *);
extern void func_08893FE4(int);
void Tutorial_LoadPack(Tutorial *s, int id)
{
    char path[256];
    int one = 1;
    int missing;
    s->pending = one;
    sprintf(path, D_089BB858, D_08A29214[id]);
    missing = -1;
    Pak_Request(path, 0x400, -1, 0, 0);
    s->visible = one;
    s->f68 = 0;
    s->f5C = 0;
    s->f60 = 0;
    s->f64 = missing;
    if (s->current != 0x1F)
        func_08893FE4(1);
}
