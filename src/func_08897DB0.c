typedef struct {
    char pad[0x31C];
    int state;
} Menu;

extern void func_08898134(Menu *);
extern void func_088981A8(Menu *);
extern void func_088981FC(Menu *);
extern void func_08898250(Menu *);
extern void Osioki_UpdateOpenCallback(Menu *);
extern void func_088982C0(Menu *);
extern void func_088982FC(Menu *);
extern void func_08898350(Menu *);
extern void func_088983A4(Menu *);
extern void func_08898490(Menu *);

void func_08897DB0(Menu *menu)
{
    switch (menu->state) {
    case 0:
        func_08898134(menu);
        return;
    case 1:
        func_088981A8(menu);
        return;
    case 2:
        func_088981FC(menu);
        return;
    case 3:
        func_08898250(menu);
        return;
    case 4:
        Osioki_UpdateOpenCallback(menu);
        return;
    case 5:
    case 6:
    case 7:
    case 8:
    case 13:
    case 14:
        func_088982C0(menu);
        return;
    case 9:
        func_088982FC(menu);
        return;
    case 10:
        func_08898350(menu);
        return;
    case 11:
        func_088983A4(menu);
        return;
    case 12:
        func_08898490(menu);
        break;
    }
}
