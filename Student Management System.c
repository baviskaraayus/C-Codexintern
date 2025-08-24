#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char name[50];
    int roll;
    float marks;
};

void addStudent(FILE *fp) {
    struct Student s;
    printf("Enter Name: ");
    scanf("%s", s.name);
    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);
    fwrite(&s, sizeof(struct Student), 1, fp);
    printf("Student added successfully!\n");
}

void displayStudents(FILE *fp) {
    struct Student s;
    rewind(fp);
    printf("\n--- Student Records ---\n");
    while (fread(&s, sizeof(struct Student), 1, fp)) {
        printf("Name: %s | Roll: %d | Marks: %.2f\n", s.name, s.roll, s.marks);
    }
}

void searchStudent(FILE *fp) {
    int roll;
    struct Student s;
    int found = 0;
    printf("Enter Roll Number to search: ");
    scanf("%d", &roll);
    rewind(fp);
    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.roll == roll) {
            printf("Found: Name: %s | Roll: %d | Marks: %.2f\n", s.name, s.roll, s.marks);
            found = 1;
            break;
        }
    }
    if (!found) printf("Student with roll %d not found.\n", roll);
}

int main() {
    FILE *fp = fopen("students.dat", "ab+");
    if (!fp) {
        printf("Error opening file!\n");
        return 1;
    }

    int choice;
    while (1) {
        printf("\n===== Student Management =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by Roll\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(fp); break;
            case 2: displayStudents(fp); break;
            case 3: searchStudent(fp); break;
            case 4: fclose(fp); printf("Exiting...\n"); exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}