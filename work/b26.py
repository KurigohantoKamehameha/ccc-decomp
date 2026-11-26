import runpy
B = runpy.run_path('work/b25.py'); SK = B['SK']; X = B['X']
CANDS = {
 'func_088FCAD0': [SK + X + v for v in [
   'int func_088FCAD0(O* o, int id){ if (id >= 0) { Skel* s = o->f4; if (s) { Bone* b = s->b; int n = s->n; int i; for (i = 0; i < n; i++, b++) { if (b->id == id) return i; } } return -1; } return -1; }',
   'int func_088FCAD0(O* o, int id){ Skel* s; Bone* b; int n; int i; if (id < 0) return -1; s = o->f4; if (s) { b = s->b; n = s->n; for (i = 0; i < n; i++, b++) { if (b->id == id) return i; } } return -1; }',
   'int func_088FCAD0(O* o, int id){ Skel* s; Bone* b; int n; int i; if (id < 0) return -1; if ((s = o->f4) == 0) return -1; b = s->b; n = s->n; for (i = 0; i < n; i++, b++) { if (b->id == id) break; } if (i < n) return i; return -1; }',
   'int func_088FCAD0(O* o, int id){ Skel* s; Bone* b; int n; int i; if (id < 0) goto fail; s = o->f4; if (!s) goto none; b = s->b; n = s->n; for (i = 0; i < n; i++, b++) { if (b->id == id) return i; } none: return -1; fail: return -1; }']],
 'func_088FD0A0': [SK + X + v for v in [
   'int func_088FD0A0(O* o, int id){ Skel* s = o->f4; Bone* b; int n; int i; if (!s) return -1; b = s->b; n = s->n; i = 0; if (i < n) { do { if (b->id == id) return i; i++; b++; } while (i < n); } return -1; }',
   'int func_088FD0A0(O* o, int id){ Skel* s = o->f4; Bone* b; int n; int i; if (!s) return -1; b = s->b; n = s->n; for (i = 0; i < n; i++, b++) { short k = b->id; if (k == id) return i; } return -1; }',
   'int func_088FD0A0(O* o, int id){ Skel* s = o->f4; if (s) { Bone* b = s->b; int n = s->n; int i; for (i = 0; i < n; i++, b++) { if (b->id == id) return i; } return -1; } return -1; }',
   'int func_088FD0A0(O* o, int id){ Skel* s = o->f4; Bone* b; int n; int i; if (s) { b = s->b; n = s->n; for (i = 0; i < n; i++, b++) { if (b->id == id) return i; } } return -1; }',
   'int func_088FD0A0(O* o, int id){ Skel* s = o->f4; Bone* b; int n; int i = 0; if (!s) return -1; b = s->b; n = s->n; while (i < n) { if (b->id == id) return i; i++; b++; } return -1; }']],
}
