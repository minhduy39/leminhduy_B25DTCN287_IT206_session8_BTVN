#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    float gpa;
} Student;

/**
 * Tính GPA trung bình của danh sách sinh viên.
 * @param students: con trỏ đến mảng Student
 * @param count: số lượng sinh viên
 * @return GPA trung bình (float). Trả về 0.0f nếu danh sách rỗng hoặc NULL.
 */
float calculateAverageGPA(const Student *students, int count) {
    if (students == NULL || count <= 0) {
        return 0.0f;
    }

    float total = 0.0f;
    for (int i = 0; i < count; ++i) {
        total += students[i].gpa;
    }

    return total / count;
}
int main(void) {
    Student students[10] = {
        {1, "Student 1", 2.1f},
        {2, "Student 2", 3.5f},
        {3, "Student 3", 1.8f},
        {4, "Student 4", 3.9f},
        {5, "Student 5", 2.7f},
        {6, "Student 6", 3.2f},
        {7, "Student 7", 0.9f},
        {8, "Student 8", 4.0f},
        {9, "Student 9", 2.4f},
        {10, "Student 10", 3.0f}
    };

    float avg = calculateAverageGPA(students, 10);
    printf("Average GPA = %.2f\n", avg);

    return 0;
}