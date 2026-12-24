extern "C" int FieldUi_Disable(int);

extern "C" int MainMenu_DisableFieldUi(void)
{
    int result = FieldUi_Disable(0);
    return result;
}
