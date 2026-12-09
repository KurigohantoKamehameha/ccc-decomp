typedef struct {
    float x, y, z;
} Vec;

typedef struct {
    char pad[0x980];
    int flags;
    int id;
    int frame;
    float speed;
} State;

extern int func_08968438(void *name);
extern Vec *func_089683F0(int id, void *scratch);
extern void func_0880952C(State *self, float x, float y, float z);

void func_0880B9E0(State *self, void *name, int flags, float speed)
{
    int id = func_08968438(name);
    int scratch;

    if (id != -1) {
        Vec *position = func_089683F0(id, &scratch);
        func_0880952C(self, position->x, position->y, position->z);

        self->id = id;
        self->frame = 0;
        self->speed = speed;
        self->flags |= 1;
        self->flags &= ~2u;
        self->flags |= flags;
    }
}
