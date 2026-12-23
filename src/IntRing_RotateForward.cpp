struct Ring {
    int *data;
    unsigned int size;
    int idx;
};
extern "C" int abs(int);
extern "C" void IntRing_RotateForward(Ring *a0) {
    if (!a0->data) {
        return;
    }
    int first = a0->data[0];
    for (unsigned int i = 0; i < a0->size - 1; i++) {
        int *p = &a0->data[i];
        p[0] = p[1];
    }
    a0->data[a0->size - 1] = first;
    a0->idx++;
    if (a0->idx < 0) { int r = abs(a0->idx) % a0->size; a0->idx = -r; } else { a0->idx = a0->idx % a0->size; }
}
