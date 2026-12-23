struct T { char p0[0x34]; unsigned char f34; char p35[0x43]; void *f78; };
extern "C" T *D_08A2B620;
extern "C" int FieldScene_Unload(T *);
extern "C" int func_0893B0C4(void *);
extern "C" void func_08816D48(void);
extern "C" void func_0895843C(void);
extern "C" void func_08959F04(void);
extern "C" void Event_CloseCurrent(void);
extern "C" void func_089596B4(void);
extern "C" void func_08966590(void);
extern "C" void func_08961328(void);
extern "C" void Select_Close(void);
extern "C" void func_088CC758(void);
extern "C" void func_08965C94(void);
extern "C" void func_08871F7C(void);
extern "C" void func_0890DA30(void);
extern "C" void func_089675A4(void)
{
    if (D_08A2B620) {
        FieldScene_Unload(D_08A2B620);
        if (D_08A2B620->f78) func_0893B0C4(D_08A2B620->f78);
        D_08A2B620->f34 = 1;
        D_08A2B620 = 0;
        func_08816D48();
        func_0895843C();
        func_08959F04();
        Event_CloseCurrent();
        func_089596B4();
        func_08966590();
        func_08961328();
        Select_Close();
        func_088CC758();
        func_08965C94();
        func_08871F7C();
        func_0890DA30();
    }
}
