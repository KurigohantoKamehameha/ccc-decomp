extern "C" {
typedef struct Rules Rules;

extern Rules *InfoMatrix_GetRulesById(int id);
extern int InfoMatPop_GetIndex(int id);
extern int InfoMatrix_CheckRule(Rules *rules, int kind, int key);

int InfoMatrix_GetIconState(int id)
{
    if (id == 0x1D) {
        id = 0x1C;
    }
    Rules *rules = InfoMatrix_GetRulesById(id);
    if (!rules) {
        return 0;
    }

    Rules *volatile saved = rules;
    int key = InfoMatPop_GetIndex(id);
    int priority = InfoMatrix_CheckRule(saved, 4, key);
    Rules *next = saved;
    if (priority) {
        return 2;
    }
    if (InfoMatrix_CheckRule(next, 5, key)) {
        return 1;
    }
    return 0;
}
}
