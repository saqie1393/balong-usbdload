#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "parts.h"

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <partition-table-file>\n", argv[0]);
        return 1;
    }

    FILE *input = fopen(argv[1], "rb");
    if (input == NULL) {
        perror(argv[1]);
        return 1;
    }

    struct ptable_t table;
    size_t size = fread(&table, 1, sizeof(table), input);
    fclose(input);

    if (size != sizeof(table) ||
        memcmp(table.head, "pTableHead", sizeof("pTableHead")) != 0) {
        fprintf(stderr, "Invalid or incomplete partition table: %s\n", argv[1]);
        return 1;
    }

    show_map(table);
    return 0;
}
