#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Reads a single line from file f into a dynamically growing buffer.
   Returns a pointer to the string, or NULL if end of file is reached. */
char *read_line(FILE *f) {
    size_t size = 128;
    size_t len = 0;
    char *buf = malloc(size);
    if (buf == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (len + 2 > size) {
            /* Double the buffer size when space runs out */
            size *= 2;
            char *temp = realloc(buf, size);
            if (temp == NULL) {
                free(buf);
                fprintf(stderr, "malloc failed\n");
                exit(1);
            }
            buf = temp;
        }
        buf[len++] = (char)c;
        if (c == '\n') break;
    }
    /* Return NULL if no characters were read */
    if (len == 0) {
        free(buf);
        return NULL;
    }
    buf[len] = '\0';
    return buf;
}
/* Frees all lines in the array and the array itself. */
void free_lines(char **lines, int count) {
    for (int i = 0; i < count; i++) free(lines[i]);
    free(lines);
}

int main(int argc, char *argv[]) {
    /* Handle command-line arguments:
    0 args: read from stdin,  write to stdout
    1 arg:  read from file,   write to stdout
    2 args: read from file,   write to file
    */
    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    FILE *input  = stdin;
    FILE *output = stdout;

    if (argc >= 2) {
        /* Prevent input and output from being the same file */
        if (argc == 3 && strcmp(argv[1], argv[2]) == 0) {
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }

        input = fopen(argv[1], "r");
        if (input == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }

    if (argc == 3) {
        output = fopen(argv[2], "w");
        if (output == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            fclose(input);
            exit(1);
        }
    }
    /* Read all lines into a dynamically growing array */
    char **lines = NULL;
    int count = 0;
    char *line;

    while ((line = read_line(input)) != NULL) {
        char **temp = realloc(lines, (count + 1) * sizeof(char *));
        if (temp == NULL) {
            free(line);
            free_lines(lines, count);
            if (input  != stdin)  fclose(input);
            if (output != stdout) fclose(output);
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }
        lines = temp;
        lines[count++] = line;
    }

    /* Print lines in reverse order */
    for (int i = count - 1; i >= 0; i--) {
        fputs(lines[i], output);
    }

    free_lines(lines, count);
    if (input  != stdin)  fclose(input);
    if (output != stdout) fclose(output);

    return 0;
}
