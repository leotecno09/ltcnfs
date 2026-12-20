#include "tree.h"
#include "utils.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

static int is_hex(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
}

int tree_next(struct tree_iter *it, struct tree_entry *e) {
    if (it->p >= it->end)
        return 0;       // tree end

    const char *nl = memchr(it->p, '\n', (size_t)(it->end - it->p));
    const char *line_end = nl ? nl : it->end;
    const char *next = nl ? nl + 1 : it->end;

    const char *p = it->p;

    // search the type
    const char *sp = memchr(p, ' ', (size_t)(line_end - p));
    if (sp == NULL)
        return -1;

    size_t type_len = (size_t)(sp - p);
    if (type_len == 4 && memcmp(p, "blob", 4) == 0)
        e->type = 'b';
    
    else if (type_len == 4 && memcmp(p, "tree", 4) == 0)
        e->type = 't';

    else
        return -1;

    p = sp + 1;     // points to the hash

    // get the hash
    sp = memchr(p, ' ', (size_t)(line_end - p));
    if (sp == NULL || (size_t)(sp - p) != HASH_HEX_LEN - 1)
        return -1;

    for (size_t i = 0; i < HASH_HEX_LEN - 1; i++) {
        if (!is_hex(p[i]))
            return -1;
    }

    // len of hash is 64 (65 with '\0')
    memcpy(e->hash, p, HASH_HEX_LEN - 1);
    e->hash[HASH_HEX_LEN - 1] = '\0';

    p = sp + 1;     // points to the name

    if (p >= line_end)
        return -1;  // no name

    e->name = p;
    e->name_len = (size_t)(line_end - p);

    it->p = next;
    return 1;
}

int tree_iter_open(const struct repo *r, const char *tree_hash, struct tree_iter *it) {
    // checkare che vada bene con tree vuoti
    memset(it, 0, sizeof *it);

    size_t tree_content_size = 0;
    void *data = NULL;

    if (store_get(r, tree_hash, &data, &tree_content_size) == -1) {
        perror("store_get failed");
        return -1;
    }

    it->buf = data;
    it->end = (const char *)it->buf + tree_content_size;
    it->p = (const char *)it->buf;

    return 0;
}

void tree_iter_close(struct tree_iter *it) {
    free(it->buf);

    it->p = NULL;
    it->end = NULL;
}

int tree_find(const struct repo *r, const char *tree_hash, const char *name, size_t name_len, struct tree_entry *out) {
    struct tree_iter it;
    struct tree_entry te;

    int ret = 0;

    if (tree_iter_open(r, tree_hash, &it) == -1)
        return -1;

    int rc;
    while ((rc == tree_next(&it, &te)) == 1) {
        if (te.name_len == name_len && memcmp(te.name, name, name_len) == 0) {
            // element found
            out->type = te.type;
            memcpy(out->hash, te.hash, HASH_HEX_LEN - 1);

            out->name = NULL;
            out->name_len = 0;

            ret = 1;
            break;
        }
    }

    if (rc == -1)
        ret = -1;

    tree_iter_close(&it);
    return ret;
}