struct S {
    int v;
};

extern "C" void MainMenuStatusPage_Enter(S *s)
{
    s->v = 0;
}
