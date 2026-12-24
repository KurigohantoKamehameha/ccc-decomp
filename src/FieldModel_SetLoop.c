typedef unsigned char bool;

void FieldModel_SetLoop(int *model, int loop)
{
    int offset;
    int new_var;
    int new_var2;
    int i;
    i = 0;
    if (i < model[0x125]) {
        new_var2 = loop != 0;
        offset = 0;
        new_var = new_var2;
        do {
            i = i + 1;
            *((bool *)(((*model) + offset) + 0x145)) = new_var;
            offset = offset + 0x240;
        } while (i < model[0x125]);
    }
    return;
}
