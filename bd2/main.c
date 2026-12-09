
#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_COURSES 5
#define FILE_NAME "data/students.txt"

struct Course {
    char courseName[50];
    float score;
    int credit;
};

struct Student {
    int id;
    char name[50];
    struct Course courses[MAX_COURSES];
    int courseCount;
    float gpa;
};

void clearInputBuffer(void);
void displayMenu(void);
float scoreToGPA(float score);
void calculateGPA(struct Student *student);
void addStudent(struct Student students[], int *count);
void displayStudents(struct Student students[], int count);
void searchStudent(struct Student students[], int count);
void searchByName(struct Student students[], int count);
void sortStudents(struct Student students[], int count);
float calculateTotalGPA(struct Student students[], int count);
void calculateAverageGPA(struct Student students[], int count);
void saveStudents(struct Student students[], int count);
void loadStudents(struct Student students[], int *count);

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void displayMenu(void) {
    printf("\n===== GPA STUDENT SYSTEM =====\n");
    printf("1. Add student\n");
    printf("2. Display grade sheets\n");
    printf("3. Search by ID\n");
    printf("4. Search by name\n");
    printf("5. Sort by GPA\n");
    printf("6. Calculate average GPA\n");
    printf("0. Save and Exit\n");
    printf("Choose: ");
}

/* Оноог GPA болгон хөрвүүлэх */
float scoreToGPA(float score) {
    if (score >= 90) return 4.0;
    if (score >= 85) return 3.7;
    if (score >= 80) return 3.4;
    if (score >= 75) return 3.0;
    if (score >= 70) return 2.7;
    if (score >= 65) return 2.4;
    if (score >= 60) return 2.0;
    if (score >= 55) return 1.7;
    if (score >= 50) return 1.0;
    return 0.0;
}

/* Кредитэд жинлэсэн GPA бодох */
void calculateGPA(struct Student *student) {
    float totalPoints = 0;
    int totalCredits = 0;

    for (int i = 0; i < student->courseCount; i++) {
        totalPoints += scoreToGPA(student->courses[i].score)
                       * student->courses[i].credit;
        totalCredits += student->courses[i].credit;
    }

    if (totalCredits > 0) {
        student->gpa = totalPoints / totalCredits;
    } else {
        student->gpa = 0;
    }
}

void addStudent(struct Student students[], int *count) {
    struct Student newStudent;

    if (*count >= MAX_STUDENTS) {
        printf("Student list is full!\n");
        return;
    }

    printf("Enter student ID: ");
    if (scanf("%d", &newStudent.id) != 1) {
        printf("Invalid ID!\n");
        clearInputBuffer();
        return;
    }

    for (int i = 0; i < *count; i++) {
        if (students[i].id == newStudent.id) {
            printf("ID already exists!\n");
            return;
        }
    }

    printf("Enter student name: ");
    if (scanf(" %49[^\n]", newStudent.name) != 1) {
        printf("Invalid name!\n");
        clearInputBuffer();
        return;
    }

    if (strlen(newStudent.name) < 2) {
        printf("Name must contain at least 2 characters!\n");
        return;
    }

    printf("Enter number of courses (1-%d): ", MAX_COURSES);
    if (scanf("%d", &newStudent.courseCount) != 1 ||
        newStudent.courseCount < 1 ||
        newStudent.courseCount > MAX_COURSES) {
        printf("Invalid course count!\n");
        clearInputBuffer();
        return;
    }

    for (int i = 0; i < newStudent.courseCount; i++) {
        printf("\nCourse %d name: ", i + 1);
        if (scanf(" %49[^\n]", newStudent.courses[i].courseName) != 1) {
            printf("Invalid course name!\n");
            clearInputBuffer();
            return;
        }

        printf("Course score (0-100): ");
        if (scanf("%f", &newStudent.courses[i].score) != 1 ||
            newStudent.courses[i].score < 0 ||
            newStudent.courses[i].score > 100) {
            printf("Invalid score!\n");
            clearInputBuffer();
            return;
        }

        printf("Course credit: ");
        if (scanf("%d", &newStudent.courses[i].credit) != 1 ||
            newStudent.courses[i].credit <= 0) {
            printf("Invalid credit!\n");
            clearInputBuffer();
            return;
        }
    }

    calculateGPA(&newStudent);
    students[*count] = newStudent;
    (*count)++;

    printf("\nStudent added successfully!\n");
    printf("Calculated GPA: %.2f\n", newStudent.gpa);
}

void displayStudents(struct Student students[], int count) {
    if (count == 0) {
        printf("No students registered!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\n===== GRADE SHEET =====\n");
        printf("ID: %d\n", students[i].id);
        printf("Name: %s\n", students[i].name);
        printf("Course count: %d\n", students[i].courseCount);

        for (int j = 0; j < students[i].courseCount; j++) {
            printf("%s | Score: %.1f | Credit: %d | GPA: %.2f\n",
                   students[i].courses[j].courseName,
                   students[i].courses[j].score,
                   students[i].courses[j].credit,
                   scoreToGPA(students[i].courses[j].score));
        }

        printf("Overall GPA: %.2f\n", students[i].gpa);
    }
}

void searchStudent(struct Student students[], int count) {
    int id;

    printf("Enter student ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        clearInputBuffer();
        return;
    }

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            printf("\nStudent found!\n");
            displayStudents(&students[i], 1);
            return;
        }
    }

    printf("Student not found!\n");
}

void searchByName(struct Student students[], int count) {
    char name[50];

    printf("Enter student name: ");
    if (scanf(" %49[^\n]", name) != 1) {
        printf("Invalid name!\n");
        clearInputBuffer();
        return;
    }

    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].name, name) == 0) {
            printf("\nStudent found!\n");
            displayStudents(&students[i], 1);
            return;
        }
    }

    printf("Student not found!\n");
}

void sortStudents(struct Student students[], int count) {
    struct Student temp;

    if (count == 0) {
        printf("No students to sort!\n");
        return;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (students[j].gpa < students[j + 1].gpa) {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    printf("Students sorted by GPA successfully!\n");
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
        printf("Cannot open file! Check data folder.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%d|%s|%d",
                students[i].id,
                students[i].name,
                students[i].courseCount);

        for (int j = 0; j < students[i].courseCount; j++) {
            fprintf(file, "|%s|%.2f|%d",
                    students[i].courses[j].courseName,
                    students[i].courses[j].score,
                    students[i].courses[j].credit);
        }

        fprintf(file, "\n");
    }

    fclose(file);
    printf("Data saved successfully!\n");
}

void loadStudents(struct Student students[], int *count) {
    FILE *file = fopen(FILE_NAME, "r");

    if (file == NULL) {
        return;
    }

    while (*count < MAX_STUDENTS) {
        struct Student temp;

        if (fscanf(file, "%d|%49[^|]|%d",
                   &temp.id,
                   temp.name,
                   &temp.courseCount) != 3) {
            break;
        }

        if (temp.courseCount < 1 ||
            temp.courseCount > MAX_COURSES) {
            break;
        }

        int valid = 1;

        for (int j = 0; j < temp.courseCount; j++) {
            if (fscanf(file, "|%49[^|]|%f|%d",
                       temp.courses[j].courseName,
                       &temp.courses[j].score,
                       &temp.courses[j].credit) != 3) {
                valid = 0;
                break;
            }

            if (temp.courses[j].score < 0 ||
                temp.courses[j].score > 100 ||
                temp.courses[j].credit <= 0) {
                valid = 0;
                break;
            }
        }

        if (!valid) {
            break;
        }

        calculateGPA(&temp);
        students[*count] = temp;
        (*count)++;
    }

    fclose(file);
}

int main(void) {
    struct Student students[MAX_STUDENTS];
    int studentCount = 0, choice;

    loadStudents(students, &studentCount);
    printf("Welcome to GPA Student Management System!\n");

    do {
        displayMenu();

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            clearInputBuffer();
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: addStudent(students, &studentCount); break;
            case 2: displayStudents(students, studentCount); break;
            case 3: searchStudent(students, studentCount); break;
            case 4: searchByName(students, studentCount); break;
            case 5: sortStudents(students, studentCount); break;
            case 6: calculateAverageGPA(students, studentCount); break;
            case 0:
                saveStudents(students, studentCount);
                printf("Goodbye!\n");
                break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 0);

    return 0;
}
