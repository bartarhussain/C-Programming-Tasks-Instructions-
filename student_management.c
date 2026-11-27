#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    float marks;
};

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main()
{
    int choice;

    do
    {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                printf("Program exited successfully.\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while(choice != 6);

    return 0;
}

// Add Student
void addStudent()
{
    struct Student s;
    FILE *fp;

    fp = fopen("students.dat", "ab");

    if(fp == NULL)
    {
        printf("File error!\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &s.id);

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter Student Age: ");
    scanf("%d", &s.age);

    printf("Enter Student Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(s), 1, fp);

    fclose(fp);

    printf("Student added successfully!\n");
}

// Display Students
void displayStudents()
{
    struct Student s;
    FILE *fp;

    fp = fopen("students.dat", "rb");

    if(fp == NULL)
    {
        printf("No student records found.\n");
        return;
    }

    printf("\n===== STUDENT RECORDS =====\n");

    while(fread(&s, sizeof(s), 1, fp) == 1)
    {
        printf("\nID: %d\n", s.id);
        printf("Name: %s\n", s.name);
        printf("Age: %d\n", s.age);
        printf("Marks: %.2f\n", s.marks);
    }

    fclose(fp);
}

// Search Student
void searchStudent()
{
    struct Student s;
    int id, found = 0;
    FILE *fp;

    fp = fopen("students.dat", "rb");

    if(fp == NULL)
    {
        printf("No student records found.\n");
        return;
    }

    printf("Enter Student ID to search: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp) == 1)
    {
        if(s.id == id)
        {
            printf("\nStudent Found!\n");
            printf("ID: %d\n", s.id);
            printf("Name: %s\n", s.name);
            printf("Age: %d\n", s.age);
            printf("Marks: %.2f\n", s.marks);

            found = 1;
            break;
        }
    }

    if(!found)
        printf("Student not found.\n");

    fclose(fp);
}

// Update Student
void updateStudent()
{
    struct Student s;
    int id, found = 0;
    FILE *fp;

    fp = fopen("students.dat", "rb+");

    if(fp == NULL)
    {
        printf("No student records found.\n");
        return;
    }

    printf("Enter Student ID to update: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp) == 1)
    {
        if(s.id == id)
        {
            printf("Enter New Name: ");
            scanf(" %49[^\n]", s.name);

            printf("Enter New Age: ");
            scanf("%d", &s.age);

            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -(long)sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            found = 1;
            printf("Student updated successfully!\n");
            break;
        }
    }

    if(!found)
        printf("Student not found.\n");

    fclose(fp);
}

// Delete Student
void deleteStudent()
{
    struct Student s;
    int id, found = 0;
    FILE *fp, *temp;

    fp = fopen("students.dat", "rb");

    if(fp == NULL)
    {
        printf("No student records found.\n");
        return;
    }

    temp = fopen("temp.dat", "wb");

    if(temp == NULL)
    {
        printf("File error!\n");
        fclose(fp);
        return;
    }

    printf("Enter Student ID to delete: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp) == 1)
    {
        if(s.id == id)
        {
            found = 1;
        }
        else
        {
            fwrite(&s, sizeof(s), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if(found)
    {
        remove("students.dat");
        rename("temp.dat", "students.dat");
        printf("Student deleted successfully!\n");
    }
    else
    {
        remove("temp.dat");
        printf("Student not found.\n");
    }
}
