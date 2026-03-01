#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int age;
} Student;

void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main() {
    int choice;
    do {
        printf("\n--- Student Record Management ---\n");
        printf("1. Add Student\n2. View Students\n3. Search Student\n4. Update Student\n5. Delete Student\n6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: exit(0);
            default: printf("Invalid choice!\n");
        }
    } while(choice != 6);
    return 0;
}

void addStudent() {
    FILE *fptr = fopen("students.txt", "a");
    if(fptr == NULL) {
        printf("Error opening file!\n");
        return;
    }

    Student s;
    printf("Enter ID: ");
    scanf("%d", &s.id);
    printf("Enter Name: ");
    getchar(); // to consume newline
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0; // remove newline
    printf("Enter Age: ");
    scanf("%d", &s.age);

    fprintf(fptr, "%d,%s,%d\n", s.id, s.name, s.age);
    fclose(fptr);
    printf("Student added successfully!\n");
}

void viewStudents() {
    FILE *fptr = fopen("students.txt", "r");
    if(fptr == NULL) {
        printf("No records found.\n");
        return;
    }

    Student s;
    char line[100];
    printf("\nID\tName\tAge\n");
    printf("-----------------------\n");
    while(fgets(line, sizeof(line), fptr)) {
        sscanf(line, "%d,%49[^,],%d", &s.id, s.name, &s.age);
        printf("%d\t%s\t%d\n", s.id, s.name, s.age);
    }
    fclose(fptr);
}

void searchStudent() {
    int searchId;
    printf("Enter student ID to search: ");
    scanf("%d", &searchId);

    FILE *fptr = fopen("students.txt", "r");
    if(fptr == NULL) {
        printf("No records found.\n");
        return;
    }

    Student s;
    char line[100];
    int found = 0;
    while(fgets(line, sizeof(line), fptr)) {
        sscanf(line, "%d,%49[^,],%d", &s.id, s.name, &s.age);
        if(s.id == searchId) {
            printf("Student Found: ID=%d, Name=%s, Age=%d\n", s.id, s.name, s.age);
            found = 1;
            break;
        }
    }
    if(!found) printf("Student not found.\n");
    fclose(fptr);
}

void updateStudent() {
    int updateId;
    printf("Enter student ID to update: ");
    scanf("%d", &updateId);

    FILE *fptr = fopen("students.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if(fptr == NULL) {
        printf("No records found.\n");
        return;
    }

    Student s;
    char line[100];
    int found = 0;
    while(fgets(line, sizeof(line), fptr)) {
        sscanf(line, "%d,%49[^,],%d", &s.id, s.name, &s.age);
        if(s.id == updateId) {
            printf("Enter new Name: ");
            getchar();
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = 0;
            printf("Enter new Age: ");
            scanf("%d", &s.age);
            found = 1;
        }
        fprintf(temp, "%d,%s,%d\n", s.id, s.name, s.age);
    }

    fclose(fptr);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if(found) printf("Student updated successfully!\n");
    else printf("Student not found.\n");
}

void deleteStudent() {
    int deleteId;
    printf("Enter student ID to delete: ");
    scanf("%d", &deleteId);

    FILE *fptr = fopen("students.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if(fptr == NULL) {
        printf("No records found.\n");
        return;
    }

    Student s;
    char line[100];
    int found = 0;
    while(fgets(line, sizeof(line), fptr)) {
        sscanf(line, "%d,%49[^,],%d", &s.id, s.name, &s.age);
        if(s.id != deleteId) {
            fprintf(temp, "%d,%s,%d\n", s.id, s.name, s.age);
        } else {
            found = 1;
        }
    }

    fclose(fptr);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if(found) printf("Student deleted successfully!\n");
    else printf("Student not found.\n");
}