#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STUDENTS 100
#define FILE_NAME "students.txt"

struct Student {
    int id;
    char name[50];
    float gpa;
};

void addStudent(struct Student students[], int *count);
void displayStudents(struct Student students[], int count);
void searchStudent(struct Student students[], int count);
void searchByName(struct Student students[], int count);
void sortStudents(struct Student students[], int count);
float calculateTotalGPA(struct Student students[], int count);
void calculateAverageGPA(struct Student students[], int count);
void saveStudents(struct Student students[], int count);
void loadStudents(struct Student students[], int *count);

void addStudent(struct Student students[], int *count) {
    if (*count >= MAX_STUDENTS) {
        printf("Student list is full!\n");
        return;
    }

    int id;
    printf("Enter student ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < *count; i++) {
        if (students[i].id == id) {
            printf("This ID already exists!\n");
            return;
        }
    }

    students[*count].id = id;

    printf("Enter student name: ");
    scanf(" %49[^\n]", students[*count].name);

    printf("Enter GPA (0-4): ");
    if (scanf("%f", &students[*count].gpa) != 1 ||
        students[*count].gpa < 0 ||
        students[*count].gpa > 4) {
        printf("Invalid GPA!\n");
        while (getchar() != '\n');
        return;
    }

    (*count)++;
    printf("Student added successfully!\n");
}

void displayStudents(struct Student students[], int count) {
    if (count == 0) {
        printf("No students registered!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nID: %d\n", students[i].id);
        printf("Name: %s\n", students[i].name);
        printf("GPA: %.2f\n", students[i].gpa);
    }
}

void searchStudent(struct Student students[], int count) {
    int id;

    printf("Enter student ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            printf("\nStudent found!\n");
            printf("ID: %d\n", students[i].id);
            printf("Name: %s\n", students[i].name);
            printf("GPA: %.2f\n", students[i].gpa);
            return;
        }
    }

    printf("Student not found!\n");
}

void searchByName(struct Student students[], int count) {
    char name[50];

    printf("Enter student name: ");
    scanf(" %49[^\n]", name);

    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].name, name) == 0) {
            printf("\nStudent found!\n");
            printf("ID: %d\n", students[i].id);
            printf("Name: %s\n", students[i].name);
            printf("GPA: %.2f\n", students[i].gpa);
            return;
        }
    }

    printf("Student not found!\n");
}

void sortStudents(struct Student students[], int count) {
    if (count == 0) {
        printf("No students to sort!\n");
        return;
    }

    struct Student temp;

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (students[j].gpa < students[j + 1].gpa) {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    printf("Students sorted successfully!\n");
}

float calculateTotalGPA(struct Student students[], int count) {
    if (count == 0) {
        return 0;
    }

    return students[count - 1].gpa +
           calculateTotalGPA(students, count - 1);
}

void calculateAverageGPA(struct Student students[], int count) {
    if (count == 0) {
        printf("No students registered!\n");
        return;
    }

    float total = calculateTotalGPA(students, count);

    printf("Average GPA: %.2f\n", total / count);
}

void saveStudents(struct Student students[], int count) {
    FILE *file = fopen(FILE_NAME, "w");

    if (file == NULL) {
        printf("Cannot open file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%d|%s|%.2f\n",
                students[i].id,
                students[i].name,
                students[i].gpa);
    }

    fclose(file);
    printf("Data saved successfully!\n");
}

void loadStudents(struct Student students[], int *count) {
    FILE *file = fopen(FILE_NAME, "r");
    char line[150];

    if (file == NULL) {
        return;
    }

    while (*count < MAX_STUDENTS && fgets(line, sizeof(line), file)) {
        struct Student temp;

        if (sscanf(line, "%d|%49[^|]|%f",
                   &temp.id, temp.name, &temp.gpa) == 3) {
            students[*count] = temp;
            (*count)++;
        }
    }

    fclose(file);
}

int main() {
    struct Student students[MAX_STUDENTS];
    int studentCount = 0;
    int choice;

    loadStudents(students, &studentCount);

    printf("Welcome to GPA Student Management System!\n");

    do {
        printf("\n===== GPA STUDENT SYSTEM =====\n");
        printf("1. Add student\n");
        printf("2. Display students\n");
        printf("3. Search by ID\n");
        printf("4. Search by name\n");
        printf("5. Sort by GPA\n");
        printf("6. Calculate average GPA\n");
        printf("0. Save and Exit\n");
        printf("Choose: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addStudent(students, &studentCount);
                break;
            case 2:
                displayStudents(students, studentCount);
                break;
            case 3:
                searchStudent(students, studentCount);
                break;
            case 4:
                searchByName(students, studentCount);
                break;
            case 5:
                sortStudents(students, studentCount);
                break;
            case 6:
                calculateAverageGPA(students, studentCount);
                break;
            case 0:
                saveStudents(students, studentCount);
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);

    return 0;
}
