/*
 * Example usage of uthash for hash tables and utlist for lists
 * Just include uthash.h and utlist.h directly
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "uthash.h"
#include "utlist.h"

/* Example 1: Hash table with string keys */
struct string_hash_entry {
    char *key;
    int value;
    UT_hash_handle hh;  /* must be present */
};

void test_hash_table() {
    struct string_hash_entry *hash = NULL;
    
    printf("=== Hash Table Test ===\n");
    
    /* Create and add entries */
    struct string_hash_entry *entry;
    
    entry = malloc(sizeof(*entry));
    entry->key = strdup("one");
    entry->value = 1;
    HASH_ADD_STR(hash, key, entry);  /* key: name of key field */
    
    entry = malloc(sizeof(*entry));
    entry->key = strdup("two");
    entry->value = 2;
    HASH_ADD_STR(hash, key, entry);
    
    entry = malloc(sizeof(*entry));
    entry->key = strdup("three");
    entry->value = 3;
    HASH_ADD_STR(hash, key, entry);
    
    printf("After adding 3 items\n");
    
    /* Find entry */
    struct string_hash_entry *found;
    HASH_FIND_STR(hash, "two", found);
    if (found) {
        printf("Found 'two' = %d\n", found->value);
    }
    
    /* Delete entry */
    HASH_DEL(hash, found);  /* First find, then delete by pointer */
    if (found) {
        free(found->key);
        free(found);
    }
    printf("After deleting 'two'\n");
    
    /* Iterate through all entries */
    printf("Remaining entries:\n");
    struct string_hash_entry *cur, *tmp;
    HASH_ITER(hh, hash, cur, tmp) {
        printf("  %s = %d\n", cur->key, cur->value);
    }
    
    /* Clear table */
    HASH_ITER(hh, hash, cur, tmp) {
        HASH_DEL(hash, cur);
        free(cur->key);
        free(cur);
    }
    printf("After clear\n\n");
}

/* Example 2: Doubly-linked list */
struct node {
    int data;
    struct node *next, *prev;
};

void test_list() {
    struct node *head = NULL;
    struct node *n1, *n2, *n3;
    
    printf("=== List Test ===\n");
    
    /* Create nodes */
    n1 = malloc(sizeof(struct node));
    n2 = malloc(sizeof(struct node));
    n3 = malloc(sizeof(struct node));
    
    n1->data = 10;
    n2->data = 20;
    n3->data = 30;
    
    /* Append to list */
    DL_APPEND(head, n1);
    DL_APPEND(head, n2);
    DL_PREPEND(head, n3);  /* n3 becomes first */
    
    printf("List contents (forward):\n");
    struct node *cur;
    DL_FOREACH(head, cur) {
        printf("  %d\n", cur->data);
    }
    
    /* Delete middle node */
    DL_DELETE(head, n2);
    free(n2);
    
    printf("After deleting 20:\n");
    DL_FOREACH(head, cur) {
        printf("  %d\n", cur->data);
    }
    
    /* Clean up */
    struct node *tmp;
    DL_FOREACH_SAFE(head, cur, tmp) {
        DL_DELETE(head, cur);
        free(cur);
    }
    printf("\n");
}

int main() {
    test_hash_table();
    test_list();
    return 0;
}
