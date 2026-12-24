extern "C" {

int MenuInput_IsLeftPressed(int);
int MenuInput_IsRightPressed(int);

int MenuInput_IsLeftRightPressed(int arg0)
{
    char new_var;
    int temp_s0;
    temp_s0 = 0xFF;
    temp_s0 = arg0 & temp_s0;
    if (MenuInput_IsLeftPressed(temp_s0) == 1) {
        new_var = 1;
        return new_var;
    }
    return MenuInput_IsRightPressed(temp_s0);
}
}
