#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

int main() {
    Student students[5];
    int n;

    // Nhập số lượng sinh viên
    do {
        printf("Nhap so luong sinh vien (1-5): ");
        scanf("%d", &n);
        if (n < 1 || n > 5) {
            printf("So luong khong hop le, vui long nhap lai!\n");
        }
    } while (n < 1 || n > 5);

    // Nhap thong tin tung sinh vien
    for (int i = 0; i < n; i++) {
        printf("\nSinh vien thu %d:\n", i + 1);

        printf("ID: ");
        scanf("%d", &students[i].id);

        printf("Ten: ");
        // %*c bo ky tu newline con lai tu lan nhap truoc
        scanf("%*c");                  
        fgets(students[i].name, sizeof(students[i].name), stdin);
        // Xoa ky tu newline o cuoi chuoi neu co
        int j = 0;
        while (students[i].name[j] != '\0') {
            if (students[i].name[j] == '\n') {
                students[i].name[j] = '\0';
                break;
            }
            j++;
        }

        printf("Tuoi: ");
        scanf("%d", &students[i].age);

        printf("GPA: ");
        scanf("%f", &students[i].gpa);
    }

    // In danh sach sinh vien
    printf("\n%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("---------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    return 0;
}