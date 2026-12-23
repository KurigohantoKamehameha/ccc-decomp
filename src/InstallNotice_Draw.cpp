extern "C" int InstallNotice_IsOpen(char *);
extern "C" void func_088B9680(char *);

extern "C" void InstallNotice_Draw(char *p)
{
    if (InstallNotice_IsOpen(p))
        func_088B9680(p + 0x50);
}
