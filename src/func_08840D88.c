typedef struct {
    char pad[0xC];
    void *animation;
} Chunk;
typedef struct {
    char pad[8];
    Chunk *chunk;
} Model;
typedef struct {
    char pad[0x470];
    int a, b;
    char gap[0x464];
    Model *model;
} Actor;
typedef struct {
    Actor *actor;
    char pad[0x14];
    int mode;
    char gap[0x12D4];
    void *file;
    char pad12F4[0xC], layout[0x60];
    unsigned char active;
} State;
extern void func_088F80EC(void *), func_088F8384(Model *, int, void *), func_08843434(State *, int),
    func_0895668C(void *), File_Free(void *);
extern void Layout_Release(void *), TexBank_Free(int), ResTable_Remove(int), LayoutRes_Unload(int),
    Sound_StopVoice(void *, int, void *), func_0890D438(int, void *);
extern void *g_Sound;
void func_08840D88(State *s)
{
    if (s->actor->model->chunk->animation) {
        func_088F80EC(s->actor->model->chunk->animation);
        func_088F8384(s->actor->model, 3, 0);
        s->actor->model->chunk->animation = 0;
    }
    if (s->file) {
        func_08843434(s, 1);
        func_0895668C(s->file);
        File_Free(s->file);
        s->file = 0;
    }
    if (s->mode == 0x12 || s->mode == 0x21) {
        Layout_Release(s->layout);
        TexBank_Free(0x1F7);
        ResTable_Remove(0x7D1);
        LayoutRes_Unload(0x7D9);
        Sound_StopVoice(g_Sound, 1, 0);
    }
    func_0890D438(0x200, 0);
    Actor *actor = s->actor;
    s->active = 0;
    int *fields = (int *)((char *)actor + 0x3F0);
    fields[0x20] = 0;
    fields[0x21] = 0;
}
