struct Install;
extern "C" int sceUtilityGamedataInstallGetStatus(int, int, int, int);

extern "C" int Install_QueryStatus(Install *install, int b, int c, int d)
{
    return sceUtilityGamedataInstallGetStatus((int)install, b, c, d);
}
