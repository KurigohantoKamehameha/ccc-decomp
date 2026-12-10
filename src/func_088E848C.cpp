struct Cmd { int type; Cmd *next; float f8, fC, f10, f14, f18, f1C; int f20; int f24; int f28; int f2C; int f30; };
extern "C" Cmd *func_088E73C4(int);
extern "C" int func_088E7448(Cmd *, int, int);
extern "C" int func_088E848C(int a, int b, int c, int d, int e, int layer, int pri, float x0, float y0, float x1, float y1, float x2, float y2)
{
    Cmd *cmd = (Cmd *)func_088E73C4(0x34);
    if (!cmd)
        return 0;
    func_088E7448(cmd, layer, pri);
    cmd->type = 6;
    cmd->f8 = x0;
    cmd->fC = y0;
    cmd->f10 = x1;
    cmd->f14 = y1;
    cmd->f18 = x2;
    cmd->f1C = y2;
    cmd->f20 = a;
    cmd->f24 = e;
    cmd->f28 = d;
    cmd->f2C = b;
    cmd->f30 = c;
    return 0;
}
