typedef struct Rules Rules;

extern Rules *func_0887C2E0(int id);
extern int InfoMatPop_GetIndex(int id);
extern int func_0887BDEC(Rules *rules, int kind, int key);

int func_0887C304(int id)
{
    if (id == 0x1D) {
        id = 0x1C;
    }
    Rules *rules = func_0887C2E0(id);
    if (!rules) {
        return 0;
    }

    Rules *volatile saved = rules;
    int key = InfoMatPop_GetIndex(id);
    int priority = func_0887BDEC(saved, 4, key);
    Rules *next = saved;
    if (priority) {
        return 2;
    }
    if (func_0887BDEC(next, 5, key)) {
        return 1;
    }
    return 0;
}
