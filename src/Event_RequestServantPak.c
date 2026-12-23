#include "game/save.h"
struct O { int f0; char p[0x1C0 - 4]; void *f1C0; };
extern char D_089BD828[1], D_089BD83C[1], D_089BD850[1], D_089BD864[1];
void *memset(void *, int, unsigned int); int sprintf(char *, const char *, ...); void Event_RequestPak(void *, char *, int, int, int);
void Event_RequestServantPak(struct O *o, int k)
{
    if (k == 2) {
        char buf[128];
        int area;
        int n;
        int id;
        Save *sv;
        memset(buf, 0, 0x80);
        sv = &g_Save;
        area = sv->f24;
        if (area == 0x26) {
            area = sv->f38;
            n = sv->f3C;
        } else {
            n = sv->f28;
        }
        if (area == 0x11) {
            sprintf(buf, D_089BD828, n, k);
            id = 0x6D;
        } else if (area == 0x12) {
            sprintf(buf, D_089BD83C, n, k);
            id = 0x6E;
        } else if (area == 0x13) {
            sprintf(buf, D_089BD850, n, k);
            id = 0x6F;
        } else {
            sprintf(buf, D_089BD864, n, k);
            id = 0x70;
        }
        Event_RequestPak(o->f1C0, buf, id, 1, 0);
        o->f0 = 2;
    }
}
