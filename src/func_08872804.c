extern void *memset(void *, int, unsigned int);
extern int strcmp(const char *, const char *);
extern void func_088E4210(const char *, char *);
extern void func_088E430C(char *, char *);
typedef struct {
    int f0;
    const char *name;
    int id;
} Entry;
extern const Entry D_089B3B30[1];
int func_08872804(const char *name)
{
    char buf[255];
    int result = -1;
    unsigned int i;
    memset(buf, 0, 255);
    func_088E4210(name, buf);
    func_088E430C(buf, buf);
    i = 0;
    const Entry *entry = D_089B3B30;
    do {
        int different = strcmp(buf, entry->name);
        ++i;
        if (!different) {
            result = entry->id;
            break;
        }
        ++entry;
    } while (i < 110);
    return result;
}
