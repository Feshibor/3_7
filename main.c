#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    char line[MAX_LINE];
    int line_no = 1;
    VarTable vars;
    int i;
    for (i = 0; i < 26; i++) {
        vars.values[i] = 0;
        vars.initialized[i] = 0;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        printf("Cannot open input file %s\n", argv[1]);
        return 1;
    }

    FILE *exit_file = fopen("exit.txt", "w");
    if (!exit_file) {
        printf("Cannot open exit file\n");
        fclose(input_file);
        return 1;
    }

    while (fgets(line, sizeof(line), input_file)) {
        char *cmd = strtok(line, ";");
        while (cmd) {
            if (strlen(cmd) > 0 && cmd[strlen(cmd)-1] == '\n') {
                cmd[strlen(cmd)-1] = '\0';
            }
            process_command(cmd, line_no++, &vars, exit_file);
            cmd = strtok(NULL, ";");
        }
    }

    fclose(input_file);
    fclose(exit_file);
    return 0;
}
