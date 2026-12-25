extern "C" {

int MenuInput_IsUpPressed(unsigned char);
int MenuInput_IsDownPressed(int);

int MenuInput_IsUpDownPressed(void)
{
    int r = 1;
    if (MenuInput_IsUpPressed(1) == 1) {
        return r;
    }
    return MenuInput_IsDownPressed(1);
}
}
