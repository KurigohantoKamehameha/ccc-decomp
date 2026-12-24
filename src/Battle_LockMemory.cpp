extern "C" int BattleMem_Lock(int, int, int, int);

extern "C" int Battle_LockMemory(int a, int b, int c, int d)
{
    return BattleMem_Lock(a, b, c, d);
}
