typedef struct {
    int group;
    int id;
} Entry;

extern const Entry *Item_Find(int, int);
extern int func_088BCB64(void);
extern int func_088BCB9C(int, const Entry **, int *);

int func_088BCC3C(int group, int id, const Entry **entry, int *quantity)
{
    const Entry *selected = Item_Find(group, id);
    if (selected == 0) {
        *entry = selected;
        *quantity = 0;
        return 1;
    }

    const Entry *owned = 0;
    int count = 0;
    int length = func_088BCB64();
    int index = 0;
    if (index < length) {
        do {
            if (func_088BCB9C(index, &owned, &count)
                && selected->group == owned->group && selected->id == owned->id) {
                *entry = owned;
                *quantity = count;
                return 1;
            }
            ++index;
        } while (index < length);
    }

    *entry = selected;
    *quantity = 0;
    return 1;
}
