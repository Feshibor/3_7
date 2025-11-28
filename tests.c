#include <stdio.h>
#include <assert.h>
#include "functions.h"

void test_assignment() {
    VarTable vars = {0};
    FILE *log = fopen("test_log.txt", "w");
    assert(log != NULL);

    process_command("A = 5", 1, &vars, log);
    assert(vars.values[var_index('A')] == 5);

    fclose(log);
}

void test_arithmetic() {
    VarTable vars = {0};
    FILE *log = fopen("test_log.txt", "w");
    assert(log != NULL);

    process_command("A = 2", 1, &vars, log);
    process_command("B = 3", 2, &vars, log);
    process_command("C = A + B * 2", 3, &vars, log);

    assert(vars.values[var_index('C')] == 8);

    fclose(log);
}

void test_power() {
    VarTable vars = {0};
    FILE *log = fopen("test_log.txt", "w");
    assert(log != NULL);

    process_command("A = 2", 1, &vars, log);
    process_command("B = 3", 2, &vars, log);
    process_command("D = A ^ B", 3, &vars, log);

    assert(vars.values[var_index('D')] == 8);

    fclose(log);
}

int main() {
    test_assignment();
    test_arithmetic();
    test_power();

    printf("All tests passed!\n");
    return 0;
}
