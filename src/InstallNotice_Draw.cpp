extern "C" int InstallNotice_IsOpen(char *);
extern "C" void Surface_Draw(char *);

extern "C" void InstallNotice_Draw(char *p)
{
    if (InstallNotice_IsOpen(p))
        Surface_Draw(p + 0x50);
}
