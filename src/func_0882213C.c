typedef struct {
    char pad[0x14]; int id; char gap18[0x8C4]; void *model; char gap8E0[0x68]; unsigned int *flags;
    char gap94C[0x138]; float direction;
} Actor;
extern float func_088F88E0(void *, int, int);
extern void func_088F83BC(void *, void *, int, int, int, unsigned int, float);
void func_0882213C(Actor *a, Actor *b, int arg, int mode, float value)
{
    if (mode == 13 || 14 == mode) {
        mode = a->direction > 0.0f ? 14 : 13;
        if (0.0f == func_088F88E0(a->model, -1, mode))
            mode = 3;
    }
    func_088F83BC(a->model, b->model, arg, mode, b->id, *b->flags & 0x40, value);
}
