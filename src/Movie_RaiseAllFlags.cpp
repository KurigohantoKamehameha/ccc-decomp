extern "C" int MovieSync_RaiseAll();

extern "C" int Movie_RaiseAllFlags(void)
{
    MovieSync_RaiseAll();
    return 0;
}
