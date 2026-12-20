#ifndef _LTCNFS_TREE
#define _LTCNFS_TREE

#include "store.h"

struct tree_entry {
    char type;
    char hash[HASH_HEX_LEN];
    const char *name;
    size_t name_len;
};

struct tree_iter {
    const void *buf;    /* buffer of tree (from store_get) */
    const char *p;      /* next line to read */
    const char *end;    /* end of buffer (buf + len) */
};

/*
    calls store_get on the tree and initalizes tree_iter assigning pointers
    0 = ok, -1 = error
*/
int tree_iter_open(const struct repo *r, const char *tree_hash, struct tree_iter *it);

/*
    free tree_iter struct
*/
void tree_iter_close(struct tree_iter *it);

/*
    reads a line of tree_entry and fills *e
    1 = element readed, 0 = tree end, -1 = error
*/
int tree_next(struct tree_iter *it, struct tree_entry *e);

/*
    opens the tree and iterates it with tree_next until it finds an element with the name (same size and same bytes)
    then it closes the iter and copies into *out only the type and the hash

    1 = found, 0 = not found, -1 = error
*/
int tree_find(const struct repo *r, const char *tree_hash, const char *name, size_t name_len, struct tree_entry *out);
#endif