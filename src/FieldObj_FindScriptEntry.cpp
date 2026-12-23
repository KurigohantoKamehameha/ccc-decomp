#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    char pad00[8];
    int f08;
} Sub80;
typedef struct {
    char pad00[0x44];
    char *base;
    char pad48[0x38];
    Sub80 *f80;
    char pad84[0x5C];
} Slot;
extern Slot g_FieldObjScripts[0x20];
int strcmp(const char *, const char *);
int FieldObj_FindScriptEntry(int unused, const char *name, int *outSlot, int *outIndex) {
    int i = 0;
    Slot *s = &g_FieldObjScripts[i];
    do {
        if (s->f80) {
            int j; int *p = (int *)(s->base + s->f80->f08); for (j = 0; *p; j++) {
                if (strcmp(s->base + *p, name) == 0) {
                    if (outSlot) *outSlot = i;
                    if (outIndex) *outIndex = j;
                    return 1;
                }
                p++;
            }
        }
        ++i; ++s;
    } while (i < 0x20);
    return 0;
}
#ifdef __cplusplus
}
#endif
