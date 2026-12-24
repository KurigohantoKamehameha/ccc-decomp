extern "C" int Random_Seed(int);

extern "C" int Random_Init(void)
{
    int r0 = Random_Seed(0);
    return r0;
}
