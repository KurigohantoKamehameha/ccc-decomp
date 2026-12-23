typedef struct Arena { struct Arena *next; unsigned int size; unsigned int magic; int pad; } Arena;
extern Arena *g_EffectHeap;
void EffectHeap_Free(void *ap)
{
    Arena *bp;
    Arena *p;
    if (ap == 0)
        return;
    bp = (Arena *)ap - 1;
    if (bp->magic != 0xABABABAB)
        return;
    for (p = g_EffectHeap; !(bp > p && bp < p->next); p = p->next)
        if (p >= p->next && (bp > p || bp < p->next))
            break;
    if ((Arena *)((char *)bp + bp->size) == p->next) {
        bp->size += p->next->size;
        bp->next = p->next->next;
        bp->magic = 0xBCBCBCBC;
        if (p == p->next) {
            bp->next = bp;
            g_EffectHeap = bp;
            return;
        }
    } else {
        bp->next = p->next;
        bp->magic = 0xBCBCBCBC;
    }
    if ((Arena *)((char *)p + p->size) == bp) {
        p->size += bp->size;
        p->next = bp->next;
    } else {
        p->next = bp;
    }
    g_EffectHeap = p;
}
