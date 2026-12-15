typedef struct Vtx { float u, v; char pad[0x10]; } Vtx;
#define SWAP(a, b) { float tu = (a).u, tv = (a).v; (a).u = (b).u; (a).v = (b).v; (b).u = tu; (b).v = tv; }
void func_088E8BA0(Vtx *q, int mode)
{
    switch (mode) {
    case 1:
        SWAP(q[0], q[1]);
        SWAP(q[2], q[3]);
        break;
    case 2:
        SWAP(q[0], q[2]);
        SWAP(q[1], q[3]);
        break;
    case 3:
        SWAP(q[0], q[3]);
        SWAP(q[1], q[2]);
        break;
    }
}
