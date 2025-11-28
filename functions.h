#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdio.h>

typedef struct {
    int values[26];
    int initialized[26];
} VarTable;

int var_index(char var);
int pow_int(int base, int exp);
int eval_expr(char *expr, VarTable *vars);
void vars_state(char *buffer, VarTable *vars);
void process_command(char *cmd, int line_no, VarTable *vars, FILE *log_file);

#endif
