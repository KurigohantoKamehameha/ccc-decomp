X = 'extern "C" '
G = X + 'int D_08A2974C;\n' + X + 'int D_08A29750;\n'
CANDS = {'func_088E2C74': [G + X + v for v in [
 'void func_088E2C74(void){ int n = D_08A2974C; int t = 0; if (n - 2 != 0) t = D_08A29750 + n - 2; D_08A29750 = t; D_08A2974C = 0; }',
 'void func_088E2C74(void){ int n = D_08A2974C; int t = 0; if (n != 2) t = n + D_08A29750 - 2; D_08A29750 = t; D_08A2974C = 0; }',
 'void func_088E2C74(void){ int n = D_08A2974C; D_08A29750 = (n != 2) ? n + D_08A29750 - 2 : 0; D_08A2974C = 0; }',
 'void func_088E2C74(void){ int n = D_08A2974C - 2; int t = 0; if (n) t = D_08A2974C + D_08A29750 - 2; D_08A29750 = t; D_08A2974C = 0; }',
 'void func_088E2C74(void){ int t = 0; if (D_08A2974C - 2) t = D_08A2974C + D_08A29750 - 2; D_08A29750 = t; D_08A2974C = 0; }']]}
