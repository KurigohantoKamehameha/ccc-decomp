#include "game/save.h"
struct MyRoom;

extern "C" {
extern char D_089BCFC0[1], D_089BCFC8[1], D_089BCFDC[1], D_089BCFE8[1], D_089BCFF4[1], D_089BD000[1];
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
int TexBank_Load(char *, int, int);

int MyRoom_LoadAssets(MyRoom *myRoom)
{
    char buf[64];
    int id;
    memset(buf, 0, 0x40);
    if (g_Save.servantId == 0x11) {
        sprintf(buf, D_089BCFC0, D_089BCFC8, D_089BCFDC);
        id = 0x29A;
    } else if (g_Save.servantId == 0x12) {
        sprintf(buf, D_089BCFC0, D_089BCFC8, D_089BCFE8);
        id = 0x29B;
    } else if (g_Save.servantId == 0x13) {
        sprintf(buf, D_089BCFC0, D_089BCFC8, D_089BCFF4);
        id = 0x29C;
    } else {
        sprintf(buf, D_089BCFC0, D_089BCFC8, D_089BD000);
        id = 0x29D;
    }
    if (TexBank_Load(buf, id, 0) == 0) {
        return 0;
    }
    return 1;
}
}
