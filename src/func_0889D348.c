typedef struct E { char d[0x40]; } E;
void func_0889D2DC(E *);
void func_0889D348(E (*a)[2])
{
    int i, j;
    for (i = 0; i < 11; i++)
        for (j = 0; j < 2; j++)
            func_0889D2DC(&a[i][j]);
}
