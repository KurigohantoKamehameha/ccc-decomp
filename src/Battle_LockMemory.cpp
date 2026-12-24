extern "C" int BattleMem_Lock(int, int, int, int);

extern "C" void Battle_LockMemory(int a, int b, int c, int d)
{
    BattleMem_Lock(a, b, c, d);
}
