#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

typedef struct {
    int studentID;
    char fullName[100];
    char batch[20];
    char membershipType[10];
    char regDate[15];
    char dob[15];
    char interest[10];
} Student;

Student *records = NULL;
int size = 0;
int capacity = 0;

void fatal(const char *msg) {
    printf("Error: %s\n", msg);
    exit(1);
}


void loadDatabase(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) return; // No file exists yet

    Student temp;
    while (fread(&temp, sizeof(Student), 1, f) == 1) {

        if (size == capacity) {
            capacity = (capacity == 0) ? 2 : capacity * 2;
            records = realloc(records, capacity * sizeof(Student));
            if (!records) fatal("Memory allocation failed");
        }

        records[size++] = temp;
    }

    fclose(f);
}

void saveDatabase(const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) fatal("Could not open file for writing");

    fwrite(records, sizeof(Student), size, f);

    fclose(f);
}


int existsID(int id) {
    int i;
    for (i = 0; i < size; i++) {
        if (records[i].studentID == id)
            return 1;
    }
    return 0;
}

void addStudent(const char *filename) {
    Student s;

    printf("Enter Student ID: ");
    scanf("%d", &s.studentID);
    getchar();

    if (existsID(s.studentID)) {
        printf("ID already exists! Registration canceled.\n");
        return;
    }

    printf("Full Name: ");
    fgets(s.fullName, 100, stdin);
    s.fullName[strcspn(s.fullName, "\n")] = 0;

    printf("Batch (CS/SE/Cyber/AI): ");
    scanf("%s", s.batch);

    printf("Membership (IEEE/ACM): ");
    scanf("%s", s.membershipType);

    printf("Registration Date (YYYY-MM-DD): ");
    scanf("%s", s.regDate);

    printf("Date of Birth (YYYY-MM-DD): ");
    scanf("%s", s.dob);

    printf("Interest (IEEE/ACM/Both): ");
    scanf("%s", s.interest);

    if (size == capacity) {
        capacity = (capacity == 0) ? 2 : capacity * 2;
        records = realloc(records, capacity * sizeof(Student));
        if (!records) fatal("Memory allocation failed");
    }

    records[size++] = s;

    FILE *f = fopen(filename, "ab");
    if (!f) fatal("Could not open file for appending");

    fwrite(&s, sizeof(Student), 1, f);

    fclose(f);

    printf("Student added successfully!\n");
}

void updateStudent(int id) {
    int i;
    for (i = 0; i < size; i++) {
        if (records[i].studentID == id) {
            printf("Update Batch: ");
            scanf("%s", records[i].batch);

            printf("Update Membership: ");
            scanf("%s", records[i].membershipType);

            printf("Record updated.\n");
            return;
        }
    }
    printf("Record not found!\n");
}

void deleteStudent(int id) {
    FILE *f = fopen("members.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (!f || !temp)
        fatal("File error during deletion");

    Student s;
    size = 0; 

    while (fread(&s, sizeof(Student), 1, f) == 1) {
        if (s.studentID != id) {
            fwrite(&s, sizeof(Student), 1, temp);
        }
    }

    fclose(f);
    fclose(temp);

    remove("members.dat");
    rename("temp.dat", "members.dat");

    free(records);
    records = NULL;
    size = capacity = 0;

    loadDatabase("members.dat");

    printf("Student deleted successfully!\n");
}

void displayAll() {
    int i;
    if (size == 0) {
        printf("No records found.\n");
        return;
    }

    for (i = 0; i < size; i++) {
        printf("%d | %s | %s | %s | %s | %s | %s\n",
               records[i].studentID,
               records[i].fullName,
               records[i].batch,
               records[i].membershipType,
               records[i].regDate,
               records[i].dob,
               records[i].interest);
    }
}

void batchReport(const char *batch) {
    int i, found = 0;

    for (i = 0; i < size; i++) {
        if (strcmp(records[i].batch, batch) == 0) {
            printf("%d - %s (%s)\n",
                   records[i].studentID,
                   records[i].fullName,
                   records[i].membershipType);
            found = 1;
        }
    }

    if (!found)
        printf("No students found from batch %s.\n", batch);
}

int main() {
    loadDatabase("members.dat");

    int choice, id;
    char batch[20];

    while (1) {
        printf("\n--- MEMBERSHIP MANAGER ---\n");
        printf("1. Register Student\n");
        printf("2. Update Student\n");
        printf("3. Delete Student\n");
        printf("4. View All Students\n");
        printf("5. Batch-wise Report\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent("members.dat");
                break;

            case 2:
                printf("Enter Student ID: ");
                scanf("%d", &id);
                updateStudent(id);
                saveDatabase("members.dat");
                break;

            case 3:
                printf("Enter Student ID: ");
                scanf("%d", &id);
                deleteStudent(id);
                break;

            case 4:
                displayAll();
                break;

            case 5:
                printf("Enter Batch: ");
                scanf("%s", batch);
                batchReport(batch);
                break;

            case 6:
                saveDatabase("members.dat");
                free(records);
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}


