#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm lưu danh sách sinh viên vào file students.txt
void saveToFile(Student students[], int n) {
    FILE *f = fopen("students.txt", "w");
    if (f == NULL) {
        printf("Khong the mo file students.txt de ghi!\n");
        return;
    }

    // Ghi tiêu đề bảng
    fprintf(f, "%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    fprintf(f, "-----------------------------------------\n");

    // Ghi danh sách sinh viên
    for (int i = 0; i < n; i++) {
        fprintf(f, "%-5d %-20s %-5d %-5.2f\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }

    fclose(f);
    printf("Da luu danh sach sinh vien vao file students.txt\n");
}

int main() {
    // Khởi tạo sẵn 3 sinh viên
    Student students[3] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B",   19, 3.8},
        {3, "Le Van C",     21, 3.2}
    };

    int n = 3;

    // In tiêu đề bảng
    printf("%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("-----------------------------------------\n");

    // In danh sách sinh viên ra màn hình
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    // Lưu danh sách sinh viên vào file
    saveToFile(students, n);

    return 0;
}