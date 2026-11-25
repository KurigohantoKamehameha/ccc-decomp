/* 0x088E7448 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Appends a 2D draw command to the tail of its layer/priority list (negative priority goes through a remap into the second table). */
struct Cmd { int type; Cmd* next; int f8; };
struct Lay { int a; Cmd** tails; };
extern "C" Lay* D_08B69ADC;
extern "C" Lay* D_08B69AD8;
extern "C" int func_0898C678(int);
extern "C" int func_088E7448(Cmd* c, int layer, int pri){ if (pri < 0) { int i = func_0898C678(pri); D_08B69ADC[layer].tails[i]->next = c; c->next = 0; D_08B69ADC[layer].tails[i] = c; } else { D_08B69AD8[layer].tails[pri]->next = c; c->next = 0; D_08B69AD8[layer].tails[pri] = c; } return 1; }
