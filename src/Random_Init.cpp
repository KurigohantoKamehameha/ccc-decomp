extern "C" int Random_Seed(int);

extern "C" void Random_Init(void)
{
    Random_Seed(0);
}
