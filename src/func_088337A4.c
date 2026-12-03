typedef struct G { char p[0xCE4]; int v[1]; } G;
extern G g_Save;
extern int func_088220EC(void);
int func_088337A4(void)
{
    int r = -1;
    int i = func_088220EC();
    if (i != -1) r = g_Save.v[i];
    return r;
}
