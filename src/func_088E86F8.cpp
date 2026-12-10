struct Vtx { int u; int v; int color; float x; float y; float z; };
struct CmdS { int type; CmdS *next; float f8; float fC; int b; int tex; int a; Vtx v[4]; int pad; };
struct TexInfo { char pad0[0x14]; unsigned int flags; };
struct TexSet { char pad0[8]; TexInfo *info; };
struct Tex { char pad0[0xC]; int w; int h; TexSet *set; };
extern "C" CmdS *func_088E73C4(int);
extern "C" int func_088E7448(CmdS *, int, int);
extern "C" Tex *func_088F04B8(int tex);
extern "C" void func_088E74FC(float *x, float *y, float rot);
extern "C" void func_088E8BA0(Vtx *v, int b);
extern "C" int func_088E86F8(int color, int a, int b, int tex, int layer, int pri, float x, float y, float sx, float sy, float rot)
{
    Tex *t = func_088F04B8(tex);
    CmdS *cmd;
    if (t == 0 || (t->set->info->flags & 1) == 0)
        return 0;
    cmd = (CmdS *)func_088E73C4(0x80);
    if (cmd) {
        float hw;
        float hh;
        int i;
        func_088E7448(cmd, layer, pri);
        cmd->type = 0xB;
        hw = (float)t->w * sx;
        hh = (float)t->h * sy;
        cmd->v[0].x = -hw;
        cmd->v[0].y = -hh;
        cmd->v[1].x = hw;
        cmd->v[1].y = -hh;
        cmd->v[2].x = -hw;
        cmd->v[2].y = hh;
        cmd->v[3].x = hw;
        cmd->v[3].y = hh;
        for (i = 0; i < 4; i++)
            func_088E74FC(&cmd->v[i].x, &cmd->v[i].y, rot);
        for (i = 0; i < 4; i++) {
            cmd->v[i].color = color;
            cmd->v[i].x += x;
            cmd->v[i].y += y;
        }
        cmd->f8 = 0.0f;
        cmd->fC = 0.0f;
        cmd->b = b;
        cmd->a = a;
        cmd->tex = tex;
        func_088E8BA0(cmd->v, cmd->b);
        return 1;
    }
    return 0;
}
