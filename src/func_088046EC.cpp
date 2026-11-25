/* 0x088046EC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Returns the id-th entry of a table of 228-byte records, or NULL.
 * func_08804744 is the same lookup over a table of 0x38-byte records (D_08AF5E10). */
typedef struct Entry228 { char data[228]; } Entry228;
typedef struct Table228 { int count; Entry228 *items; } Table228;
extern "C" Table228 *D_08AF5E0C;

extern "C" Entry228 *func_088046EC(unsigned int id)
{
    unsigned int n = 0;
    int i;
    for (i = 0; i < D_08AF5E0C->count; i++) {
        if (n == id)
            return &D_08AF5E0C->items[i];
        n++;
    }
    return 0;
}
