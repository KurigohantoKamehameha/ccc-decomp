extern "C" {
struct O { int f0; int a[4]; int f14; int p18[3]; unsigned char b24; char p[15]; int f34; int f38; int f3C; };
int sceAtracGetStreamDataInfo(int, unsigned char **, unsigned int *, unsigned int *);
void Atrac_AddData(O *o);
int MemFile_Read(int, int, unsigned char *, unsigned int, unsigned int);
int func_0890D6FC(int, int, unsigned char *, unsigned int, unsigned int, int);
void Atrac_GetStreamInfo(O *o)
{
    unsigned char *buf;
    unsigned int size, pos;
    int r;
    if (o->b24) {
        Atrac_AddData(o);
        return;
    }
    r = sceAtracGetStreamDataInfo(o->f14, &buf, &size, &pos);
    if (size == 0 || r < 0) return;
    if (o->f38) {
        MemFile_Read(o->f38, o->f3C, buf, pos, size);
    } else {
        if (func_0890D6FC(o->f34, o->f0, buf, pos, size, 0) == -1) return;
        o->b24 = 1;
    }
}

}
