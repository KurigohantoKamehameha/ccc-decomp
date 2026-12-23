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
extern "C" void func_088A3D44(GalleryGroup *, int);

extern "C" int Chara_GetGalleryRank(int kind)
{
    int result = 0;
    int group = -1;
    switch (kind) {
    case 2:
        group = 0;
        break;
    case 3:
        group = 1;
        break;
    case 0x22:
        group = 2;
        break;
    case 0xF:
        group = 3;
        break;
    case 0x24:
    case 0x25:
        group = 4;
        break;
    case 0x23:
        group = 5;
        break;
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
        group = 6;
        break;
    case 0x27:
        group = 7;
        break;
    case 0x28:
        group = 8;
        break;
    }
    GalleryGroup entry = func_088A3FB4(group);
    if (entry.flags.available)
        result = entry.unlockedCount;
    func_088A3D44(&entry, 2);
    return result;
}
