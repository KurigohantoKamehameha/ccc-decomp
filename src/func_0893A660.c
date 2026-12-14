extern int D_08A2A250;
int func_0893A60C(int);
int func_0893A660(void)
{
    int id;
    while (func_0893A60C(D_08A2A250)) {
        D_08A2A250++;
        if (D_08A2A250 == 0x100) D_08A2A250 = 0;
    }
    id = D_08A2A250;
    D_08A2A250++;
    if (D_08A2A250 == 0x100) D_08A2A250 = 0;
    return id;
}
