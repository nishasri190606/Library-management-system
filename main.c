#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUBJECTS 3

// Bitwise flags
#define PASS 1
#define FAIL 2
#define DISTINCTION 4

// Structure definition
typedef struct {
    char name[50];
    int roll;
    int marks[SUBJECTS];
    int flag;
} Student;

// Function to calculate average using pointer
float calculateAverage(Student *s) {
    int sum = 0;

    for(int i = 0; i < SUBJECTS; i++) {
        sum += s->marks[i];
    }

    return (float)sum / SUBJECTS;
}

// Set pass/fail/distinction flag
void setResultFlag(Student *s) {

    float avg = calculateAverage(s);

    if(avg >= 75)
        s->flag = DISTINCTION;
    else if(avg >= 40)
        s->flag = PASS;
    else
        s->flag = FAIL;
}

// Display student details
void displayStudents(Student *students, int n) {

    printf("\n----- Student Performance -----\n");

    for(int i = 0; i < n; i++) {

        printf("\nName       : %s", students[i].name);
        printf("\nRoll No    : %d", students[i].roll);

        printf("\nMarks      : ");
        for(int j = 0; j < SUBJECTS; j++) {
            printf("%d ", students[i].marks[j]);
        }

        float avg = calculateAverage(&students[i]);
        printf("\nAverage    : %.2f", avg);

        if(students[i].flag & DISTINCTION)
            printf("\nResult     : Distinction\n");
        else if(students[i].flag & PASS)
            printf("\nResult     : Pass\n");
        else
            printf("\nResult     : Fail\n");
    }
}

// Find class topper
void findTopper(Student *students, int n) {

    float maxAvg = 0;
    int index = 0;

    for(int i = 0; i < n; i++) {

        float avg = calculateAverage(&students[i]);

        if(avg > maxAvg) {
            maxAvg = avg;
            index = i;
        }
    }

    printf("\n----- Class Topper -----\n");
    printf("Name    : %s\n", students[index].name);
    printf("Roll No : %d\n", students[index].roll);
    printf("Average : %.2f\n", maxAvg);
}

// Subject-wise performance
void subjectWisePerformance(Student *students, int n) {

    printf("\n----- Subject Wise Average -----\n");

    for(int i = 0; i < SUBJECTS; i++) {

        int total = 0;

        for(int j = 0; j < n; j++) {
            total += students[j].marks[i];
        }

        printf("Subject %d Average = %.2f\n", i + 1, (float)total / n);
    }
}

int main() {

    int n = 3;

    // Dynamic memory allocation
    Student *students = (Student*) malloc(n * sizeof(Student));

    // Predefined student data
    strcpy(students[0].name, "Arun");
    students[0].roll = 101;
    students[0].marks[0] = 80;
    students[0].marks[1] = 75;
    students[0].marks[2] = 90;

    strcpy(students[1].name, "Priya");
    students[1].roll = 102;
    students[1].marks[0] = 65;
    students[1].marks[1] = 70;
    students[1].marks[2] = 60;

    strcpy(students[2].name, "Karthik");
    students[2].roll = 103;
    students[2].marks[0] = 85;
    students[2].marks[1] = 88;
    students[2].marks[2] = 92;

    // Set result flags
    for(int i = 0; i < n; i++) {
        setResultFlag(&students[i]);
    }

    displayStudents(students, n);
    findTopper(students, n);
    subjectWisePerformance(students, n);

    free(students);

    return 0;
}
