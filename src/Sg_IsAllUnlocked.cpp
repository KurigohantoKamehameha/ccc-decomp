extern "C" int Sg_CountUnlocked();

extern "C" int Sg_IsAllUnlocked(void)
{
    int result = Sg_CountUnlocked();
    return ((unsigned int)(result ^ 9) < 1);
}
