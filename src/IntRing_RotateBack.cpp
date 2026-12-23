struct Ring {
    int *data;
    unsigned int size;
    int idx;
};
extern "C" int abs(int);
extern "C" void IntRing_RotateBack(Ring *a0) {
    if (!a0->data) {
        return;
    }
    int n = a0->size - 1;
    int last = a0->data[n];
    for (int i = n; i > 0; i--) {
        a0->data[i] = a0->data[i - 1];
    }
    a0->data[0] = last;
    a0->idx--;
    if (a0->idx < 0) { int r = abs(a0->idx) % a0->size; a0->idx = -r; } else { a0->idx = a0->idx % a0->size; }
}
