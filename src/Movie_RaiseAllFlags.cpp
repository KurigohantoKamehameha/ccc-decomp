extern "C" int MovieSync_RaiseAll();

extern "C" int Movie_RaiseAllFlags(void *arg0)
{
    MovieSync_RaiseAll();
    return 0;
}
