extern "C" {

typedef struct P
{
  int a;
  int b;
} P;
typedef struct F
{
  float x;
  float y;
} F;
extern P D_08B64F88;
extern char D_08A28904[1];
extern F D_08B64F60;
extern F D_08A28870;
void func_08987F38(void *);
void func_08878528(void)
{
  F new_var2;
  float new_var;
  D_08B64F88.a = 0;
  D_08B64F88.b = 0;
  func_08987F38(D_08A28904);
  new_var2 = D_08B64F60;
  new_var = new_var2.x;
  D_08A28870.x = new_var;
  D_08A28870.y = new_var2.y;
}

}
