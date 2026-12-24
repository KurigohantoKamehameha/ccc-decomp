struct S {
    int v;
};

extern "C" void MainMenuStatusPage_Enter(void *sArg)
{
    S *s = (S *)sArg;
    s->v = 0;
}
