#include "game/funcs.h"
#include "game/save.h"
typedef struct Dir { char pad0[0x1804]; char names[64][0x80]; int n; unsigned char f3808; unsigned char f3809; char pad380A[2]; } Dir;
extern char D_08A1FFF8[1], D_08A2001C[1], D_08A20040[1], D_08A20064[1], D_08A20088[1], D_08A200AC[1];
void func_0895CAFC(Dir *d);
int func_0895D8AC(int path, Dir *d);
void func_0895CB48(Dir *d, int a);
int sprintf(char *buf, const char *fmt, ...);
void Field_MakeSubMapPakName(void *o, int path, char *out, int a, int sel)
{
    Dir d;
    int area;
    int v;
    func_0895CAFC(&d);
    func_0895D8AC(path, &d);
    area = g_Save.f38;
    v = sel;
    if (sel < 0)
        v = g_Save.f3C;
    if (d.f3808) {
        if (area == 0x11)
            sprintf(out, D_08A1FFF8, path, v);
        else if (area == 0x12)
            sprintf(out, D_08A2001C, path, v);
        else if (area == 0x13)
            sprintf(out, D_08A20040, path, v);
        else
            sprintf(out, D_08A20064, path, v);
    } else if (d.f3809) {
        sprintf(out, D_08A20088, path, Var_Get(0xD));
    } else {
        sprintf(out, D_08A200AC, path);
    }
    func_0895CB48(&d, 2);
}
