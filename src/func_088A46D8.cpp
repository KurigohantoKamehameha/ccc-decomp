struct GroupFlags {
    unsigned char available;
    unsigned char enabled;
};

struct GalleryGroup {
    int group;
    int unlockedCount;
    int remaining;
    GroupFlags flags;
};

extern "C" GalleryGroup func_088A3FB4(int);

struct GalleryList {
    GalleryGroup entries[9];
    int ids[9];
    int variants[9];
    int resources[9];
    int count;
};

extern "C" GalleryList *func_088A3D70(GalleryList *);
extern "C" int func_088A4568(int);
extern "C" int func_088A4470(int);
extern "C" int func_088A45DC(int);

extern "C" void func_088A46D8(GalleryList *out)
{
    GalleryList list;
    func_088A3D70(&list);
    for (int i = 0; i < 9; ++i) {
        GalleryGroup entry = func_088A3FB4(i);
        if (entry.flags.available) {
            list.entries[list.count] = entry;
            list.ids[list.count] = func_088A4568(entry.group);
            list.resources[list.count] = func_088A4470(list.ids[list.count]);
            list.variants[list.count] = func_088A45DC(entry.group);
            ++list.count;
        }
    }
    *out = list;
}
