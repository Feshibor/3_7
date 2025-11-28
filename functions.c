#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "functions.h"


int var_index(char var) {
    return var - 'A';
}


int pow_int(int base, int exp) {
    int result = 1;
    int i;
    for (i = 0; i < exp; i++) {
        result *= base;
    }
    return result;
}

void vars_state(char *buffer, VarTable *vars) {
    int first = 1;
    int i;
    for (i = 0; i < 26; i++) {
        if (vars->initialized[i]) {
            if (!first) strcat(buffer, ", ");
            char tmp[16];
            sprintf(tmp, "%c=%d", 'A'+i, vars->values[i]);
            strcat(buffer, tmp);
            first = 0;
        }
    }
}

int eval_expr(char *expr, VarTable *vars) {
    char *op_ptr = strpbrk(expr, "+-*/^");
    if (op_ptr == NULL) {
        while (isspace(*expr)) expr++;
        if (isupper(*expr)) {
            int idx = var_index(*expr);
            return vars->values[idx];
        } else {
            return atoi(expr);
        }
    }

    char op = *op_ptr;
    char left[64], right[64];
    strncpy(left, expr, op_ptr - expr);
    left[op_ptr - expr] = '\0';
    strcpy(right, op_ptr + 1);

    int a = eval_expr(left, vars);
    int b = eval_expr(right, vars);

    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (op == '/') {
        if (b != 0) return a / b;
        else return 0;
    }
    if (op == '^') return pow_int(a, b);
    return 0;
}

void process_command(char *cmd, int line_no, VarTable *vars, FILE *log_file) {
    char *p = cmd;
    char log_line[1024] = "";
    char expr[256];
    char var_name;
    int val;

    while (*p) {
        while (*p && isspace(*p)) p++;

        if (strncmp(p, "print", 5) == 0) {
            p += 5;
            while (*p && (*p == ' ' || *p == '(')) p++;
            char var = *p;
            int idx = var_index(var);
            val = vars->values[idx];
            printf("%d\n", val);

            char vars_buf[256] = "";
            vars_state(vars_buf, vars);
            sprintf(log_line, "%d print(%c) | %s | Print %c\n", line_no, var, vars_buf, var);
            fputs(log_line, log_file);
            return;
        }

        if (isupper(*p)) {
            var_name = *p;
            p++;
            while (*p && isspace(*p)) p++;
            if (*p == '=') {
                p++;
                while (*p && isspace(*p)) p++;
                strcpy(expr, p);

                char *sep = strpbrk(expr, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
                if (sep && sep != expr) {
                    expr[sep - expr] = '\0';
                }

                val = eval_expr(expr, vars);
                int idx = var_index(var_name);
                vars->values[idx] = val;
                vars->initialized[idx] = 1;

                char vars_buf[256] = "";
                vars_state(vars_buf, vars);
                sprintf(log_line, "%d %c = %s | %s | Assignment\n", line_no, var_name, expr, vars_buf);
                fputs(log_line, log_file);

                p += strlen(expr);
            }
        } else {
            p++;
        }
    }
}
