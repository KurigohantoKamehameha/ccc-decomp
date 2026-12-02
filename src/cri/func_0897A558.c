struct N { struct N* next; };
void func_0897A558(struct N** head, struct N* n){ n->next = *head; *head = n; }
