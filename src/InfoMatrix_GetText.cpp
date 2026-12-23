struct Cur { int id; int Id() const { const Cur *t = this; return t->id; } };
struct S { char p[0x1224]; Cur cur; char q[0xF8]; char rules[0x5EC]; char *f190C[8]; };
extern "C" bool InfoMatrix_CheckRule(void *, int, int);
extern "C" char *InfoMatrix_GetText(S *s, int i, int n, int m)
{
    switch (n) {
    case 1:
        char **p = s->f190C;
        if (!p)
            return 0;
        if (m == 0) {
            int id = s->cur.Id();
            bool a = InfoMatrix_CheckRule(s->rules, 6, id);
            bool b = InfoMatrix_CheckRule(s->rules, 7, id);
            if (a)
                return p[i] + 0x6004;
            else if (b)
                return p[i] + 0x7804;
        }
        if (m == 1)
            return p[i] + 0x4;
        if (m == 2)
            return p[i] + 0x3004;
        return 0;
    case 2:
        {
            char **p = s->f190C;
            if (!p)
                return 0;
            int id = s->cur.Id();
            if (m == 0) {
                bool a = InfoMatrix_CheckRule(s->rules, 21, id);
                bool b = InfoMatrix_CheckRule(s->rules, 22, id);
                if (a)
                    return p[i] + 0x9004;
                else if (b)
                    return p[i] + 0xA804;
            }
            if (m == 1) {
                bool a = InfoMatrix_CheckRule(s->rules, 23, id);
                bool b = InfoMatrix_CheckRule(s->rules, 24, id);
                if (a)
                    return p[i] + 0xC004;
                else if (b)
                    return p[i] + 0xD804;
            }
            if (m == 2) {
                bool a = InfoMatrix_CheckRule(s->rules, 25, id);
                bool b = InfoMatrix_CheckRule(s->rules, 26, id);
                if (a)
                    return p[i] + 0xF004;
                else if (b)
                    return p[i] + 0x10804;
            }
            return 0;
        }
    case 3:
        {
            char **p = s->f190C;
            if (!p)
                return 0;
            int id = s->cur.Id();
            if (m == 0) {
                bool a = InfoMatrix_CheckRule(s->rules, 12, id);
                bool b = InfoMatrix_CheckRule(s->rules, 13, id);
                if (a)
                    return p[i] + 0x12004;
                else if (b)
                    return p[i] + 0x13804;
            }
            if (m == 1) {
                bool a = InfoMatrix_CheckRule(s->rules, 14, id);
                bool b = InfoMatrix_CheckRule(s->rules, 15, id);
                if (a)
                    return p[i] + 0x15004;
                else if (b)
                    return p[i] + 0x16804;
            }
            return 0;
        }
    }
    return 0;
}
