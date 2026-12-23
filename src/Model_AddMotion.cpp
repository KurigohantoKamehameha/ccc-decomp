extern "C" {

struct PtrSet { char pad0[0x88]; int count; void *items[32]; };
void Model_AddMotion(PtrSet *s, void *p)
{
    if (p) {
        for (int i = 0; i < s->count; i++) {
            if (s->items[i] == p) return;
        }
        for (int i = 0; i < 32; i++) {
            if (s->items[i]) continue;
            s->items[i] = p;
            s->count++;
            break;
        }
    }
}

}
