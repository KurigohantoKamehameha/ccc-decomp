struct Cmd5 { int type; Cmd5 *next; float f8, fC, f10, f14, f18; int f1C; int f20; int f24; int f28; };
extern "C" Cmd5 *func_088E73C4(int);
extern "C" int func_088E7448(Cmd5 *, int, int);
extern "C" int func_088E77E0(int a, int b, int c, int d, int layer, int pri, float x0, float y0, float x1, float y1, float x2)
{
    Cmd5 *cmd = (Cmd5 *)func_088E73C4(0x2C);
    if (!cmd)
        return 0;
    func_088E7448(cmd, layer, pri);
    cmd->type = 1;
    cmd->f8 = x0;
    cmd->fC = y0;
    cmd->f10 = x1;
    cmd->f14 = y1;
    cmd->f18 = x2;
    cmd->f24 = b;
    cmd->f1C = c;
    cmd->f20 = d;
    cmd->f28 = a;
    return 1;
}
