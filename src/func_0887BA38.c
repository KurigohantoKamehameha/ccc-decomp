typedef struct MenuPack {
    char pad0[0x4C];
    int index;
    int state;
} MenuPack;

extern const char *D_08A289B0[1];
extern const char D_089B6418[1];
void func_08893FE4(int);
int sprintf(char *, const char *, ...);
void Pak_Request(char *, int, int, int, int);

void func_0887BA38(MenuPack *menu, int index)
{
    char path[256];
    menu->state = 0; menu->index = index;
    func_08893FE4(0);
    sprintf(path, D_089B6418, D_08A289B0[index]);
    Pak_Request(path, 0, -1, 0, 0);
}
