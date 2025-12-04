#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <error.h> 
#define INITIAL_CAPACITY 4

int insertLine(char ***linesPtr, int *sizePtr, int *capacityPtr, int index, const char *text);
int deleteLine(char ***linesPtr, int *sizePtr, int *capacityPtr, int index);
void printAllLines(char **lines, int size);
void freeAll(char ***linesPtr, int *sizePtr, int *capacityPtr);
int shrinkToFit(char ***linesPtr, int *sizePtr, int *capacityPtr);
int saveToFile(char **lines, int size, const char *filename);
int loadFromFile(char ***linesPtr, int *sizePtr, int *capacityPtr, const char *filename);
char *readLineStdin(void);

ssize_t my_getline(char **lineptr, size_t *n, FILE *stream) {
    if (!lineptr || !n || !stream) return -1;

    size_t size = *n;
    char *buffer = *lineptr;

    if (buffer == NULL || size == 0) {
        size = 128;
        buffer = malloc(size);
        if (!buffer) return -1;
    }

    size_t pos = 0;
    int c;

    while ((c = fgetc(stream)) != EOF) {
        if (pos + 1 >= size) {
            size *= 2;
            char *newbuf = realloc(buffer, size);
            if (!newbuf) return -1;
            buffer = newbuf;
        }
        buffer[pos++] = c;
        if (c == '\n') break;
    }

    if (pos == 0 && c == EOF) return -1;

    buffer[pos] = '\0';
    *lineptr = buffer;
    *n = size;

    return pos;
}

void *xmalloc(size_t n) {
    void *p = malloc(n);
    if (!p) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }
    return p;
}

void *xrealloc(void *ptr, size_t n) {
    void *p = realloc(ptr, n);
    if (!p && n != 0) {
        perror("realloc failed");
        exit(EXIT_FAILURE);
    }
    return p;
}

int ensureCapacity(char ***linesPtr, int *capacityPtr, int minCapacity) {
    if (*capacityPtr >= minCapacity) return 0;
    int newCap = *capacityPtr ? *capacityPtr * 2 : INITIAL_CAPACITY;
    while (newCap < minCapacity) newCap *= 2;
    char **tmp = xrealloc(*linesPtr, sizeof(char*) * newCap);
    *linesPtr = tmp;
    *capacityPtr = newCap;
    return 0;
}

int insertLine(char ***linesPtr, int *sizePtr, int *capacityPtr, int index, const char *text) {
    if (index < 0 || index > *sizePtr) {
        fprintf(stderr, "insertLine: index out of range\n");
        return -1;
    }
    ensureCapacity(linesPtr, capacityPtr, *sizePtr + 1);
    if (index < *sizePtr) {
        memmove(&(*linesPtr)[index+1], &(*linesPtr)[index], sizeof(char*) * (*sizePtr - index));
    }
    size_t len = strlen(text);
    char *copy = xmalloc(len + 1);
    strcpy(copy, text);
    (*linesPtr)[index] = copy;
    (*sizePtr)++;
    return 0;
}

int deleteLine(char ***linesPtr, int *sizePtr, int *capacityPtr, int index) {
    if (index < 0 || index >= *sizePtr) {
        fprintf(stderr, "deleteLine: index out of range\n");
        return -1;
    }
    free((*linesPtr)[index]);
    if (index < *sizePtr - 1) {
        memmove(&(*linesPtr)[index], &(*linesPtr)[index+1], sizeof(char*) * (*sizePtr - index - 1));
    }
    (*sizePtr)--;
    if (*sizePtr == 0) {
        if (*capacityPtr > 0) (*linesPtr)[0] = NULL;
    } else {
        (*linesPtr)[*sizePtr] = NULL;
    }
    return 0;
}

void printAllLines(char **lines, int size) {
	int i;
    for (i = 0; i < size; ++i) {
        printf("%4d: %s\n", i, lines[i]);
    }
}

void freeAll(char ***linesPtr, int *sizePtr, int *capacityPtr) {
    int i;
	if (*linesPtr) {
        for (i = 0; i < *sizePtr; ++i) {
            free((*linesPtr)[i]);
        }
        free(*linesPtr);
        *linesPtr = NULL;
    }
    *sizePtr = 0;
    *capacityPtr = 0;
}

int shrinkToFit(char ***linesPtr, int *sizePtr, int *capacityPtr) {
    if (*capacityPtr == *sizePtr) return 0; 
    if (*sizePtr == 0) {
        free(*linesPtr);
        *linesPtr = NULL;
        *capacityPtr = 0;
        return 0;
    }
    char **tmp = xrealloc(*linesPtr, sizeof(char*) * (*sizePtr));
    *linesPtr = tmp;
    *capacityPtr = *sizePtr;
    return 0;
}

int saveToFile(char **lines, int size, const char *filename) {
    FILE *f = fopen(filename, "w");
    int i;
    if (!f) {
        perror("fopen for write failed");
        return -1;
    }
    for (i = 0; i < size; ++i) {
        if (fprintf(f, "%s\n", lines[i]) < 0) {
            perror("fprintf failed");
            fclose(f);
            return -1;
        }
    }
    fclose(f);
    return 0;
}

int loadFromFile(char ***linesPtr, int *sizePtr, int *capacityPtr, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror("fopen for read failed");
        return -1;
    }
    freeAll(linesPtr, sizePtr, capacityPtr);
    *capacityPtr = INITIAL_CAPACITY;
    *linesPtr = xmalloc(sizeof(char*) * (*capacityPtr));
    *sizePtr = 0;

    char *line = NULL;
    size_t n = 0;
    ssize_t len;

    while ((len = my_getline(&line, &n, f)) != -1) {
        if (len > 0 && line[len-1] == '\n') {
            line[len-1] = '\0';
            len--;
        }
        ensureCapacity(linesPtr, capacityPtr, *sizePtr + 1);
        char *copy = xmalloc(len + 1);
        strcpy(copy, line);
        (*linesPtr)[*sizePtr] = copy;
        (*sizePtr)++;
    }
    free(line);
    fclose(f);
    return 0;
}

char *readLineStdin(void) {
    char *line = NULL;
    size_t n = 0;
    ssize_t len = my_getline(&line, &n, stdin);
    if (len == -1) {
        free(line);
        return NULL;
    }
    if (len > 0 && line[len-1] == '\n') line[len-1] = '\0';
    return line;
}

int main(void) {
    char **lines = NULL;
    int i,size = 0,capacity = 0;
    
    capacity = INITIAL_CAPACITY;
    lines = xmalloc(sizeof(char*) * capacity);
    for (i = 0; i < capacity; ++i) lines[i] = NULL;

    while (1) {
        printf("\n--------- Menu ---------\n");
        printf("1) Append line\n");
        printf("2) Insert line at index\n");
        printf("3) Delete line at index\n");
        printf("4) Print all lines\n");
        printf("5) Save to file\n");
        printf("6) Load from file\n");
        printf("7) Shrink to fit\n");
        printf("8) Free all and exit\n");
        printf("Choose option: ");
        fflush(stdout);

        int opt = 0;
        if (scanf("%d", &opt) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF);
            printf("Invalid input.\n");
            continue;
        }
        int c; while ((c = getchar()) != '\n' && c != EOF); /* flush rest of line */

        if (opt == 1) {
            printf("Enter line to append: ");
            char *ln = readLineStdin();
            if (!ln) { printf("No input or EOF.\n"); continue; }
            insertLine(&lines, &size, &capacity, size, ln);
            free(ln);
            printf("Appended. size=%d capacity=%d\n", size, capacity);
        } else if (opt == 2) {
            printf("Enter index to insert at (0..%d): ", size);
            int idx; if (scanf("%d", &idx) != 1) { int cc; while ((cc=getchar())!='\n' && cc!=EOF); printf("Bad index.\n"); continue; }
            while ((c=getchar()) != '\n' && c!=EOF);
            printf("Enter line: ");
            char *ln = readLineStdin();
            if (!ln) { printf("No input or EOF.\n"); continue; }
            if (insertLine(&lines, &size, &capacity, idx, ln) == 0) printf("Inserted. size=%d capacity=%d\n", size, capacity);
            free(ln);
        } else if (opt == 3) {
            if (size == 0) { printf("Buffer empty.\n"); continue; }
            printf("Enter index to delete (0..%d): ", size-1);
            int idx; if (scanf("%d", &idx) != 1) { int cc; while ((cc=getchar())!='\n' && cc!=EOF); printf("Bad index.\n"); continue; }
            while ((c=getchar()) != '\n' && c!=EOF);
            if (deleteLine(&lines, &size, &capacity, idx) == 0) printf("Deleted. size=%d\n", size);
        } else if (opt == 4) {
            if (size == 0) printf("No lines.\n"); else printAllLines(lines, size);
        } else if (opt == 5) {
            printf("Enter filename to save: ");
            char *fn = readLineStdin(); if (!fn) { printf("No filename.\n"); continue; }
            if (saveToFile(lines, size, fn) == 0) printf("Saved to '%s'.\n", fn);
            free(fn);
        } else if (opt == 6) {
            printf("Enter filename to load: ");
            char *fn = readLineStdin(); if (!fn) { printf("No filename.\n"); continue; }
            if (loadFromFile(&lines, &size, &capacity, fn) == 0) printf("Loaded. size=%d capacity=%d\n", size, capacity);
            free(fn);
        } else if (opt == 7) {
            if (shrinkToFit(&lines, &size, &capacity) == 0) printf("Shrink to fit done. capacity=%d\n", capacity);
        } else if (opt == 8) {
            freeAll(&lines, &size, &capacity);
            printf("Freed and exiting.\n");
            break;
        } else {
            printf("Unknown option.\n");
        }
    }
    return 0;
}

