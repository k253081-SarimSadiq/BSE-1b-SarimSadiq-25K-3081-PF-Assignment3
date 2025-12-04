#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    int popularity;
    int lastAccess;
};

int main() {
    int capacity, Q,i;
    printf("Enter shelf capacity: ");
    scanf("%d", &capacity);
    printf("Enter the number of operations: ");
    scanf("%d", &Q);

    struct Book shelf[100];
    int size = 0;
    int accessCounter = 1;

    for (;Q>0;Q--) {
        char op[10];
        printf("Enter Command(ADD / ACCESS): ");
        scanf("%s", op);

        if (strcmp(op, "ADD") == 0) {
            int x, y, found = -1;
            printf("Enter values for Book ID & Popularity: ");
            scanf("%d %d", &x, &y);

            for (i = 0; i < size; i++) {
                if (shelf[i].id == x) {
                    found = i;
                    break;
                }
            }

            if (found != -1) {
                shelf[found].popularity = y;
                shelf[found].lastAccess = accessCounter++;
                continue;
            }

            if (size == capacity) {
                int minIndex = 0;
                for (i = 1; i < size; i++) {
                    if (shelf[i].lastAccess < shelf[minIndex].lastAccess)
                        minIndex = i;
                }

                for (i = minIndex; i < size - 1; i++)
                    shelf[i] = shelf[i + 1];

                size--;
            }

            shelf[size].id = x;
            shelf[size].popularity = y;
            shelf[size].lastAccess = accessCounter++;
            size++;
        }

        else if (strcmp(op, "ACCESS") == 0) {
            int x, found = -1;
            printf("Enter Book ID: ");
            scanf("%d", &x);

            for (i = 0; i < size; i++) {
                if (shelf[i].id == x) {
                    found = i;
                    break;
                }
            }

            if (found == -1) {
                printf("-1\n");
            } else {
                printf("%d\n", shelf[found].popularity);
                shelf[found].lastAccess = accessCounter++;
            }
        }
    }

    return 0;
}

