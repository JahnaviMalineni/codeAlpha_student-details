#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct student {
    int roll;
    char name[50];
    int age;
    char course[50];
};

void addStudent() {
    FILE *fp = fopen("students.dat", "ab");
    struct student s;

    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);
    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);
    printf("Enter Age: ");
    scanf("%d", &s.age);
    printf("Enter Course: ");
    scanf(" %[^\n]", s.course);

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("✅ Student added successfully!\n\n");
}

void displayStudents() {
    FILE *fp = fopen("students.dat", "rb");
    struct student s;

    if (fp == NULL) {
        printf("No records found.\n\n");
        return;
    }

    printf("\n📋 Student Records:\n");
    while (fread(&s, sizeof(s), 1, fp)) {
        printf("Roll: %d | Name: %s | Age: %d | Course: %s\n",
               s.roll, s.name, s.age, s.course);
    }

    fclose(fp);
    printf("\n");
}

void searchStudent() {
    FILE *fp = fopen("students.dat", "rb");
    struct student s;
    int roll, found = 0;

    printf("Enter Roll Number to search: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.roll == roll) {
            printf("🔍 Found: Roll: %d | Name: %s | Age: %d | Course: %s\n",
                   s.roll, s.name, s.age, s.course);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("❌ Student not found.\n");

    fclose(fp);
    printf("\n");
}

void deleteStudent() {
    FILE *fp = fopen("students.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    struct student s;
    int roll, found = 0;

    printf("Enter Roll Number to delete: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.roll != roll) {
            fwrite(&s, sizeof(s), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        printf("🗑️ Student deleted successfully!\n");
    else
        printf("❌ Student not found.\n");

    printf("\n");
}

void updateStudent() {
    FILE *fp = fopen("students.dat", "rb+");
    struct student s;
    int roll, found = 0;

    printf("Enter Roll Number to update: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.roll == roll) {
            printf("Enter new Name: ");
            scanf(" %[^\n]", s.name);
            printf("Enter new Age: ");
            scanf("%d", &s.age);
            printf("Enter new Course: ");
            scanf(" %[^\n]", s.course);

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found)
        printf("✏️ Student updated successfully!\n");
    else
        printf("❌ Student not found.\n");

    printf("\n");
}

int main() {
    int choice;

    while (1) {
        printf("====== Student Management System ======\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Update Student\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: updateStudent(); break;
            case 6: exit(0);
            default: printf("Invalid choice!\n\n");
        }
    }

    return 0;
}