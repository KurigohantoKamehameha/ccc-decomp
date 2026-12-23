extern "C" {
typedef struct NameId { const char *name; int id; } NameId;
extern NameId D_08A1F504[0x26];
extern int strcmp(const char *, const char *);
int NamePlate_FindIconId(const char *name)
{
    int r = -1;
    unsigned int i;
    for (i = 0; i < 0x26; i++) {
        if (strcmp(D_08A1F504[i].name, name) == 0) {
            r = D_08A1F504[i].id;
            break;
        }
    }
    return r;
}

}
