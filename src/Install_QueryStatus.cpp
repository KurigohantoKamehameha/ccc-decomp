extern "C" int sceUtilityGamedataInstallGetStatus(int, int, int, int);

extern "C" int Install_QueryStatus(int a, int b, int c, int d)
{
    return sceUtilityGamedataInstallGetStatus(a, b, c, d);
}
