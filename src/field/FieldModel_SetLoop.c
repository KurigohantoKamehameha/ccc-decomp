typedef unsigned char bool;

void FieldModel_SetLoop(int *model, int loop)
{
    int offset;
    int flag;
    int value;
    int i;
    i = 0;
    if (i < model[0x125]) {
        value = loop != 0;
        offset = 0;
        flag = value;
        do {
            i = i + 1;
            *((bool *)(((*model) + offset) + 0x145)) = flag;
            offset = offset + 0x240;
        } while (i < model[0x125]);
    }
    return;
}
