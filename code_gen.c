

#include "code_gen.h"
#include "block.h"
#include "semantic_static_analysis.h"
#include "uthash.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint16_t proc_count;
static uint16_t const_count;

typedef struct IntToUInt16Lookup {
  int key;
  uint16_t value;
  UT_hash_handle hh; /* must be present */
} IntToUInt16Lookup;

static IntToUInt16Lookup *const_val_to_index_lookup;

uint16_t get_const_val_index(int val) {
  IntToUInt16Lookup *entry;

  HASH_FIND_INT(const_val_to_index_lookup, &val, entry);
  if (entry != NULL) {
    return entry->value;
  }

  entry = malloc(sizeof(*entry));
  if (entry == NULL) {
    perror("malloc");
    exit(-1);
  }

  entry->key = val;

  // here is the const index increment logic
  entry->value = const_count;
  const_count++;

  HASH_ADD_INT(const_val_to_index_lookup, key, entry);

  return entry->value;
}

void free_int_to_uint16_lookup(IntToUInt16Lookup *lookup) {
	IntToUInt16Lookup *curr, *tmp;
  HASH_ITER(hh, lookup, curr, tmp) {
    HASH_DEL(lookup, curr);
    free(curr);
  }
}

bool generate_code_for_proc(Block *proc_block, SymbolTable *table) {
  table->proc_index = proc_count;
  if (proc_count == UINT16_MAX) {
    fprintf(
        stderr,
        "Reached maximum allowed amount of procedures. Can't allow more.\n");
    return false;
  }
  proc_count++;

  // go through the variables in the local table
  // for const variables:
  //	- get the int val
  //	- get address to this const value from const addr hashtable OR if value
  // not in const addr hash table yet, then add a new entry and return the const
  // index
  //	- Write the const index to the addr unions const_index in the variable
  // entry of the SymbolTable for later lookup
  // for local variables
  //	- give each a stackoffset address and increment for next local variable
  // with own size in Bytes of variable 	Where TYPE_INT needs 4 Bytes

  uint16_t stackoffset = 0;
  uint16_t var_count = 0;
  VariableHashEntry *var_entry;
  for (var_entry = table->variables_hashmap; var_entry != NULL;
       var_entry = var_entry->hh.next) {
    if (var_entry->is_const) {
      var_entry->as.int_val
    } else {
    }
  }
}

void generate_code(Program *program, SymbolTable *table) {
  bool ret;
  if (program == NULL || table == NULL) {
    printf("Could not generate any code. program or symbol table was null");
    return;
  }

  proc_count = 0;
  const_val_to_index_lookup = NULL;
  const_count = 0;
  ret = generate_code_for_proc(program->main_block, table);
  if (ret == false) {
    return;
  }

  free_int_to_uint16_lookup(const_val_to_index_lookup);
}

// helper to get a hash of values to const index addresses
//
//
