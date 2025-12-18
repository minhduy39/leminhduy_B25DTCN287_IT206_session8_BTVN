#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LEN 50

typedef struct {
    int id;
    char name[NAME_LEN];
    int age;
} Student;

/*
 * Thêm một sinh viên mới vào mảng students.
 *
 * Hàm kiểm tra xem ID của sinh viên mới đã tồn tại trong mảng hay chưa.
 * - Nếu ID đã tồn tại, hàm không thêm và trả về 0.
 * - Nếu ID chưa tồn tại, hàm thêm sinh viên vào mảng và trả về 1.
 *
 * Tham số:
 *   students  : mảng sinh viên hiện có.
 *   size      : con trỏ tới số lượng sinh viên hiện tại trong mảng.
 *   capacity  : sức chứa tối đa của mảng.
 *   newStudent: sinh viên mới cần thêm.
 *
 * Giá trị trả về:
 *   1 nếu thêm thành công, 0 nếu trùng ID hoặc đầy mảng.
 */
int addStudent(Student students[], int *size, int capacity, Student newStudent) {
    if (*size >= capacity) {
        // Mảng đã đầy
        return 0;
    }

    // Kiểm tra trùng ID
    for (int i = 0; i < *size; i++) {
        if (students[i].id == newStudent.id) {
            // Trùng ID, không thêm
            return 0;
        }
    }

    // Thêm sinh viên vào cuối mảng
    students[*size] = newStudent;
    (*size)++;
    return 1;
}

/*
 * Xóa sinh viên khỏi mảng dựa trên ID.
 *
 * Hàm tìm sinh viên có ID trùng với tham số studentId trong mảng.
 * - Nếu tìm thấy, dịch trái các phần tử phía sau để lấp khoảng trống,
 *   giảm size và trả về 1.
 * - Nếu không tìm thấy, không thay đổi mảng và trả về 0.
 *
 * Tham số:
 *   students : mảng sinh viên hiện có.
 *   size     : con trỏ tới số lượng sinh viên hiện tại trong mảng.
 *   studentId: ID của sinh viên cần xóa.
 *
 * Giá trị trả về:
 *   1 nếu xóa thành công, 0 nếu không tìm thấy ID.
 */
int deleteStudentById(Student students[], int *size, int studentId) {
    int index = -1;

    // Tìm vị trí sinh viên cần xóa
    for (int i = 0; i < *size; i++) {
        if (students[i].id == studentId) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        // Không tìm thấy
        return 0;
    }

    // Dịch các phần tử phía sau sang trái
    for (int i = index; i < *size - 1; i++) {
        students[i] = students[i + 1];
    }

    (*size)--;
    return 1;
}

void printStudents(const Student students[], int size) {
    printf("Danh sach sinh vien (size = %d):\n", size);
    for (int i = 0; i < size; i++) {
        printf("  ID: %d, Name: %s, Age: %d\n",
               students[i].id, students[i].name, students[i].age);
    }
    printf("\n");
}

/*
 * Khoi tao 10 sinh vien mau de test nhanh chuong trinh.
 *
 * Tham so:
 *   students: mang sinh vien.
 *   size    : con tro toi so luong sinh vien hien tai.
 *   capacity: suc chua toi da cua mang (de tranh tran mang).
 */
void initSampleStudents(Student students[], int *size, int capacity) {
    // Neu mang dang co du lieu thi khong khoi tao lai de tranh ghi de
    if (*size > 0) {
        printf("Mang da co du lieu, khong khoi tao mau de tranh mat du lieu hien co.\n");
        return;
    }

    Student samples[10] = {
        {1, "Nguyen Van A", 20},
        {2, "Tran Thi B", 21},
        {3, "Le Van C", 19},
        {4, "Pham Thi D", 22},
        {5, "Hoang Van E", 20},
        {6, "Vu Thi F", 23},
        {7, "Dang Van G", 18},
        {8, "Bui Thi H", 21},
        {9, "Do Van I", 20},
        {10, "Nguyen Thi J", 19}
    };

    int count = (capacity < 10) ? capacity : 10;
    for (int i = 0; i < count; i++) {
        students[i] = samples[i];
    }
    *size = count;

    printf("Da khoi tao %d sinh vien mau.\n", count);
}

/*
 * Chuong trinh chinh: hien thi menu va xu ly thao tac voi danh sach sinh vien.
 *
 * Menu lap lai lien tuc cho den khi nguoi dung chon thoat.
 * Cac chuc nang chinh:
 *   1. Khoi tao 10 sinh vien mau.
 *   2. Them sinh vien moi (su dung ham addStudent).
 *   3. Xoa sinh vien theo ID (su dung ham deleteStudentById).
 *   4. In danh sach sinh vien (su dung ham printStudents).
 *   0. Thoat chuong trinh.
 */
int main(void) {
    Student students[MAX_STUDENTS];
    int size = 0;      // So luong sinh vien dang co trong mang
    int choice;        // Lua chon menu cua nguoi dung

    do {
        // Hien thi menu de nguoi dung de dang lua chon
        printf("\n===== MENU QUAN LY SINH VIEN =====\n");
        printf("1. Khoi tao 10 sinh vien mau\n");
        printf("2. Them sinh vien moi\n");
        printf("3. Xoa sinh vien theo ID\n");
        printf("4. In danh sach sinh vien\n");
        printf("0. Thoat\n");
        printf("Moi ban chon: ");

        if (scanf("%d", &choice) != 1) {
            // Neu nhap khong phai so, thoat tranh vong lap vo han
            printf("Nhap khong hop le. Thoat chuong trinh.\n");
            break;
        }

        // Xoa ky tu xuong dong con lai trong buffer (neu co)
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            // bo qua
        }

        switch (choice) {
            case 1: {
                // Goi ham khoi tao 10 sinh vien mau
                initSampleStudents(students, &size, MAX_STUDENTS);
                break;
            }
            case 2: {
                // Them sinh vien moi
                Student newStudent;

                printf("Nhap ID: ");
                scanf("%d", &newStudent.id);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                    // bo qua
                }

                printf("Nhap ten: ");
                // Doc ca dong ten (co the co dau cach)
                fgets(newStudent.name, NAME_LEN, stdin);
                // Xoa ky tu xuong dong o cuoi neu co
                size_t len = strlen(newStudent.name);
                if (len > 0 && newStudent.name[len - 1] == '\n') {
                    newStudent.name[len - 1] = '\0';
                }

                printf("Nhap tuoi: ");
                scanf("%d", &newStudent.age);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                    // bo qua
                }

                // Su dung ham addStudent de them vao mang
                if (addStudent(students, &size, MAX_STUDENTS, newStudent)) {
                    printf("Them sinh vien thanh cong.\n");
                } else {
                    printf("Them sinh vien that bai (co the do trung ID hoac mang day).\n");
                }
                break;
            }
            case 3: {
                // Xoa sinh vien theo ID
                int id;
                printf("Nhap ID can xoa: ");
                scanf("%d", &id);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                    // bo qua
                }

                if (deleteStudentById(students, &size, id)) {
                    printf("Xoa sinh vien thanh cong.\n");
                } else {
                    printf("Khong tim thay sinh vien co ID %d.\n", id);
                }
                break;
            }
            case 4:
                // In danh sach sinh vien hien co
                printStudents(students, size);
                break;
            case 0:
                // Thoat chuong trinh
                printf("Dang thoat chuong trinh...\n");
                break;
            default:
                // Lua chon khong nam trong cac muc tren
                printf("Lua chon khong hop le, vui long thu lai.\n");
        }

    } while (choice != 0);

    return 0;
}