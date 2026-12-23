typedef struct {char pad[0x50],a[0x60],b[0x60],seq[0x18];unsigned int step;} State;
extern char D_089BAB10[1];
extern int D_089BAB38[3],D_089BAB44[3],D_089BAB50[3];
extern int Layout_IsMotionStop(void *);
extern void StaffRoll_SetState(void *,char *,void *),Layout_PlayMotion(void *,int,int,void *),func_088B6A88(void *,int);
void func_088AF928(State *s)
{
    unsigned int step;
    void *a = s->a;
    int ready = Layout_IsMotionStop(a);
    void *b = s->b;
    if (ready && Layout_IsMotionStop(b)) {
        step = ++s->step;
        if (step >= 3)
            StaffRoll_SetState(s->seq, D_089BAB10, 0);
        else {
            Layout_PlayMotion(a, D_089BAB38[step], 1, 0);
            Layout_PlayMotion(b, s->step[D_089BAB44], 1, 0);
            func_088B6A88(a, D_089BAB50[s->step]);
            func_088B6A88(b, D_089BAB50[s->step]);
        }
    }
}
