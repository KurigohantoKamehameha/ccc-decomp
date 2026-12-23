struct Mat { int m[16]; };
struct Item { char p[0x40]; Mat m; char q[0x1C0]; void Set(Mat v) { m = v; } void SetR(const Mat &v) { m = v; } void SetC(Mat v) { Mat t = v; m = t; } };
struct List { Item *items; char p[0x490]; int count; Item *At(int i) { return &items[i]; } };
struct S { List *list; };
extern "C" void BattleProp_SetMatrix(S *s, Mat src)
{
    if (s->list)
        for (int i = 0; i < s->list->count; i++) {
            Item *it = s->list->At(i);
            if (it)
                it->m = src;
        }
}
