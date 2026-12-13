typedef struct __attribute__((aligned(16))) {
    float x;
    float y;
    float z;
} Position;

typedef struct {
    char contents[0xE0];
} LayoutEntry;

typedef struct {
    int id;
    int count;
    char pad08[4];
    LayoutEntry *entries;
} LayoutResource;

extern LayoutResource *func_088E4740(int id);
extern void func_088E4E24(LayoutEntry *entry, const Position *position);
extern Position D_08B65520;

int func_088B988C(int id)
{
    LayoutResource *resource = func_088E4740(id);
    if (resource) {
        int index = 0;
        if (index < resource->count) {
            do {
                LayoutEntry *entry = &resource->entries[index];
                if (entry) {
                    Position position;
                    position.x = D_08B65520.x;
                    position.y = D_08B65520.y;
                    position.z = D_08B65520.z;
                    func_088E4E24(entry, &position);
                }
                ++index;
            } while (index < resource->count);
        }
        return 1;
    }
    return 0;
}
