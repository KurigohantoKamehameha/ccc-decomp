import runpy
M = runpy.run_path('work/b50.py')['M']; X = 'extern "C" '
H = M + X + 'char D_08B64380[];\n' + X + 'void func_0890E8CC(void*, unsigned char, unsigned char);\n'
CANDS = {'func_089142A8': [H + X + v for v in [
  'void func_089142A8(W* w){ w->b314 = 0; func_0890E8CC(D_08B64380, 1, w->b314); }',
  'void func_089142A8(W* w){ unsigned char z = 0; w->b314 = z; func_0890E8CC(D_08B64380, 1, z); }',
  'void func_089142A8(W* w){ w->b314 = 0; func_0890E8CC(D_08B64380, 1, (unsigned char)0); }',
  'void func_089142A8(W* w){ unsigned char on = 0; w->b314 = 0; func_0890E8CC(D_08B64380, !on, on); }']]}
