#include "game/save.h"
#ifdef __cplusplus
extern "C" {
#endif
extern char D_089BE170[4];
extern char D_089BE174[4];
extern char D_089BE178[4];
extern int g_TextNumberVars[256];
char *GfxCmd_New(int);
void Text_CopyBytes(char *, const char *, int);
char *strstr(const char *, const char *);
int strlen(const char *);
int atoi(const char *);
int sprintf(char *, const char *, ...);
char *CharaId_GetClassName(int);
char *ChaData_Text0(int);
char *ItemParam_FindData(int, int);
int Item_HasRoundItem(int);
int Flag_Get(int);
#define VARS ((int *)0x08B2924C)
#define SJIS(c)                                                                                                        \
    (((unsigned char)(c) >= 0x81 && (unsigned char)(c) < 0xA0) ||                                                      \
        ((unsigned char)(c) >= 0xE0 && (unsigned char)(c) < 0xFD))

typedef struct SkillTag {
    char mark[3];
    char id[3];
} SkillTag;

typedef struct ValueTag {
    char mark[5];
    char id[2];
} ValueTag;

typedef struct ItemVarTag {
    char mark[5];
    char kind[2];
    char id[2];
} ItemVarTag;

typedef struct ItemTag {
    char mark[5];
    char kind[3];
    char id;
} ItemTag;

typedef struct ServantTag {
    char mark[4];
} ServantTag;

typedef struct NickTag {
    char mark[5];
} NickTag;

typedef struct FamilyTag {
    char mark[7];
} FamilyTag;

typedef struct GivenTag {
    char mark[6];
} GivenTag;

typedef struct VarTag {
    char mark[4];
    char id[3];
} VarTag;

typedef struct FlagTag {
    char mark[4];
    char id[4];
} FlagTag;

#define SKIP(T) p = (const char *)((const T *)p + 1)
#define COPY(n)                                                                                                        \
    Text_CopyBytes(dst, p, n);                                                                                         \
    p += n;                                                                                                            \
    dst += n
#define PUT(s)                                                                                                         \
    {                                                                                                                  \
        int len = strlen(s);                                                                                           \
        int i;                                                                                                         \
        for (i = 0; i < len; i++) {                                                                                    \
            *dst = (s)[i];                                                                                             \
            dst++;                                                                                                     \
        }                                                                                                              \
    }

char *Text_Expand(const char *src, char *out, int size)
{
    char *start = out;
    char *dst;
    int skip = 0;
    const char *p = src;
    if (!out)
        start = GfxCmd_New(size);
    dst = start;
    while (*p) {
        char c = *p;
        if (SJIS(c)) {
            if (skip) {
                COPY(2);
                continue;
            }
            COPY(2);
            continue;
        }
        switch (c) {
        case '#':
            if (p[1] == 'C') {
                if (p[2] == 'D' && p[3] == 'E' && p[4] == 'F') {
                    COPY(5);
                    continue;
                }
                COPY(11);
                continue;
            }
            if (p[1] == 'R') {
                if (p[2] == 'E' && p[3] == 'N' && p[4] == 'D') {
                    COPY(5);
                    continue;
                }
                if (p[2] == 'U' && p[3] == 'B') {
                    if (p[4] == 'E') {
                        skip = 0;
                        COPY(5);
                        continue;
                    }
                    if (p[4] == 'S') {
                        skip = 1;
                        COPY(5);
                        continue;
                    }
                }
                COPY(11);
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
                            *dst = *q;
                            q++;
                            dst++;
                        } else if (*q == ']')
                            break;
                        *dst = *q;
                        q++;
                        dst++;
                    }
                    {
                        int n = end + 2 - p;
                        p += n;
                    }
                } else {
                    p += 2;
                }
            } else if (p[1] == 'S' && p[2] == 'V' && p[3] == 'T') {
                const char *name = CharaId_GetClassName(g_Save.chosenServantId);
                if (name) {
                    PUT(name);
                    SKIP(ServantTag);
                    continue;
                }
            } else if (p[1] == 'S' && p[2] == 'K') {
                char num[4];
                const char *name;
                num[0] = p[3];
                num[1] = p[4];
                num[2] = p[5];
                num[3] = 0;
                name = ChaData_Text0(atoi(num));
                if (name) {
                    PUT(name);
                    SKIP(SkillTag);
                    continue;
                }
            } else if (p[1] == 'S') {
                COPY(3);
            } else if (p[1] == 'T' && p[2] == 'V' && p[3] == 'A' && p[4] == 'L') {
                char num[32];
                num[0] = p[5];
                num[1] = p[6];
                num[2] = 0;
                sprintf(num, D_089BE178, g_TextNumberVars[atoi(num)]);
                PUT(num);
                SKIP(ValueTag);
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
                if (name)
                    PUT(name);
                SKIP(ItemVarTag);
                continue;
            } else if (p[1] == 'T' && p[2] == 'R' && p[3] == 'G') {
                char num[4];
                char ch = p[4];
                num[1] = 0;
                num[0] = ch;
                ch = '#';
                *dst = ch;
                dst++;
                *dst = 'S';
                dst++;
                *dst = 'P';
                dst++;
                *dst = '2';
                p += 5;
                dst++;
                if (Item_HasRoundItem(atoi(num))) {
                    *dst = '3';
                    dst++;
                } else {
                    *dst = '4';
                    dst++;
                }
                continue;
            } else if (p[1] == 'T') {
                COPY(3);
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
                if (name)
                    PUT(name);
                SKIP(ItemTag);
                continue;
            } else if (p[1] == 'F' && p[2] == 'A' && p[3] == 'M' && p[4] == 'I' && p[5] == 'L' && p[6] == 'Y') {
                PUT(g_Save.familyName);
                SKIP(FamilyTag);
                continue;
            } else if (p[1] == 'G') {
                if (p[2] == 'I' && p[3] == 'V' && p[4] == 'E' && p[5] == 'N') {
                    PUT(g_Save.givenName);
                    SKIP(GivenTag);
                    continue;
                }
            } else if (p[1] == 'N') {
                if (p[2] == 'I' && p[3] == 'C' && p[4] == 'K') {
                    PUT(g_Save.nickName);
                    SKIP(NickTag);
                    continue;
                }
            } else if (p[1] == 'V' && p[2] == 'A' && p[3] == 'L') {
                char num[32];
                num[0] = p[4];
                num[1] = p[5];
                num[2] = p[6];
                num[3] = 0;
                sprintf(num, D_089BE178, VARS[atoi(num)]);
                PUT(num);
                SKIP(VarTag);
                continue;
            } else if (p[1] == 'F' && p[2] == 'L' && p[3] == 'G') {
                char num[32];
                num[0] = p[4];
                num[1] = p[5];
                num[2] = p[6];
                num[3] = p[7];
                num[4] = 0;
                sprintf(num, D_089BE178, Flag_Get(atoi(num)));
                PUT(num);
                SKIP(FlagTag);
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
                            *dst = *q;
                            q++;
                            dst++;
                        } else if (*q == ']')
                            break;
                        *dst = *q;
                        q++;
                        dst++;
                    }
                    {
                        int n = end + 2 - p;
                        p += n;
                    }
                } else {
                    p += 2;
                }
            } else if (p[1] == 'S' && p[2] == 'P') {
                COPY(5);
                continue;
            }
            break;
        case '\n':
        case '\r':
            break;
        case ' ':
            if (skip) {
                COPY(1);
                continue;
            }
            break;
        default:
            if (skip) {
                COPY(1);
                continue;
            }
            break;
        }
        COPY(1);
    }
    *dst = 0;
    return start;
}
#ifdef __cplusplus
}
#endif
