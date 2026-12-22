#include <stdio.h>
#include <stdlib.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

int main() {
    struct Student s;
    int choice, search, found;
    FILE *fp;

    while (1) {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                fp = fopen("students.dat", "ab");

                if (fp == NULL) {
                    printf("File error!\n");
                    break;
                }

                printf("Enter Roll Number: ");
                scanf("%d", &s.roll);

                printf("Enter Name: ");
                scanf(" %49[^\n]", s.name);

                printf("Enter Marks: ");
                scanf("%f", &s.marks);

                fwrite(&s, sizeof(s), 1, fp);
                fclose(fp);

                printf("Student added successfully!\n");
                break;

            case 2:
                fp = fopen("students.dat", "rb");

                if (fp == NULL) {
                    printf("No records found!\n");
                    break;
                }

                printf("\n--- Student Records ---\n");

                while (fread(&s, sizeof(s), 1, fp)) {
                    printf("\nRoll Number: %d\n", s.roll);
                    printf("Name: %s\n", s.name);
                    printf("Marks: %.2f\n", s.marks);
                }

                fclose(fp);
                break;

            case 3:
                printf("Enter Roll Number to search: ");
                scanf("%d", &search);

                fp = fopen("students.dat", "rb");
                found = 0;

                if (fp == NULL) {
                    printf("No records found!\n");
                    break;
                }

                while (fread(&s, sizeof(s), 1, fp)) {
                    if (s.roll == search) {
                        printf("\nStudent Found!\n");
                        printf("Name: %s\n", s.name);
                        printf("Marks: %.2f\n", s.marks);
                        found = 1;
                        break;
                    }
                }

                if (!found)
                    printf("Student not found!\n");

                fclose(fp);
                break;

            case 4:
                printf("Thank you!\n");
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
