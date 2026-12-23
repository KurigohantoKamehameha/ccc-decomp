typedef struct {int a,b;unsigned char c,d;} Request;
typedef struct {
    char pad[0x1D0], layout[0x12C], seq[0x10];
    int mode,a,b; unsigned char other,flag;
} State;
extern int Layout_IsMotionStop(void *),func_088BB204(int);
extern void func_089A2B90(void *,Request *),func_089A2B88(void *,int);
void func_088983A4(State *s)
{
    switch (s->mode) {
    case 0:
        if (Layout_IsMotionStop(s->layout)) {
            Request r;
            r.a = s->a;
            r.d = s->flag;
            r.c = 1;
            r.b = 10;
            void *seq = s->seq;
            func_089A2B90(seq, &r);
            func_089A2B88(seq, 1);
        }
        break;
    case 1:
        if (func_088BB204(-1)) {
            Request r;
            r.a = s->a;
            r.b = s->b;
            r.d = s->flag;
            Request *rPtr = &r;
            void *seq = 0;
            r.c = 1;
            seq = s->seq;
            func_089A2B90(seq, rPtr);
            func_089A2B88(seq, 3);
        }
        break;
    }
}
