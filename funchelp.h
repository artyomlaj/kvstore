#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void help() {
    fprintf(stdout, "This program stores keys and values. Here is the list of in-file commands you can use:\n");
    fprintf(stdout, "SET <key> <value> - Either adds new key or overwrites the key with the same name.\n");
    fprintf(stdout, "GET <key> - Outputs the value of the key.\n");
    fprintf(stdout, "DELETE <key> - Deletes the key.\n");
    fprintf(stdout, "EXISTS <key> - Outputs true if the key exists, false if else.\n");
    fprintf(stdout, "SIZE - Outputs the size of the storage.\n");
    fprintf(stdout, "PREFIX <prefix> - Outputs every key-value pair that is starting from the prefix.\n");
    fprintf(stdout, "RENAME <key> <name> - Renames the key. The value remains intact.\n");
    fprintf(stdout, "LIST - Sorts and outputs keys by alphabet.\n");
    fprintf(stdout, "RANGE <left_border> <right_border> - Outputs every key-value pair that is starting from the letter within the range.\n");
}
