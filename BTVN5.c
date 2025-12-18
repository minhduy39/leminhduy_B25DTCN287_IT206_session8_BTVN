#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm loại bỏ khoảng trắng thừa ở đầu và cuối chuỗi
void trim(char *s) {
    int start = 0;
    while (s[start] == ' ' || s[start] == '\t')
        start++;

    int end = strlen(s) - 1;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\n' || s[end] == '\r'))
        end--;

    s[end + 1] = '\0';

    if (start > 0) {
        memmove(s, s + start, end - start + 2);
    }
}

// Hàm đọc danh sách sinh viên từ file students.txt
int loadFromFile(Student students[], int maxStudents) {
    FILE *f = fopen("students.txt", "r");
    if (f == NULL) {
        printf("Khong the mo file students.txt de doc!\n");
        return 0;
    }

    char line[256];
    int count = 0;

    // Bỏ qua 2 dòng tiêu đề đầu tiên (nếu có)
    fgets(line, sizeof(line), f);
    fgets(line, sizeof(line), f);

    while (fgets(line, sizeof(line), f) != NULL && count < maxStudents) {
        int id, age;
        float gpa;
        char name[50];

        // Đọc theo định dạng bảng: ID  Name(with spaces)  Age  GPA
        if (sscanf(line, "%d %49[^0-9] %d %f", &id, name, &age, &gpa) == 4) {
            trim(name);
            students[count].id = id;
            strcpy(students[count].name, name);
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
    }

    fclose(f);
    return count;
}

/**
 * Tim sinh vien theo ID trong mang.
 *
 * @param students  Mang cac sinh vien.
 * @param n         So luong sinh vien trong mang.
 * @param id        Ma sinh vien can tim.
 * @return          Chi so (index) trong mang neu tim thay (0..n-1),
 *                  -1 neu khong tim thay hoac id am.
 */
int findStudentById(Student students[], int n, int id) {
    if (id < 0) {
        return -1;
    }

    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return i;
        }
    }

    return -1;
}

int main() {
    Student students[100];
    int n;

    // Đọc danh sách sinh viên từ file
    n = loadFromFile(students, 100);

    if (n == 0) {
        printf("Khong co sinh vien nao duoc doc tu file.\n");
        return 0;
    }

    // In tiêu đề bảng
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("-----------------------------------------\n");

    // In danh sách sinh viên
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    // ==== Test cases cho ham findStudentById ====
    printf("\n===== Test ham findStudentById =====\n");

    // Test 1: ID ton tai
    int existingId = students[0].id; // lay ID cua sinh vien dau tien lam test
    int index = findStudentById(students, n, existingId);
    printf("Test 1 - ID ton tai (%d): index = %d\n", existingId, index);

    // Test 2: ID khong ton tai
    int notExistId = 999999;
    index = findStudentById(students, n, notExistId);
    printf("Test 2 - ID khong ton tai (%d): index = %d\n", notExistId, index);

    // Test 3: ID am
    int negativeId = -5;
    index = findStudentById(students, n, negativeId);
    printf("Test 3 - ID am (%d): index = %d\n", negativeId, index);

    return 0;
}