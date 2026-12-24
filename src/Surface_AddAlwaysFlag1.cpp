extern "C" int g_SurfaceFlagsAlways;

extern "C" void Surface_AddAlwaysFlag1(void)
{
    g_SurfaceFlagsAlways = (g_SurfaceFlagsAlways | 1);
}
