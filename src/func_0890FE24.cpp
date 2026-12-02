/* 0x0890FE24 — matches SNC 1.2.7503.0 -O2 CPP. Hand draft tuned by decomp-permuter. */
extern "C" {

typedef struct V V;
struct V
{
  float x;
  float y;
  float z;
};
extern struct V D_08B6C478;
extern char D_08A29A60[1];
extern void func_08987F38(void *);
extern void func_0890FE24(void)
{
  float new_var;
  new_var = -1.0f;
  D_08B6C478.x = 0.0f;
  D_08B6C478.y = 0.0f;
  D_08B6C478.z = new_var;
  func_08987F38(D_08A29A60);
}

}

