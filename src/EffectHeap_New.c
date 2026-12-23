typedef struct Arena { struct Arena *next; unsigned int size; unsigned int magic; int pad; } Arena;
extern Arena *D_08A2A3B0;
void *EffectHeap_New(unsigned int n)
{
    unsigned int size = (n + 31) & ~15;
    void *r = 0;
    int wrapped = 0;
    Arena *head = D_08A2A3B0;
    Arena *prev = head;
    Arena *p = prev->next;
    for (;;) {
        if (p->size >= size) {
            if (p->size == size) {
                prev->next = p->next;
            } else {
                p->size -= size;
                p = (Arena *)((char *)p + p->size);
                p->size = size;
            }
            r = p + 1;
            D_08A2A3B0 = prev;
            p->magic = 0xABABABAB;
            break;
        }
        if (p == p->next)
            break;
        if (head->next == p) {
            if (wrapped)
                break;
            wrapped = 1;
        }
        prev = p;
        p = p->next;
    }
    return r;
}
