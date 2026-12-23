struct Shop {
    char pad0[0x50];
    char widget[0x64];
    int fB4;
    int fB8;
    int fBC;
    int fC0;
    int fC4;
};
extern "C" Shop *D_08A293E8;
extern "C" int Task_SetEnabled(Shop *, int);
extern "C" void MenuIndicator_Init(void *);
extern "C" void func_088B8848(void *, int);
extern "C" void func_088B81F8(void *, int);

extern "C" int DungeonMenu_Show(void)
{
    if (!D_08A293E8) return 0;
    Task_SetEnabled(D_08A293E8, 1);
    int r = 1;
    D_08A293E8->fB4 = 0;
    D_08A293E8->fC0 = D_08A293E8->fBC = r;
    D_08A293E8->fC4 = 0;
    MenuIndicator_Init(D_08A293E8->widget);
    func_088B8848(D_08A293E8->widget, 0xB);
    func_088B81F8(D_08A293E8->widget, 1);
    return r;
}
