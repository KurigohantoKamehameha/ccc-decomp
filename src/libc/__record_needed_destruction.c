struct Needed { struct Needed *next; void *object; void *function; };
extern struct Needed *D_08AF2A88;
extern void __already_marked_for_destruction(void);

void __record_needed_destruction(struct Needed *entry)
{
    if (entry->next != 0 || entry == D_08AF2A88)
        __already_marked_for_destruction();
    entry->next = D_08AF2A88;
    D_08AF2A88 = entry;
}
