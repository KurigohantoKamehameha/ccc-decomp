extern int sceGeDrawSync(int);
extern int sceGeListSync(int, int);
extern int D_08AF2C9C, D_08AF2CA0;

int func_08996750(int mode, int sync)
{
    switch (mode) {
    case 0:
        return sceGeDrawSync(sync);
    case 3:
        return sceGeListSync(D_08AF2C9C, sync);
    case 4:
        return sceGeListSync(D_08AF2CA0, sync);
    case 1:
    case 2:
        break;
    }
    return 0;
}
