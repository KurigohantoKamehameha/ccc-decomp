struct Timer
{
  char pad00[0x94];
  int interval;
  unsigned last;
  int over;
  unsigned skipped;
};
extern unsigned func_0898618C(void);
extern int func_089861BC(unsigned, unsigned);
extern void func_08985F94(int);
void func_08985C48(struct Timer *timer)
{
  unsigned start;
  int wait;
  int slept;
  start = func_0898618C();
  wait = timer->interval - func_089861BC(timer->last, start);
  wait -= timer->over;
  if (wait <= 0) {
    if (timer->skipped < 5) {
      timer->skipped++;
      wait = 0;
      goto sleep;
    }
    wait = timer->interval;
  }
  timer->skipped = 0;
  wait = wait > 1000 ? 1000 : wait;
sleep:
  func_08985F94(wait);
  timer->last = func_0898618C();
  slept = func_089861BC(start, timer->last);
  if (slept > wait)
    timer->over = slept - wait;
  else
    timer->over = 0;
}
