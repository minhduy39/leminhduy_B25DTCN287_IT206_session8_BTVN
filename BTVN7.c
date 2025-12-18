#include <stdio.h>
#include <assert.h>
typedef struct {
    int id;
    char name[50];
    float gpa;
} Student;

/**
 * Sắp xếp danh sách sinh viên theo GPA giảm dần (Bubble Sort).
 */
void sortStudentsByGpaDesc(Student *students, int count) {
    if (students == NULL || count <= 1) return;

    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - 1 - i; ++j) {
            if (students[j].gpa < students[j + 1].gpa) {
                // Đổi chỗ nếu phần tử trước có GPA nhỏ hơn phần tử sau
                Student tmp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = tmp;
            }
        }
    }
}

/**
 * Helper: kiểm tra mảng đã sắp xếp giảm dần theo GPA.
 */
int isSortedDescByGpa(const Student *students, int count) {
    for (int i = 0; i < count - 1; ++i) {
        if (students[i].gpa < students[i + 1].gpa) {
            return 0; // sai
        }
    }
    return 1; // đúng
}

void test_equal_gpa() {
    Student arr[] = {
        {1, "A", 3.0f},
        {2, "B", 3.0f},
        {3, "C", 3.0f}
    };
    int n = sizeof(arr) / sizeof(arr[0]);

    sortStudentsByGpaDesc(arr, n);

    // Tất cả GPA bằng nhau -> vẫn là thứ tự hợp lệ
    assert(isSortedDescByGpa(arr, n));
}

void test_already_ascending() {
    // GPA đang tăng dần: 2.0, 3.0, 4.0 -> sau sắp xếp phải thành 4.0, 3.0, 2.0
    Student arr[] = {
        {1, "A", 2.0f},
        {2, "B", 3.0f},
        {3, "C", 4.0f}
    };
    int n = sizeof(arr) / sizeof(arr[0]);

    sortStudentsByGpaDesc(arr, n);

    assert(isSortedDescByGpa(arr, n));
    assert(arr[0].gpa == 4.0f);
    assert(arr[1].gpa == 3.0f);
    assert(arr[2].gpa == 2.0f);
}

void test_random_gpa() {
    Student arr[] = {
        {1, "A", 3.2f},
        {2, "B", 1.5f},
        {3, "C", 4.0f},
        {4, "D", 2.8f},
        {5, "E", 3.5f}
    };
    int n = sizeof(arr) / sizeof(arr[0]);

    sortStudentsByGpaDesc(arr, n);

    assert(isSortedDescByGpa(arr, n));
}

/**
 * Gọi tất cả test
 */
int main(void) {
    test_equal_gpa();
    test_already_ascending();
    test_random_gpa();

    printf("All sort tests passed.\n");
    return 0;
}