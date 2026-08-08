#include <stdio.h>
#include <string.h>

struct Student
{
    int id;
    char name[50];
    int age;
    char gender[10];
    char course[30];
    float marks;
};

struct Student students[100];
int count = 0;

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void saveStudents();
int main()
{
    int choice;

    while (1)
    {
        printf("\n====================================\n");
        printf("      STUDENT MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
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
                printf("\nThank you for using Student Management System!\n");
                return 0;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}

void addStudent()
{
    int i;
    int newId;
    if (count >= 100)
    {
		printf("\nStudent limit reached!\n");
        printf("Maximum 100 students can be added.\n");
        return;
	}

    printf("\n========== ADD STUDENT ==========\n");

    printf("Enter Student ID: ");
    scanf("%d", &newId);

    // Check duplicate ID
    for (i = 0; i < count; i++)
    {
        if (students[i].id == newId)
        {
            printf("\nStudent ID already exists!\n");
            printf("Please use a different ID.\n");
            return;
        }
    }

    students[count].id = newId;

    printf("Enter Student Name: ");
    scanf(" %[^\n]", students[count].name);

    printf("Enter Age: ");
    scanf("%d", &students[count].age);

    printf("Enter Gender: ");
    scanf("%s", students[count].gender);

    printf("Enter Course: ");
    scanf(" %[^\n]", students[count].course);

    printf("Enter Marks: ");
    scanf("%f", &students[count].marks);

    count++;

    saveStudents();

    printf("\nStudent Added Successfully!\n");
}

void displayStudents()
{
    int i;

    if (count == 0)
    {
        printf("\nNo students found!\n");
        return;
    }

    printf("\n========== ALL STUDENTS ==========\n");

    for (i = 0; i < count; i++)
    {
        printf("\nStudent ID : %d", students[i].id);
        printf("\nName       : %s", students[i].name);
        printf("\nAge        : %d", students[i].age);
        printf("\nGender     : %s", students[i].gender);
        printf("\nCourse     : %s", students[i].course);
        printf("\nMarks      : %.2f", students[i].marks);
        printf("\nPercentage : %.2f%%", students[i].marks);
        if (students[i].marks >= 90)
{
    printf("\nGrade      : A+");
}
else if (students[i].marks >= 80)
{
    printf("\nGrade      : A");
}
else if (students[i].marks >= 70)
{
    printf("\nGrade      : B");
}
else if (students[i].marks >= 60)
{
    printf("\nGrade      : C");
}
else if (students[i].marks >= 50)
{
    printf("\nGrade      : p");
}
else
{
    printf("\nGrade      : F");
}

        printf("\n----------------------------------\n");
    }
}

void searchStudent()
{
    int id;
    int i;

    printf("\n========== SEARCH STUDENT ==========\n");

    printf("Enter Student ID: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (students[i].id == id)
        {
            printf("\nStudent Found!\n");

            printf("Student ID : %d\n", students[i].id);
            printf("Name       : %s\n", students[i].name);
            printf("Age        : %d\n", students[i].age);
            printf("Gender     : %s\n", students[i].gender);
            printf("Course     : %s\n", students[i].course);
            printf("Marks      : %.2f\n", students[i].marks);

            return;
        }
    }

    printf("\nStudent not found!\n");
}
void updateStudent()
{
    int id;
    int i;

    printf("\n========== UPDATE STUDENT ==========\n");

    printf("Enter Student ID: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (students[i].id == id)
        {
            printf("\nStudent Found!\n");

            printf("Enter New Name: ");
            scanf(" %[^\n]", students[i].name);

            printf("Enter New Age: ");
            scanf("%d", &students[i].age);

            printf("Enter New Gender: ");
            scanf("%s", students[i].gender);

            printf("Enter New Course: ");
            scanf(" %[^\n]", students[i].course);

            do
            {
                printf("Enter New Marks (0-100): ");
                scanf("%f", &students[i].marks);

                if (students[i].marks < 0 || students[i].marks > 100)
                {
                    printf("Invalid marks! Please enter marks between 0 and 100.\n");
                }

            } while (students[i].marks < 0 || students[i].marks > 100);

            saveStudents();

            printf("\nStudent Updated Successfully!\n");

            return;
        }
    }

    printf("\nStudent not found!\n");
}
void deleteStudent()
{
    int id;
    int i,j;
    int found = 0;

    printf("\n========== DELETE STUDENT ==========\n");

    printf("Enter Student ID: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (students[i].id == id)
        {
            found = 1;
            

            for (j = i; j < count - 1; j++)
            {
                students[j] = students[j + 1];
            }

            count--;

            printf("\nStudent Deleted Successfully!\n");

            break;
        }
    }

    if (found == 0)
    {
        printf("\nStudent not found!\n");
    }
}
void saveStudents()
{
    FILE *fp;

    fp = fopen("students.dat", "wb");

    if (fp == NULL)
    {
        printf("\nError opening file!\n");
        return;
    }

    fwrite(&count, sizeof(count), 1, fp);

    fwrite(students, sizeof(struct Student), count, fp);

    fclose(fp);
}

void loadStudents()
{
    FILE *fp;

    fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        return;
    }

    fread(&count, sizeof(count), 1, fp);

    fread(students, sizeof(struct Student), count, fp);

    fclose(fp);
}
