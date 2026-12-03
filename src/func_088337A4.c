typedef struct G { char p[0xCE4]; int v[1]; } G;
extern G D_08AF5E18;
extern int func_088220EC(void);
int func_088337A4(void)
{
    int r = -1;
    int i = func_088220EC();
    if (i != -1) r = D_08AF5E18.v[i];
    return r;
}
