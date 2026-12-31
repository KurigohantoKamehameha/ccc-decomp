#include "game/ref.h"

struct N { REF(struct N) next; };
void func_0897A558(REF(struct N) *head, struct N* n){ n->next = *head; *head = n; }
