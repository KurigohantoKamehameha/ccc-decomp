struct V4 { float x, y, z, w; };
struct __attribute__((aligned(16))) Mat { V4 a, b, c, pos; };
struct Obj { int f0; void *model; char pad08[4]; float fC, f10; char pad14[0x28]; float f3C, f40; char pad44[0x18C]; float f1D0, f1D4, f1D8; char pad1DC[0x5C]; int flags; char pad23C[0x3C]; int kind; };
extern "C" {
int func_088115F0(Obj *);
int func_088FD0A0(void *, int);
void func_088FCBF0(void *, int, Mat *);
void func_088FCC88(void *, int, Mat *);
void Vfpu_Mat4Identity(Mat *);
void sceVfpuMatrix4RotX(Mat *, Mat *, float);
void sceVfpuMatrix4RotY(Mat *, Mat *, float);
void sceVfpuMatrix4RotZ(Mat *, Mat *, float);
void func_08998C3C(Mat *, Mat *, float);
void func_088FE5A8(void *, int, const void *, int);
extern const int D_089A85A8[1], D_089A8584[1], D_089A8594[1], D_089A859C[1], D_089A85B4[1], D_089A85CC[1];
void func_08812CA8(Obj *o)
{
    if (func_088115F0(o)) {
        int part = 4;
        int bone = func_088FD0A0(o->model, part);
        Mat m;
        V4 pos;
        func_088FCBF0(o->model, bone, &m);
        pos = m.pos;
        Vfpu_Mat4Identity(&m);
        if (!(o->flags & 1)) sceVfpuMatrix4RotX(&m, &m, (o->fC + o->f10) * 0.017453292f);
        else sceVfpuMatrix4RotX(&m, &m, o->f1D0 * 0.017453292f);
        if (!(o->flags & 2)) sceVfpuMatrix4RotY(&m, &m, (o->f3C + o->f40) * 0.017453292f);
        else sceVfpuMatrix4RotY(&m, &m, o->f1D4 * 0.017453292f);
        sceVfpuMatrix4RotZ(&m, &m, o->f1D8 * 0.017453292f);
        func_08998C3C(&m, &m, 0.01f);
        m.pos = pos;
        func_088FCC88(o->model, bone, &m);
        switch (o->kind) {
        case 0x98: func_088FE5A8(o->model, part, D_089A85A8, 3); break;
        case 1: case 2:
            if (o->f40 <= 5.0f && o->f40 >= -5.0f && o->f10 != 0.0f) func_088FE5A8(o->model, part, D_089A8584, 4);
            else func_088FE5A8(o->model, part, 0, 0);
            break;
        case 15: func_088FE5A8(o->model, part, D_089A8594, 2); break;
        case 3: func_088FE5A8(o->model, part, D_089A859C, 3); break;
        case 6: case 25: func_088FE5A8(o->model, part, D_089A85B4, 6); break;
        case 23: case 27: func_088FE5A8(o->model, part, D_089A85CC, 1); break;

        default: func_088FE5A8(o->model, part, 0, 0); break;
        }
    }
}
}
