typedef struct {
    void *data;
    char pad[0x14];
    int kind;
} Unit;

extern int func_08826A4C(void *);
extern int func_08821E40(int);
int func_0884BDEC(Unit *unit)
{
    if (!unit) {
        return 0;
    }
    int type = func_08826A4C(unit->data);
    int kind = unit->kind;
    unsigned char result = 0;
    if (type == 1 && !func_08821E40(kind)) {
        result = 1;
    }
    return result & 0xFF;
}
