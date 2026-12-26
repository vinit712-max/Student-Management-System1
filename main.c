#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.txt"
#define TEMP_FILE "students_temp.txt"
#define MAX_NAME 80
#define MAX_LINE 256

typedef struct {
    int roll;
    char name[MAX_NAME];
    float marks;
} Student;

static void clear_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

static int read_int(const char *prompt, int *value) {
    printf("%s", prompt);
    if (scanf("%d", value) != 1) {
        clear_input();
        printf("Invalid number. Please try again.\n");
        return 0;
    }
    clear_input();
    return 1;
}

static int find_roll(int roll, Student *found) {
    FILE *fp = fopen(FILE_NAME, "r");
    Student s;
    if (!fp) return 0;

    while (fscanf(fp, "%d|%79[^|]|%f\n", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == roll) {
            if (found) *found = s;
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

static void add_student(void) {
    Student s;
    FILE *fp;

    if (!read_int("Enter roll number: ", &s.roll)) return;
    if (s.roll <= 0) {
        printf("Roll number must be positive.\n");
        return;
    }
    if (find_roll(s.roll, NULL)) {
        printf("A student with that roll number already exists.\n");
        return;
    }

    printf("Enter student name: ");
    if (!fgets(s.name, sizeof(s.name), stdin)) return;
    s.name[strcspn(s.name, "\n")] = '\0';
    if (s.name[0] == '\0' || strchr(s.name, '|')) {
        printf("Please enter a valid name (the | character is not allowed).\n");
        return;
    }

    printf("Enter marks (0-100): ");
    if (scanf("%f", &s.marks) != 1) {
        clear_input();
        printf("Invalid marks.\n");
        return;
    }
    clear_input();
    if (s.marks < 0 || s.marks > 100) {
        printf("Marks must be between 0 and 100.\n");
        return;
    }

    fp = fopen(FILE_NAME, "a");
    if (!fp) {
        perror("Could not open student file");
        return;
    }
    fprintf(fp, "%d|%s|%.2f\n", s.roll, s.name, s.marks);
    fclose(fp);
    printf("Student added successfully.\n");
}

static void list_students(void) {
    FILE *fp = fopen(FILE_NAME, "r");
    Student s;
    int count = 0;

    if (!fp) {
        printf("No student records yet. Add a student first.\n");
        return;
    }

    printf("\n%-10s %-25s %s\n", "Roll No.", "Name", "Marks");
    printf("------------------------------------------------\n");
    while (fscanf(fp, "%d|%79[^|]|%f\n", &s.roll, s.name, &s.marks) == 3) {
        printf("%-10d %-25s %.2f\n", s.roll, s.name, s.marks);
        count++;
    }
    fclose(fp);
    if (count == 0) printf("No student records found.\n");
    else printf("\nTotal students: %d\n", count);
}

static void search_student(void) {
    int roll;
    Student s;
    if (!read_int("Enter roll number to search: ", &roll)) return;

    if (find_roll(roll, &s)) {
        printf("\nStudent found:\nRoll number: %d\nName: %s\nMarks: %.2f\n",
               s.roll, s.name, s.marks);
    } else {
        printf("No student found with roll number %d.\n", roll);
    }
}

static void update_student(void) {
    int roll, updated = 0;
    Student s;
    FILE *in, *out;

    if (!read_int("Enter roll number to update: ", &roll)) return;
    in = fopen(FILE_NAME, "r");
    if (!in) {
        printf("No student records yet.\n");
        return;
    }
    out = fopen(TEMP_FILE, "w");
    if (!out) {
        perror("Could not create temporary file");
        fclose(in);
        return;
    }

    while (fscanf(in, "%d|%79[^|]|%f\n", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == roll) {
            printf("Current name: %s\nEnter new name: ", s.name);
            if (!fgets(s.name, sizeof(s.name), stdin)) {
                fclose(in); fclose(out); remove(TEMP_FILE); return;
            }
            s.name[strcspn(s.name, "\n")] = '\0';
            if (s.name[0] == '\0' || strchr(s.name, '|')) {
                printf("Invalid name. Update cancelled.\n");
                fclose(in); fclose(out); remove(TEMP_FILE); return;
            }
            printf("Enter new marks (0-100): ");
            if (scanf("%f", &s.marks) != 1 || s.marks < 0 || s.marks > 100) {
                clear_input();
                printf("Invalid marks. Update cancelled.\n");
                fclose(in); fclose(out); remove(TEMP_FILE); return;
            }
            clear_input();
            updated = 1;
        }
        fprintf(out, "%d|%s|%.2f\n", s.roll, s.name, s.marks);
    }

    fclose(in);
    fclose(out);
    if (updated) {
        remove(FILE_NAME);
        if (rename(TEMP_FILE, FILE_NAME) == 0)
            printf("Student record updated successfully.\n");
        else
            printf("Could not replace the original file.\n");
    } else {
        remove(TEMP_FILE);
        printf("Student not found.\n");
    }
}

static void delete_student(void) {
    int roll, deleted = 0;
    Student s;
    FILE *in, *out;

    if (!read_int("Enter roll number to delete: ", &roll)) return;
    in = fopen(FILE_NAME, "r");
    if (!in) {
        printf("No student records yet.\n");
        return;
    }
    out = fopen(TEMP_FILE, "w");
    if (!out) {
        perror("Could not create temporary file");
        fclose(in);
        return;
    }

    while (fscanf(in, "%d|%79[^|]|%f\n", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == roll) deleted = 1;
        else fprintf(out, "%d|%s|%.2f\n", s.roll, s.name, s.marks);
    }
    fclose(in);
    fclose(out);

    if (deleted) {
        remove(FILE_NAME);
        if (rename(TEMP_FILE, FILE_NAME) == 0)
            printf("Student record deleted successfully.\n");
        else
            printf("Could not replace the original file.\n");
    } else {
        remove(TEMP_FILE);
        printf("Student not found.\n");
    }
}

int main(void) {
    int choice;

    printf("=====================================\n");
    printf("      STUDENT MANAGEMENT SYSTEM\n");
    printf("=====================================\n");

    do {
        printf("\n1. Add student\n");
        printf("2. View all students\n");
        printf("3. Search student\n");
        printf("4. Update student\n");
        printf("5. Delete student\n");
        printf("0. Exit\n");

        if (!read_int("Enter your choice: ", &choice)) continue;

        switch (choice) {
            case 1: add_student(); break;
            case 2: list_students(); break;
            case 3: search_student(); break;
            case 4: update_student(); break;
            case 5: delete_student(); break;
            case 0: printf("Thank you for using the Student Management System!\n"); break;
            default: printf("Invalid choice. Select 0 to 5.\n");
        }
    } while (choice != 0);

    return 0;
}
