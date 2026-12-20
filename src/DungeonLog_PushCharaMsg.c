typedef struct Log {
    char p0[0x164];
    char chunk[0x15F0 - 0x164];
    char msg[32][0x81];
    int ids[32];
    int f2690;
    int head;
    int f2698;
    int count;
} Log;
extern char D_089BBD50[];
char *ChaData_Text0(int);
const char *Chunk_Find(void *, int);
int sprintf(char *, const char *, ...);
int func_08825BF4(int);
void DungeonLog_PushCharaMsg(Log *l, int id)
{
    sprintf(l->msg[l->head], D_089BBD50, ChaData_Text0(id), Chunk_Find(l->chunk, 0));
    l->ids[l->head] = func_08825BF4(id);
    l->head++;
    l->count++;
    l->head &= 0x1F;
}
