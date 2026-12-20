typedef struct {
    char pad[12];
    int value;
} Mesh;

typedef struct {
    char pad[12];
    Mesh *mesh;
} Part;

typedef struct {
    char pad[0x3F0];
    char resource[0x4F0];
} Actor;

typedef struct {
    unsigned char red, green, blue, alpha;
} Color;

extern char D_089A832C[1];
extern int func_088FD69C(void *, const char *);
extern Part *func_088FD5D4(void *, int);
extern int func_088FE7E0(void *, int);
extern int func_088FE820(void *, int);
extern void func_08909E30(int, int, int, int, int, int, int, int);

extern int func_0880B5AC(Actor *);

void Actor_SetLegColor(Actor *actor, const Color *colors, int count)
{
    if (!colors) {
        return;
    }
    void *resource = actor->resource;
    int index = func_088FD69C(resource, D_089A832C);
    if (index < 0) {
        return;
    }
    Part *part = func_088FD5D4(resource, index);
    if (!part || !part->mesh) {
        return;
    }
    int first = func_088FE7E0(resource, index);
    int second = func_088FE820(resource, index);
    switch (func_0880B5AC(actor)) {
    case 0: {
        int colorIndex = 0;
        if (colorIndex < count) do {
            func_08909E30(first, second, part->mesh->value, colorIndex,
                          colors[colorIndex].red, colors[colorIndex].green,
                          colors[colorIndex].blue, colors[colorIndex].alpha);
            ++colorIndex;
        } while (colorIndex < count);
        break;
    }
    case 1: {
        int colorIndex = 0;
        if (colorIndex < count) do {
            func_08909E30(first, second, part->mesh->value, colorIndex,
                          colors[colorIndex].red, colors[colorIndex].green,
                          colors[colorIndex].blue, colors[colorIndex].alpha);
            ++colorIndex;
        } while (colorIndex < count);
        break;
    }
    case 2:
        break;
    case 3: {
        int colorIndex = 0;
        do {
            func_08909E30(first, second, part->mesh->value, colorIndex,
                          colors[colorIndex].red, colors[colorIndex].green,
                          colors[colorIndex].blue, colors[colorIndex].alpha);
            ++colorIndex;
        } while (colorIndex < 5);
        break;
    }
    case 4: {
        int colorIndex = 0;
        do {
            func_08909E30(first, second, part->mesh->value, colorIndex,
                          colors[colorIndex].red, colors[colorIndex].green,
                          colors[colorIndex].blue, colors[colorIndex].alpha);
            ++colorIndex;
        } while (colorIndex < 10);
        break;
    }
    }
}
