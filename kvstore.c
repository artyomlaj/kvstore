#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "funchelp.h"
#include <stdbool.h>

#define BUFFER 4096
#define STARTING_MAXIMUM_PAIRS 16

int main(int argc, char *argv[]) {

    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        help();
        return 0;
    }
    
    if (argc > 2 && strcmp(argv[1], "--help") == 0) {
        fprintf(stderr, "\033[31mError: Didnt expect any arguments after --help.\033[0m\n");
        return 2;
    }

    if (argc != 3 || strcmp(argv[1], "run") != 0) {
        fprintf(stderr, "\033[31mError: Expected 3 arguments.\033[0m\n", argv[0]);
        return 2;
    }

    FILE *file = fopen(argv[2], "r");
    if (!file) {
        fprintf(stderr, "\033[31mError: Couldn't open the file!\033[0m\n");
        return 1;
    }

    size_t maximum_pairs = STARTING_MAXIMUM_PAIRS;
    size_t pairs = 0;
    char **key = malloc(maximum_pairs * sizeof(char *));
    char **value = malloc(maximum_pairs * sizeof(char *));

    if (key == NULL || value == NULL) {
        fprintf(stderr, "\033[31mError: Memory alllocation failed.\033[0m\n");
        fclose(file);
        return 1;
    }

    for (size_t i = 0; i < maximum_pairs; i++) {
        key[i] = NULL;
        value[i] = NULL;
    }

    char buffer[BUFFER];

    while (fgets(buffer, sizeof(buffer), file) != NULL) {

        size_t length = strlen(buffer);
        if (length > 0 && buffer[length - 1] == '\n') {
            buffer[length - 1] = '\0';
        }

        char *command[3] = {NULL, NULL, NULL};
        int command_number = 0;
        char *token = strtok(buffer, " ");
        while (token != NULL && command_number < 3) {
            command[command_number] = token;
            command_number++;
            token = strtok(NULL, " ");
        }

        if (strcmp(command[0], "SET") == 0) {
            bool found = false;
            for (size_t i = 0; i < pairs; i++) {
                if (strcmp(key[i], command[1]) == 0) {
                    value[i] = strdup(command[2]);
                    found = true;
                    break;
                }
            }

            if (found == false) {
                if (pairs >= maximum_pairs) {
                    maximum_pairs *= 2;
                    char **key_temporary = realloc(key, maximum_pairs * sizeof(char *));
                    char **value_temporary = realloc(value, maximum_pairs * sizeof(char *));
                    if (key_temporary == NULL || value_temporary == NULL) {
                        fprintf(stderr, "\033[31mError: Memory reallocation failed.\033[0m\n");
                        return 1;
                    }
                    key = key_temporary;
                    value = value_temporary;
                }

                key[pairs] = strdup(command[1]);
                value[pairs] = strdup(command[2]);
                pairs++;
            }
            continue;
        }

        if (strcmp(command[0], "GET") == 0) {
            bool exists = false;
            for (size_t i = 0; i < pairs; i++) {
                if (strcmp(key[i], command[1]) == 0) {
                    fprintf(stdout, "\"%s\"\n", value[i]);
                    exists = true;
                    break;
                }
            }
            if (exists == false) {
                fprintf(stdout, "NOT_FOUND\n");
            }
            continue;
        }

        if (strcmp(command[0], "DELETE") == 0) {
            size_t pair_to_delete = pairs + 1;
            for (size_t i = 0; i < pairs; i++) {
                if (strcmp(key[i], command[1]) == 0) {
                    pair_to_delete = i;
                    break;
                }
            }
            if (pair_to_delete != pairs + 1) {
                
                for (size_t i = pair_to_delete; i < pairs - 1; i++) {
                    key[i] = key[i+1];
                    value[i] = value[i+1];
                }

                key[pairs-1] = NULL;
                value[pairs-1] = NULL;
                pairs--;
            }
            continue;
        }

        if (strcmp(command[0], "EXISTS") == 0) {
            bool exists = false;
            for (size_t i = 0; i < pairs; i++) {
                if (strcmp(key[i], command[1]) == 0) {
                    exists = true;
                    break;
                }
            }
            if (exists == true) {
                fprintf(stdout, "true\n");
            } else {
                fprintf(stdout, "false\n");
            }
            continue;
        }

        if (strcmp(command[0], "SIZE") == 0) {
            fprintf(stdout, "%zu\n", pairs);
            continue;
        }

        if (strcmp(command[0], "PREFIX") == 0) {
            for (size_t i = 0; i < pairs; i++) {
                if (key[i][0] == command[1][0]) {
                    fprintf(stdout, "%s \"%s\"\n", key[i], value[i]);
                }
            }
            continue;
        }

        if (strcmp(command[0], "LIST") == 0 || strcmp(command[0], "RANGE") == 0) {
            int sortings = -1;
            while (sortings != 0) {
                sortings = 0;
                for (size_t i = 0; i < pairs - 1; i++) {
                    if (strcmp(key[i], key[i+1]) == 1) {
                        sortings++;

                        char *temporary_key = key[i];
                        key[i] = key[i+1];
                        key[i+1] = temporary_key;

                        char *temporary_value = value[i];
                        value[i] = value[i+1];
                        value[i+1] = temporary_value;
                    }
                }
            }
        }

        if (strcmp(command[0], "LIST") == 0) {
            for (size_t i = 0; i < pairs; i++) {
                fprintf(stdout, "%s \"%s\"\n", key[i], value[i]);
            }
            continue;
        }

        if (strcmp(command[0], "RANGE") == 0) {
            for (size_t i = 0; i < pairs; i++) {
                if ((strcmp(command[1], key[i]) == -1 && strcmp(command[2], key[i]) == 1) || key[i][0] == command[2][0]) {
                    fprintf(stdout, "%s \"%s\"\n", key[i], value[i]);
                }
            }
            continue;
        }

        if (strcmp(command[0], "RENAME") == 0 && command[1] && command[2]) {
            for (size_t i = 0; i < pairs; i++) {
                if (strcmp(key[i], command[1]) == 0) {
                    key[i] = strdup(command[2]);
                    break;
                }
            }
            continue;
        }
    }

    fclose(file);

    for (size_t i = 0; i < pairs; i++) {
        free(key[i]);
        free(value[i]);
    }

    free(key);
    free(value);

    return 0;
}
