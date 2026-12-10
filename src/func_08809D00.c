typedef struct {
    char pad[12];
    int value;
} Mesh;

typedef struct {
    char pad[12];
    Mesh *mesh;
} Part;

typedef struct {
    char pad[0x14];
    Part *part;
} Entry;

typedef struct {
    int f0,count;
    Entry *entries;
} Model;

typedef struct {
    char pad[0x3F0],resource[0x4F0];

    Model *model;
} Actor;

extern int func_088FD684(void *);
extern void func_088FE8F8(void *,int),func_08909DAC(int,int,int);
extern int func_08908C34(Mesh *),func_08908CB8(Mesh *);
void func_08809D00(Actor *a)
{
    void *resource = a->resource;
    int count = func_088FD684(resource);
    int i = 0;
    for (; i < count; ++i) {
        func_088FE8F8(resource, i);
    }

    Model *model = a->model;
    if (model) {
        int count = model->count;
        int j = 0;
        int offset = 0;
        if (j < count) do {
            Part *part = ((Entry *)((char *)a->model->entries + offset))->part;
            if (part && part->mesh) {
                Mesh *mesh = part->mesh;
                int first = func_08908C34(mesh);
                int second = func_08908CB8(part->mesh);
                func_08909DAC(first, second, part->mesh->value);
            }
            ++j;
            offset += sizeof(Entry);
        } while (j < count);
    }
}
