extern "C" {
typedef struct E {
    char d[0x40];
} E;

void SgLine_Clear(E *);

void SgLines_Clear(E (*a)[2])
{
    int i, j;
    for (i = 0; i < 11; i++)
        for (j = 0; j < 2; j++)
            SgLine_Clear(&a[i][j]);
}
}
