extern "C" char D_08B65670[];
extern "C" char D_08A29668[];
extern "C" void Script_Init(void);
extern "C" void __vec_new(void *, int, int, void (*)(void));
extern "C" void func_08987F38(void *);

extern "C" void func_088E0DB0(void)
{
    __vec_new(D_08B65670, 0x20, 0xE0, Script_Init);
    func_08987F38(D_08A29668);
}
