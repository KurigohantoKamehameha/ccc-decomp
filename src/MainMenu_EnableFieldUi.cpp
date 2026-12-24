extern "C" int FieldUi_Enable(int, int, int, int);

extern "C" int MainMenu_EnableFieldUi(int a, int b, int c, int d)
{
    return FieldUi_Enable(a, b, c, d);
}
