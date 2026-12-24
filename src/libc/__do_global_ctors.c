typedef void (*Constructor)(void);
typedef struct {
    Constructor run;
    int priority;
} ConstructorEntry;

extern ConstructorEntry D_089A6FD8[];

void __do_global_ctors(void)
{
    int last;
    int count = 0;
    ConstructorEntry *entry;
    int hasPriority = 0;
    int j;
    int remaining;
    int i;
    ConstructorEntry *table = D_089A6FD8;

    for (entry = table; entry->run; entry++, count++) {
        if (entry->priority == 0)
            entry->priority = 0x10000;
        else
            hasPriority = 1;
    }
    if (hasPriority == 1) {
        for (remaining = count; last = remaining - 1, remaining = last, remaining >= 0;) {
            for (j = 0; j < last; j++) {
                ConstructorEntry swap;
                if (table[j].priority > table[j + 1].priority) {
                    swap = table[j];
                    table[j] = table[j + 1];
                    table[j + 1] = swap;
                }
            }
        }
    }
    for (i = 0; table[i].run; i++)
        table[i].run();
}
