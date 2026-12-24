#include "game/name_entry.h"

extern "C" {
void *memset(void *, int, unsigned int);
unsigned int CharTable_GetRowCount(void *);
unsigned int CharTable_GetRowLength(void *, unsigned int);
int CharTable_Get(void *, char **, unsigned int, unsigned int);

unsigned int NameEntry_FindKanjiRow(struct NameEntry *entry, const char *key, unsigned int *out)
{
    unsigned int n;
    char want[2], got[2];
    char *s;
    unsigned int i, j;
    void *t;
    entry->kanjiRow = -1;
    if (key) {
        memset(want, 0, 4);
        want[0] = key[0];
        want[1] = key[1];
        i = 0;
        t = entry->kanjiTable;
        while (1) {
            n = CharTable_GetRowCount(t);
            j = 0;
            if (n <= i)
                break;
            for (; n = CharTable_GetRowLength(t, i), j < n; j++) {
                memset(got, 0, 4);
                s = 0;
                if (CharTable_Get(t, &s, i, j) == 1) {
                    got[0] = s[0];
                    got[1] = s[1];
                    if (got[0] == want[0] && got[1] == want[1]) {
                        out[0] = i;
                        out[1] = j;
                        entry->kanjiRow = i;
                        return 1;
                    }
                }
            }
            i++;
        }
    }
    return 0;
}
}
