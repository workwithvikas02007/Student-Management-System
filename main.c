
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100

struct Student
{
    int roll;
    char name[50];
    int age;
    float marks;
};

// Function declarations
void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void calculateGrade();
void sortStudents();

int main()
{
    int choice;

    do
    {
        printf("\n\n====================================");
        printf("\n       STUDENT MANAGEMENT SYSTEM");
        printf("\n====================================");

        printf("\n1. Add Student");
        printf("\n2. View All Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Delete Student");
        printf("\n6. Calculate Grade");
        printf("\n7. Sort Students");
        printf("\n8. Exit");

        printf("\n\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input!");
            return 1;
        }

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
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
                calculateGrade();
                break;

            case 7:
                sortStudents();
                break;

            case 8:
                printf("\nThank You For Using Our System!");
                break;

            default:
                printf("\nInvalid Choice!");
        }

    } while (choice != 8);

    return 0;
}

// 1. Add Student
void addStudent()
{
    struct Student s;
    struct Student temp;
    FILE *fp;

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);

    if (s.roll <= 0)
    {
        printf("\nInvalid Roll Number!");
        return;
    }

    fp = fopen("students.dat", "rb");

    if (fp != NULL)
    {
        while (fread(&temp, sizeof(temp), 1, fp) == 1)
        {
            if (temp.roll == s.roll)
            {
                printf("\nRoll Number Already Exists!");
                fclose(fp);
                return;
            }
        }
        fclose(fp);
    }

    printf("Enter Name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter Age: ");
    scanf("%d", &s.age);

    printf("Enter Marks (0-100): ");
    scanf("%f", &s.marks);

    if (s.age <= 0 || s.marks < 0 || s.marks > 100)
    {
        printf("\nInvalid Age or Marks!");
        return;
    }

    fp = fopen("students.dat", "ab");

    if (fp == NULL)
    {
        printf("\nFile Error!");
        return;
    }

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("\nStudent Added Successfully!");
}

// 2. View Students
void viewStudents()
{
    struct Student s;
    FILE *fp;

    fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo Student Records Found!");
        return;
    }

    printf("\n========== STUDENT RECORDS ==========");

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        printf("\n\nRoll Number: %d", s.roll);
        printf("\nName: %s", s.name);
        printf("\nAge: %d", s.age);
        printf("\nMarks: %.2f", s.marks);
    }

    fclose(fp);
}

// 3. Search Student
void searchStudent()
{
    struct Student s;
    int roll, found = 0;

    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo Records Found!");
        return;
    }

    printf("\nEnter Roll Number: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.roll == roll)
        {
            printf("\nStudent Found!");
            printf("\nName: %s", s.name);
            printf("\nAge: %d", s.age);
            printf("\nMarks: %.2f", s.marks);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nStudent Not Found!");

    fclose(fp);
}

// 4. Update Student
void updateStudent()
{
    struct Student s;
    int roll, found = 0;

    FILE *fp = fopen("students.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL)
    {
        printf("\nFile Opening Error!");

        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);

        return;
    }

    printf("\nEnter Roll Number to Update: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.roll == roll)
        {
            printf("\nEnter New Name: ");
            scanf(" %49[^\n]", s.name);

            printf("Enter New Age: ");
            scanf("%d", &s.age);

            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            if (s.age <= 0 || s.marks < 0 || s.marks > 100)
            {
                printf("\nInvalid Details! Update Cancelled.");
                fclose(fp);
                fclose(temp);
                remove("temp.dat");
                return;
            }

            found = 1;
        }

        fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        if (remove("students.dat") == 0 &&
            rename("temp.dat", "students.dat") == 0)
            printf("\nStudent Updated Successfully!");
        else
            printf("\nFile Replacement Error!");
    }
    else
    {
        remove("temp.dat");
        printf("\nStudent Not Found!");
    }
}

// 5. Delete Student
void deleteStudent()
{
    struct Student s;
    int roll, found = 0;

    FILE *fp = fopen("students.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL)
    {
        printf("\nFile Opening Error!");

        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);

        return;
    }

    printf("\nEnter Roll Number to Delete: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.roll == roll)
        {
            found = 1;
            continue;
        }

        fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        if (remove("students.dat") == 0 &&
            rename("temp.dat", "students.dat") == 0)
            printf("\nStudent Deleted Successfully!");
        else
            printf("\nFile Replacement Error!");
    }
    else
    {
        remove("temp.dat");
        printf("\nStudent Not Found!");
    }
}

// 6. Calculate Grade
void calculateGrade()
{
    struct Student s;
    int roll, found = 0;
    char grade;

    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo Records Found!");
        return;
    }

    printf("\nEnter Roll Number: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.roll == roll)
        {
            if (s.marks >= 90)
                grade = 'A';
            else if (s.marks >= 75)
                grade = 'B';
            else if (s.marks >= 60)
                grade = 'C';
            else if (s.marks >= 40)
                grade = 'D';
            else
                grade = 'F';

            printf("\nStudent Name: %s", s.name);
            printf("\nMarks: %.2f", s.marks);
            printf("\nGrade: %c", grade);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nStudent Not Found!");

    fclose(fp);
}

// 7. Sort Students by Marks
void sortStudents()
{
    struct Student students[MAX_STUDENTS], temp;
    int count = 0;

    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo Records Found!");
        return;
    }

    while (count < MAX_STUDENTS &&
           fread(&students[count], sizeof(struct Student), 1, fp) == 1)
    {
        count++;
    }

    fclose(fp);

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (students[j].marks < students[j + 1].marks)
            {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    printf("\n===== STUDENTS SORTED BY MARKS =====");

    for (int i = 0; i < count; i++)
    {
        printf("\n\nRank: %d", i + 1);
        printf("\nRoll: %d", students[i].roll);
        printf("\nName: %s", students[i].name);
        printf("\nMarks: %.2f", students[i].marks);
    }
}
