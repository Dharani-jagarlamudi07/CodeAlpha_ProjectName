#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    char grade[10];
};

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main() {
    int choice;
    
    while (1) {
        printf("\n===== Student Management System =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: 
                printf("Exiting program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void addStudent() {
    FILE *fp = fopen("students.txt", "a");
    struct Student s;

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &s.id);

    getchar();

    printf("Enter Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0'; 

    printf("Enter Age: ");
    scanf("%d", &s.age);

    printf("Enter Grade: ");
    scanf("%s", s.grade);

    fprintf(fp, "%d %s %d %s\n", s.id, s.name, s.age, s.grade);
    fclose(fp);

    printf("Student added successfully!\n");
}

void displayStudents() {
    FILE *fp = fopen("students.txt", "r");
    struct Student s;
    int count = 0;

    if (fp == NULL) {
        printf("No student records found!\n");
        return;
    }

    printf("\n--- All Student Records ---\n");
    while (fscanf(fp, "%d %s %d %s", &s.id, s.name, &s.age, s.grade) != EOF) {
        printf("\nID: %d\n", s.id);
        printf("Name: %s\n", s.name);
        printf("Age: %d\n", s.age);
        printf("Grade: %s\n", s.grade);
        printf("-------------------------\n");
        count++;
    }

    if (count == 0)
        printf("No records to display.\n");

    fclose(fp);
}

void searchStudent() {
    FILE *fp = fopen("students.txt", "r");
    struct Student s;
    int id, found = 0;

    if (fp == NULL) {
        printf("No student records found!\n");
        return;
    }

    printf("Enter Student ID to search: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %d %s", &s.id, s.name, &s.age, s.grade) != EOF) {
        if (s.id == id) {
            printf("\n--- Student Found ---\n");
            printf("ID: %d\n", s.id);
            printf("Name: %s\n", s.name);
            printf("Age: %d\n", s.age);
            printf("Grade: %s\n", s.grade);
            printf("-------------------------\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student with ID %d not found.\n", id);

    fclose(fp);
}

void updateStudent() {
    FILE *fp = fopen("students.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Student s;
    int id, found = 0;

    if (fp == NULL) {
        printf("No student records found!\n");
        return;
    }

    printf("Enter Student ID to update: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %d %s", &s.id, s.name, &s.age, s.grade) != EOF) {
        if (s.id == id) {
            printf("Enter new Name: ");
            scanf(" %[^\n]", s.name);
            printf("Enter new Age: ");
            scanf("%d", &s.age);
            printf("Enter new Grade: ");
            scanf("%s", s.grade);
            found = 1;
        }
        fprintf(temp, "%d %s %d %s\n", s.id, s.name, s.age, s.grade);
    }
    fclose(fp);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        printf("Student record updated successfully!\n");
    else
        printf("Student ID not found!\n");
}

void deleteStudent() {
    FILE *fp = fopen("students.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Student s;
    int id, found = 0;

    if (fp == NULL) {
        printf("No student records found!\n");
        return;
    }

    printf("Enter Student ID to delete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %d %s", &s.id, s.name, &s.age, s.grade) != EOF) {
        if (s.id != id)
            fprintf(temp, "%d %s %d %s\n", s.id, s.name, s.age, s.grade);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        printf("Student record deleted successfully!\n");
    else
        printf("Student ID not found!\n");
}