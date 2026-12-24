struct S1 {
    int f0;
    int f4;
};

extern "C" void MainMenuSavePage_Enter(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->f0 = 0;
    p0->f4 = 0;
}
