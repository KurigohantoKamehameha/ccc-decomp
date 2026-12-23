struct Vtx { int u; int v; int color; float x; float y; float z; };
struct CmdS { int type; CmdS *next; float f8; float fC; int b; int tex; int a; Vtx v[4]; int pad; };
struct TexInfo { char pad0[0x14]; unsigned int flags; };
struct TexSet { char pad0[8]; TexInfo *info; };
struct Tex { char pad0[0xC]; int w; int h; TexSet *set; };
extern "C" CmdS *GfxCmd_New(int);
extern "C" int GfxCmd_Push(CmdS *, int, int);
extern "C" Tex *TexBank_GetImage(int tex);
extern "C" void Gfx_RotatePoint(float *x, float *y, float rot);
extern "C" void Gfx_FlipQuad(Vtx *v, int b);
extern "C" int Gfx_DrawSprite(int color, int a, int b, int tex, int layer, int pri, float x, float y, float sx, float sy, float rot)
{
    Tex *t = TexBank_GetImage(tex);
    CmdS *cmd;
    if (t == 0 || (t->set->info->flags & 1) == 0)
        return 0;
    cmd = (CmdS *)GfxCmd_New(0x80);
    if (cmd) {
        float hw;
        float hh;
        int i;
        GfxCmd_Push(cmd, layer, pri);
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
            Gfx_RotatePoint(&cmd->v[i].x, &cmd->v[i].y, rot);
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
        Gfx_FlipQuad(cmd->v, cmd->b);
        return 1;
    }
    return 0;
}
