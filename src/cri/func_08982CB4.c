#include "game/ref.h"
#include "game/addr.h"

struct Node { REF(char) name; int next, value; };
int func_08982978(void *a, struct Node *n, int i); int func_08982C4C(const char *path, int *pos, int *len); int func_08980C78(const char *a, int alen, const char *b, int blen); unsigned strlen(const char *);
int func_08982CB4(void *table, struct Node *node, const char *path)
{
    int pos = 0, len = 0, index, r = 0; unsigned total; const char *part;
    r = 0; if (path == 0 || path[0] == 0) goto end;
    total = strlen(path);
    func_08982978(table, node, 0);
    index = -node->value;
    while (func_08982C4C(path, &pos, &len) == 1) {
        part = path + pos;
        if (index <= 0) return -1; for (;;) { func_08982978(table, node, index); if (func_08980C78(node->name, strlen(node->name), part, len) == 0) break; index = node->next; if (index <= 0) return -1; }
        if (node->value >= 0 || pos + len >= total) return index;
        pos = pos + len;
        index = -node->value;
    }
    r = -1; end: return r;
}

