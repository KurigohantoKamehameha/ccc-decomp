struct Log {
    char pad[0x170];
    char text[32][129];
    char pad2[0x1190 - 0x170 - 32 * 129];
    int f1190[32];
    int f1210[32];
    int f1290[32];
    int f1310[32];
    int head;
    int f1394;
    int count;
};
char *strcpy(char *, const char *);
void DungeonLog_Push(struct Log *o, int p1, const char *p2, int z3, int a4, int p5) {
    int idx = o->head;
    o->f1190[idx] = p1;
    o->f1210[idx] = p5;
    strcpy(o->text[idx], p2);
    idx = o->head;
    o->f1310[idx] = z3;
    o->f1290[idx] = ((a4 & z3) == -1) ? 0x5A : a4;
    { int next = idx + 1; o->count++; o->head = next & 0x1F; }
}
