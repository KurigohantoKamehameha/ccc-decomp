extern "C" int FieldUi_Enable(int, int, int, int);

extern "C" void MainMenu_EnableFieldUi(int a, int b, int c, int d)
{
    FieldUi_Enable(a, b, c, d);
}
