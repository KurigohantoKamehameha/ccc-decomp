typedef struct {
    int group;
    int id;
} Entry;

extern const Entry *Equip_Find(int, int);
extern int func_088BCB80(void);
extern int func_088BCBEC(int, const Entry **, int *);

int func_088BCD88(int group, int id, const Entry **entry, int *quantity)
{
    const Entry *selected = Equip_Find(group, id);
    if (selected == 0) {
        *entry = selected;
        *quantity = 0;
        return 1;
    }

    const Entry *owned = 0;
    int count = 0;
    int length = func_088BCB80();
    int index = 0;
    if (index < length) {
        do {
            if (func_088BCBEC(index, &owned, &count)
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
