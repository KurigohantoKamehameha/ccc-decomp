extern "C" char D_08B65670[];
extern "C" char D_08A29668[];
extern "C" void Script_Init(void);
extern "C" void __vec_new(void *, int, int, void (*)(void));
extern "C" void __record_needed_destruction(void *);

extern "C" void func_088E0DB0(void)
{
    __vec_new(D_08B65670, 0x20, 0xE0, Script_Init);
    __record_needed_destruction(D_08A29668);
}
