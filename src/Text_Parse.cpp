#include "game/save.h"
#ifdef __cplusplus
extern "C" {
#endif
extern char D_089BE170[4];
extern char D_089BE174[4];
extern char D_089BE178[4];
extern int g_TextNumberVars[256];
char *strstr(const char *, const char *);
int strlen(const char *);
int atoi(const char *);
int sprintf(char *, const char *, ...);
char *CharaId_GetClassName(int);
char *ChaData_Text0(int);
char *ItemParam_FindData(int, int);
int Flag_Get(int);
#define VARS ((int *)0x08B2924C)
#define SJIS(c)                                                                                                        \
    (((unsigned char)(c) >= 0x81 && (unsigned char)(c) < 0xA0) ||                                                      \
        ((unsigned char)(c) >= 0xE0 && (unsigned char)(c) < 0xFD))
#define SKIP(k)                                                                                                        \
    p += k;                                                                                                            \
    n += k
#define GROW(k)                                                                                                        \
    if (width)                                                                                                         \
    *width += k
#define WAIT(k)                                                                                                        \
    if (time)                                                                                                          \
    *time += k

int Text_Parse(const char *src, int w, int h, int wrap, int maxLine, int *width, int *lines, int adv, int *time,
    int *length, int space)
{
    const char *p = src;
    int count = 0;
    int skip = 0;
    int line = 0;
    int n = 0;
    int col = 0;
    int cw = w;
    int ca;
    if (width)
        *width = 0;
    if (time)
        *time = 0;
    ca = adv;
    while (*p) {
        if (col == wrap) {
            if (line == maxLine) {
                if (lines)
                    *lines = line;
                if (length)
                    *length = n;
                return count;
            }
            if (maxLine != -1)
                count = 0;
            col = 0;
            if (width)
                *width = 0;
            line++;
        }
        if (SJIS(*p)) {
            if (skip) {
                n += 2;
                p += 2;
                continue;
            }
            GROW(cw);
            count++;
            col++;
            n += 2;
            WAIT(ca);
            p += 2;
            continue;
        }
        switch (*p) {
        case '#':
            if (p[1] == 'C') {
                if (p[2] == 'D' && p[3] == 'E' && p[4] == 'F') {
                    SKIP(5);
                    continue;
                }
                SKIP(11);
                continue;
            }
            if (p[1] == 'R') {
                if (p[2] == 'E' && p[3] == 'N' && p[4] == 'D') {
                    SKIP(5);
                    continue;
                }
                if (p[2] == 'U' && p[3] == 'B') {
                    if (p[4] == 'E') {
                        skip = 0;
                        SKIP(5);
                        continue;
                    }
                    if (p[4] == 'S') {
                        skip = 1;
                        SKIP(5);
                        continue;
                    }
                }
                if (p[2] == 'O' && p[3] == 'F' && p[4] == 'S') {
                    n += 9;
                    p += 9;
                    continue;
                }
                SKIP(11);
                continue;
            }
            if (p[1] == 'S' && p[2] == 'V' && p[3] == 'T' && p[4] == '[') {
                const char *end = strstr(p, D_089BE170);
                if (end) {
                    const char *q;
                    switch (g_Save.chosenServantId) {
                    case 0x11:
                        q = p + 5;
                        break;
                    case 0x12:
                        q = strstr(p, D_089BE174) + 2;
                        break;
                    case 0x13:
                        q = strstr(p, D_089BE174) + 2;
                        q = strstr(q, D_089BE174) + 2;
                        break;
                    default:
                        q = strstr(p, D_089BE174) + 2;
                        q = strstr(q, D_089BE174) + 2;
                        q = strstr(q, D_089BE174) + 2;
                        break;
                    }
                    for (;;) {
                        if (SJIS(*q)) {
                            n++;
                            q++;
                        } else if (*q == ']')
                            break;
                        count++;
                        n++;
                        q++;
                        GROW(cw);
                        WAIT(ca);
                    }
                    {
                        int skipped = end + 2 - p;
                        p += skipped;
                    }
                } else {
                    p += 2;
                }
            } else if (p[1] == 'S' && p[2] == 'V' && p[3] == 'T') {
                const char *name = CharaId_GetClassName(g_Save.chosenServantId);
                if (name) {
                    int amount = strlen(name);
                    count += amount;
                    n += amount;
                    p += 4;
                    GROW(amount * cw);
                    WAIT(amount * ca);
                    continue;
                }
            } else if (p[1] == 'S' && p[2] == 'P') {
                count++;
                p += 5;
                n += 5;
                GROW(cw);
                WAIT(ca);
                continue;
            } else if (p[1] == 'S' && p[2] == 'K') {
                char num[4];
                const char *name;
                num[0] = p[3];
                num[1] = p[4];
                num[2] = p[5];
                num[3] = 0;
                name = ChaData_Text0(atoi(num));
                if (name) {
                    int amount = strlen(name);
                    count += amount;
                    n += amount;
                    p += 6;
                    GROW(amount * cw);
                    WAIT(amount * ca);
                    continue;
                }
            } else if (p[1] == 'S') {
                switch (p[2]) {
                case '1':
                    cw = (int)(w * 0.25f);
                    SKIP(3);
                    continue;
                case '2':
                    cw = (int)(w * 0.5f);
                    SKIP(3);
                    continue;
                case '3':
                    cw = (int)(w * 0.75f);
                    SKIP(3);
                    continue;
                case '4':
                    cw = w;
                    SKIP(3);
                    continue;
                case '5':
                    cw = (int)(w * 1.25f);
                    SKIP(3);
                    continue;
                case '6':
                    cw = (int)(w * 1.5f);
                    SKIP(3);
                    continue;
                case '7':
                    cw = (int)(w * 2.0f);
                    SKIP(3);
                    continue;
                }
            } else if (p[1] == 'T' && p[2] == 'V' && p[3] == 'A' && p[4] == 'L') {
                char num[32];
                int amount;
                num[0] = p[5];
                num[1] = p[6];
                num[2] = 0;
                sprintf(num, D_089BE178, g_TextNumberVars[atoi(num)]);
                amount = strlen(num);
                n += amount;
                count += amount;
                p += 7;
                GROW(amount * cw);
                WAIT(amount * ca);
                continue;
            } else if (p[1] == 'T' && p[2] == 'I' && p[3] == 'T' && p[4] == 'M') {
                char num[4];
                int kind;
                const char *name;
                num[0] = p[5];
                num[1] = p[6];
                num[2] = 0;
                kind = g_TextNumberVars[atoi(num)];
                num[0] = p[7];
                num[1] = p[8];
                num[2] = 0;
                name = ItemParam_FindData(kind, g_TextNumberVars[atoi(num)]);
                if (name) {
                    int amount = strlen(name);
                    GROW(amount * cw);
                    count += amount;
                    n += amount;
                    col += amount;
                    WAIT(amount * ca);
                    GROW(amount * cw);
                }
                p += 9;
                continue;
            } else if (p[1] == 'T' && p[2] == 'R' && p[3] == 'G') {
                p += 5;
                n += 5;
                count++;
                GROW(cw);
                WAIT(ca);
                continue;
            } else if (p[1] == 'T') {
                switch (p[2]) {
                case '1':
                    ca = (int)(adv * 5.0f);
                    SKIP(3);
                    continue;
                case '2':
                    ca = (int)(adv * 1.5f);
                    SKIP(3);
                    continue;
                case '3':
                    ca = (int)(adv * 1.25f);
                    SKIP(3);
                    continue;
                case '4':
                    ca = adv;
                    SKIP(3);
                    continue;
                case '5':
                    ca = (int)(adv * 0.75f);
                    SKIP(3);
                    continue;
                case '6':
                    ca = (int)(adv * 0.5f);
                    SKIP(3);
                    continue;
                case '7':
                    ca = (int)(adv * 0.25f);
                    SKIP(3);
                    continue;
                }
            } else if (p[1] == 'I' && p[2] == 'T' && p[3] == 'E' && p[4] == 'M') {
                char num[4];
                int kind;
                const char *name;
                num[0] = p[5];
                num[1] = p[6];
                num[2] = p[7];
                num[3] = 0;
                kind = atoi(num);
                num[0] = p[8];
                num[1] = 0;
                name = ItemParam_FindData(kind, atoi(num));
                if (name) {
                    int amount = strlen(name);
                    GROW(amount * cw);
                    count += amount;
                    n += amount;
                    col += amount;
                    WAIT(amount * ca);
                }
                p += 9;
                continue;
            } else if (p[1] == 'F' && p[2] == 'A' && p[3] == 'M' && p[4] == 'I' && p[5] == 'L' && p[6] == 'Y') {
                int amount = strlen(g_Save.familyName);
                count += amount >> 1;
                n += amount;
                p += 7;
                GROW(cw * (amount >> 1));
                WAIT(ca * (amount >> 1));
                continue;
            } else if (p[1] == 'G') {
                if (p[2] == 'I' && p[3] == 'V' && p[4] == 'E' && p[5] == 'N') {
                    int amount = strlen(g_Save.givenName);
                    count += amount >> 1;
                    n += amount;
                    p += 6;
                    GROW(cw * (amount >> 1));
                    WAIT(ca * (amount >> 1));
                    continue;
                }
            } else if (p[1] == 'N') {
                if (p[2] == 'I' && p[3] == 'C' && p[4] == 'K') {
                    int amount = strlen(g_Save.nickName);
                    count += amount >> 1;
                    n += amount;
                    p += 5;
                    GROW(cw * (amount >> 1));
                    WAIT(ca * (amount >> 1));
                    continue;
                }
            } else if (p[1] == 'V' && p[2] == 'A' && p[3] == 'L') {
                char num[32];
                int amount;
                num[0] = p[4];
                num[1] = p[5];
                num[2] = p[6];
                num[3] = 0;
                sprintf(num, D_089BE178, VARS[atoi(num)]);
                amount = strlen(num);
                n += amount;
                count += amount;
                p += 7;
                GROW(amount * cw);
                WAIT(amount * ca);
                continue;
            } else if (p[1] == 'F' && p[2] == 'L' && p[3] == 'G') {
                char num[32];
                num[0] = p[4];
                num[1] = p[5];
                num[2] = p[6];
                num[3] = p[7];
                num[4] = 0;
                sprintf(num, D_089BE178, Flag_Get(atoi(num)));
                n += strlen(num);
                p += 8;
                GROW(cw);
                WAIT(ca);
                continue;
            } else if (p[1] == '[') {
                const char *end = strstr(p, D_089BE170);
                if (end) {
                    const char *q;
                    if (g_Save.playerProfile == 0)
                        q = p + 2;
                    else
                        q = strstr(p, D_089BE174) + 2;
                    for (;;) {
                        if (SJIS(*q)) {
                            n++;
                            q++;
                        } else if (*q == ']')
                            break;
                        count++;
                        n++;
                        q++;
                        GROW(cw);
                        WAIT(ca);
                    }
                    {
                        int skipped = end + 2 - p;
                        p += skipped;
                    }
                    continue;
                }
                p += 2;
                continue;
            }
            n++;
            if (skip) {
                p++;
                continue;
            }
            GROW(10);
            count++;
            col++;
            WAIT(ca);
            break;
        case '\n':
        case '\r':
            n++;
            if (line == maxLine) {
                if (lines)
                    *lines = line;
                if (length)
                    *length = n;
                return count;
            }
            if (maxLine != -1)
                count = 0;
            col = 0;
            if (width)
                *width = 0;
            line++;
            if (p[1] == 0xD) {
                n++;
                p++;
            }
            break;
        case ' ':
            n++;
            if (skip) {
                p++;
                continue;
            }
            GROW(space);
            count++;
            col++;
            WAIT(ca);
            break;
        default:
            n++;
            if (skip) {
                p++;
                continue;
            }
            GROW(space);
            count++;
            col++;
            WAIT(ca);
            break;
        }
        p++;
    }
    line++;
    if (lines)
        *lines = line;
    if (length)
        *length = n;
    return count;
}
#ifdef __cplusplus
}
#endif
