struct Vtx { int u; int v; int color; float x; float y; float z; };
struct CmdV { int type; CmdV *next; float dx; float dy; int b; int c; int a; Vtx *verts; };
extern "C" CmdV *func_088E73C4(int);
extern "C" int func_088E7448(CmdV *, int, int);
extern "C" Vtx *sceGuGetMemory(int);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void func_088E8BA0(Vtx *v, int b);
extern "C" int func_088E790C(Vtx *src, int a, int b, int c, int layer, int pri, float dx, float dy)
{
    CmdV *cmd = (CmdV *)func_088E73C4(0x20);
    if (cmd) {
        int i;
        func_088E7448(cmd, layer, pri);
        cmd->type = 2;
        cmd->verts = sceGuGetMemory(0x60);
        memcpy(cmd->verts, src, 0x60);
        for (i = 0; i < 4; i++) {
            cmd->verts[i].x += dx;
            cmd->verts[i].y += dy;
        }
        cmd->dx = dx;
        cmd->dy = dy;
        cmd->a = a;
        cmd->b = b;
        cmd->c = c;
        func_088E8BA0(cmd->verts, b);
        return 1;
    }
    return 0;
}
