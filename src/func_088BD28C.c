extern int Item_CountOwnedInCategory(int);
extern int *func_08804A78(int, int, int *);
extern int func_088051CC(int, int, int);
extern int func_08805248(int, int, int);

int func_088BD28C(int mode)
{
    int count = 0;
    int total = Item_CountOwnedInCategory(2);
    int index = 0;
    int itemMetadata;
    for (; index < total; ++index) {
        itemMetadata = 0;
        int *item = func_08804A78(index, 2, &itemMetadata);
        if (!item)
            continue;
        if (mode == 0 || mode == 1) {
            if (func_088051CC(item[0], item[1], mode))
                ++count;
        } else if (mode == 0x11 || mode == 0x12 || mode == 0x13 ||
                   mode == 0x14) {
            if (func_08805248(item[0], item[1], mode))
                ++count;
        }
    }
    return count;
}
