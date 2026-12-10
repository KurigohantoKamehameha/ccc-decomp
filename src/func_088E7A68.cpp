struct Rc { int x; int y; int w; int h; };
struct CmdR { int type; CmdR *next; int x0; int y0; int x1; int y1; };
extern "C" CmdR *func_088E73C4(int);
extern "C" int func_088E7448(CmdR *, int, int);
static inline void ClampI(int *v, int lo, int hi) { *v = *v < lo ? lo : (*v > hi ? hi : *v); }
extern "C" int func_088E7A68(Rc *r, int layer, int pri, float dx, float dy)
{
    CmdR *cmd = (CmdR *)func_088E73C4(0x18);
    if (cmd) {
        func_088E7448(cmd, layer, pri);
        cmd->type = 3;
        {
            int x0 = r->x + (int)dx, y0 = r->y + (int)dy, x1 = r->w + (int)dx, y1 = r->h + (int)dy;
            cmd->x0 = x0;
            cmd->y0 = y0;
            cmd->x1 = x1;
            cmd->y1 = y1;
        }
        ClampI(&cmd->x0, 0, 0x1E0);
        ClampI(&cmd->x1, 0, 0x1E0);
        ClampI(&cmd->y0, 0, 0x110);
        ClampI(&cmd->y1, 0, 0x110);
        return 1;
    }
    return 0;
}
