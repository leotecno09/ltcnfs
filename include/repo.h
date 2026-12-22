#ifndef _LTCNFS_REPO
#define _LTCNFS_REPO

#include <limits.h>
#include "store.h"

struct repo {
    char root[PATH_MAX];
    char current_branch[21];    // branch name cannot be more than 20 characters
    char last_commit[HASH_HEX_LEN];
    int commits;
};

struct commit {
    char commit_hash[HASH_HEX_LEN];
    char tree[HASH_HEX_LEN];
    char parent[HASH_HEX_LEN];
    char msg[MAX_COMMIT_NAME_LEN];
    bool has_parent;
    long long time;
};

struct h_elem {
    char blob_hash[HASH_HEX_LEN];
    char old_blob_hash[HASH_HEX_LEN];
    char commit_hash[HASH_HEX_LEN];
    char commit_msg[MAX_COMMIT_NAME_LEN];
    long long commit_time;
    bool has_old;
};

/*
    initializes the repository, the caller has to allocate a repo struct
    and give the root path of the repo to the function
    0 = ok, -1 = error
*/
// int repo_open(struct repo *r, const char *root);

#endif