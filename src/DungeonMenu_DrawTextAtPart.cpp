struct DungeonMenu;
struct Mob;
struct Entry {
    char pad0[0x10];
    int layer;
    char pad14[0x24];
    float x;
    char pad3C[0x1C];
    float y;
    char pad5C[0x12B];
    unsigned char alpha;
    char pad188[0x58];
};

struct Table {
    char pad0[0x88];
    Entry *entries;
};

struct Owner {
    int f0;
    Table *table;
};

extern "C" void Text_Draw(
    float, float, int, int, const char *, int, unsigned int, float, float, int, unsigned int, int, int, int, int);

extern "C" void DungeonMenu_DrawTextAtPart(DungeonMenu *dungeonMenu, Mob *mob, int a, int index, float x, float y, const char *text, int rgb, int align)
{
    void *self = (void *)dungeonMenu;
    Owner *owner = (Owner *)mob;
    Entry *e = &owner->table->entries[index];
    Text_Draw(x + e->x, y + (e->y + 8.0f), a, -1, text, align,
        e->alpha << 24 | ((rgb >> 16) & 0xFF) << 16 | ((rgb >> 8) & 0xFF) << 8 | (rgb & 0xFF), 1.0f, 1.0f, 0, 0x200000,
        1, e->layer, 0, 0);
}
