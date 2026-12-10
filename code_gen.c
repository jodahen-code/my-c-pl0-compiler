

#include "code_gen.h"
#include "block.h"
#include "dyn_arr.h"
#include "procedure.h"
#include "semantic_static_analysis.h"
#include "uthash.h"
#include "utlist.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define PL0_BYTES_FOR_INT 4
#define CL0_ADDR_SPACE_BYTES 4

static uint16_t proc_count;
static uint16_t const_count;
static DynArr *generated_cl0;

typedef struct IntToUInt16Lookup {
  int key;
  uint16_t value;
  UT_hash_handle hh; /* must be present */
} IntToUInt16Lookup;

static IntToUInt16Lookup *const_val_to_index_lookup;

// should not be necessary, since we insert in order of const index but lets
// just have a go
int int_to_uint16_lookup_sort(void *a, void *b) {
  uint16_t x = *(uint16_t *)a;
  uint16_t y = *(uint16_t *)b;

  return (x > y) - (x < y);
}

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

void prepend_byte(char b) { dyn_arr_prepend(generated_cl0, &b); }

void prepend_uint16(uint16_t i) {
  prepend_byte((i >> 8) & 0xFF);
  prepend_byte(i & 0xFF);
}

void append_byte(char b) { dyn_arr_append(generated_cl0, &b); }

void append_uint16(uint16_t i) {
  append_byte(i & 0xFF);
  append_byte((i >> 8) & 0xFF);
}

void append_uint32(uint32_t i) {
  append_byte(i & 0xFF);
  append_byte((i >> 8) & 0xFF);
  append_byte((i >> 16) & 0xFF);
  append_byte((i >> 24) & 0xFF);
}

// Returns the amount of Bytes of cl0 code generated
// uint16_t generate_code_from_expression(Expression *exp, SymbolTable *table)
// {}
//
// // Returns the amount of Bytes of cl0 code generated
// uint16_t generate_code_from_condition(Condition *cond, SymbolTable *table) {}
//
// // Returns the amount of Bytes of cl0 code generated
// uint16_t generate_code_from_statement_list(StatementListNode *list_head,
//                                            SymbolTable *table) {}

void append_entry_proc(uint16_t size, uint16_t index, uint16_t var_capacity) {
  append_byte(0x1A);
  append_uint16(size);
  append_uint16(index);
  append_uint16(var_capacity);
}

bool generate_code_for_proc(Block *proc_block, SymbolTable *table) {
  bool ret;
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
      var_entry->addr.const_index = get_const_val_index(var_entry->as.int_val);
    } else {
      var_count++;
      var_entry->addr.proc_addr.stack_offset = stackoffset;
      // save the procedure index of where this variable was declared. We need
      // this for push global var
      var_entry->addr.proc_addr.proc_index = table->proc_index;
      switch (var_entry->type) {
      case TYPE_INT: {
        stackoffset += PL0_BYTES_FOR_INT;
        break;
      }
      default:
        break;
      }
    }
  }
  // var count finished so set it
  table->amount_local_variables = var_count;

  // generate code for all sub procedures
  // unfortunately we need to traverse the AST AND the symboltable
  // Because as we generate code for a procedure of the AST, we need the
  // SymbolTable for that procedure
  ProcHashEntry *proc_entry;
  ProcedureListNode *curr_proc;
  DL_FOREACH(proc_block->procedure_list_head, curr_proc) {
    // get corresponding local symbol table of proc
    HASH_FIND_STR(table->procedures_hashmap, curr_proc->procedure->name,
                  proc_entry);

    // generate code for each sub prco
    ret = generate_code_for_proc(curr_proc->procedure->block,
                                 proc_entry->local_table);
    if (ret == false) {
      return false;
    }
  }

  // from here on out all variables and procedures in scope have correct
  // addresses / indexes
  // TODO: we are ready to generate code from the block's statement list
  // keep track of generated bytes for procedure length
  // generate_code_from_statement_list();
  uint16_t proc_size = 111111;
  // generate_code_from_statement_list(proc_block->statement_list_head,
  // table);

  table->proc_size_bytes = proc_size;

  // stackoffset points to the next free index of the procedures stackspace
  // which is consequently equal the amount of Bytes needed for all local
  // variables
  append_entry_proc(table->proc_size_bytes, table->proc_index, stackoffset);

  return true;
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
  generated_cl0 = new_dyn_arr(sizeof(char), 1000);
  ret = generate_code_for_proc(program->main_block, table);
  if (ret == false) {
    free_dyn_arr(generated_cl0);
    free_int_to_uint16_lookup(const_val_to_index_lookup);
    return;
  }

  // the address space length to the very start of generated_cl0
  prepend_uint16(CL0_ADDR_SPACE_BYTES);

  // Prepend the Amount of procedures
  prepend_uint16(proc_count);

  // AND append All available const values
  // IMPORTANT: It is assumed they are all of TYPE_INT
  // NOTE: The iter is in entry insertion order. That is in the order of
  // increasing const index address. Which is exactly what we want. So no sort
  // is needed.
  IntToUInt16Lookup *curr, *tmp;
  HASH_ITER(hh, const_val_to_index_lookup, curr, tmp) {
    append_uint32(curr->key);
  }

  // write the binary
  FILE *f = fopen("out.cl0", "wb");
  if (f == NULL) {
    perror("fopen");
    exit(-2);
  }
  fwrite(generated_cl0->elements, 1, generated_cl0->size * generated_cl0->esize,
         f);

  fclose(f);
  free_dyn_arr(generated_cl0);
  free_int_to_uint16_lookup(const_val_to_index_lookup);
}
