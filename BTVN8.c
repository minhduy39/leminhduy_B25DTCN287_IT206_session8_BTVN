#include <stdio.h>   // printf, scanf, fgets, fopen, fclose
#include <string.h>  // strlen, strcmp
#include <stdlib.h>  // exit
#include <locale.h>  // setlocale - hỗ trợ hiển thị tiếng Việt

// ================== CAU HINH CO BAN ==================
// Danh sach cac file lop duoc ho tro (giong Python: classA.txt, classB.txt, classC.txt).
const char *SUPPORTED_FILES[] = {
    "classA.txt",
    "classB.txt",
    "classC.txt"
};
const int SUPPORTED_FILES_COUNT = 3;

// Ham hien thi danh sach cac file lop hien co
void show_supported_files() {
    printf("Cac file lop hien co:\n");
    for (int i = 0; i < SUPPORTED_FILES_COUNT; i++) {
        printf("  - %s\n", SUPPORTED_FILES[i]);
    }
    printf("----------------------------------------\n");
}

// Ham kiem tra xem ten file co nam trong danh sach ho tro khong
// Tra ve 1 neu co, 0 neu khong
int is_supported_file(const char *filename) {
    for (int i = 0; i < SUPPORTED_FILES_COUNT; i++) {
        if (strcmp(filename, SUPPORTED_FILES[i]) == 0) {
            return 1; // tim thay trong danh sach
        }
    }
    return 0; // khong tim thay
}

// Ham doc du lieu tu 1 file lop cu the
void read_class_file(const char *filename) {
    /*
        Cac buoc xu ly:
        1. Mo file o che do "r" (chi doc).
        2. Neu mo khong duoc -> thong bao loi va return.
        3. Neu mo duoc:
           - Doc tung dong bang fgets.
           - In tung dong ra man hinh.
        4. Dong file sau khi doc xong.
    */

    // 1. Mo file
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        // 2. Neu mo khong duoc
        printf("[LOI] Khong the mo file '%s'. Hay kiem tra duong dan / ten file.\n", filename);
        return;
    }

    printf("\nDang doc du lieu tu file: %s\n", filename);
    printf("----------------------------------------\n");

    // 3. Doc tung dong trong file va in ra
    char buffer[1024]; // bo dem de chua moi dong (toi da 1023 ky tu + 1 ky tu '\0')
    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        // fgets doc toi da sizeof(buffer)-1 ky tu hoac toi khi gap '\n'
        // buffer se duoc ket thuc bang '\0'
        printf("%s", buffer);
    }

    printf("----------------------------------------\n");
    printf("Da doc xong du lieu.\n\n");

    // 4. Đóng file
    fclose(f);
}

int main() {
    /*
        Luong xu ly tong:
        1. In tieu de chuong trinh.
        2. Vong lap:
           - Hien thi danh sach file lop hien co.
           - Yeu cau nguoi dung nhap ten file.
           - Neu nguoi dung khong nhap gi (chi nhan Enter) -> yeu cau nhap lai.
           - Neu file khong nam trong danh sach ho tro -> canh bao nhe nhung van thu doc.
           - Goi read_class_file de doc file.
           - Hoi nguoi dung co muon doc tiep file khac khong (y/n).
           - Neu != 'y' -> thoat vong lap, ket thuc chuong trinh.
    */

    
    setlocale(LC_ALL, "");

    printf("=== CHUONG TRINH C DOC DU LIEU CAC LOP HOC ===\n\n");

    while (1) {
        char filename[256]; // bo dem cho ten file
        char choice[8];     // bo dem cho lua chon y/n

        // 1. Hien thi danh sach file lop
        show_supported_files();

        // 2. Nhap ten file tu nguoi dung
        printf("Nhap ten file lop can doc (vi du: classA.txt): ");

        // Su dung fgets de doc ca dong, an toan hon scanf("%s")
        if (fgets(filename, sizeof(filename), stdin) == NULL) {
            printf("[LOI] Khong doc duoc du lieu tu ban phim.\n");
            continue;
        }

        // Xoa ky tu xuong dong '\n' o cuoi (neu co)
        size_t len = strlen(filename);
        if (len > 0 && filename[len - 1] == '\n') {
            filename[len - 1] = '\0';
        }

        // Kiem tra nguoi dung co nhap rong hay khong
        if (strlen(filename) == 0) {
            printf("[CANH BAO] Ban chua nhap ten file. Vui long thu lai.\n\n");
            continue;
        }

        // 3. Canh bao neu file khong nam trong danh sach ho tro
        if (!is_supported_file(filename)) {
            printf(
                "[Luu Y] File ban nhap khong nam trong danh sach lop mac dinh.\n"
                "Neu ban chac chan da tao file do trong thu muc hien tai, chuong trinh van se thu doc.\n\n"
            );
        }

        // 4. Gọi hàm đọc file
        read_class_file(filename);

        // 5. Hoi nguoi dung co muon doc them file khac khong
        printf("Ban co muon doc them file khac? (y/n): ");
        if (fgets(choice, sizeof(choice), stdin) == NULL) {
            printf("[LOI] Khong doc duoc lua chon. Thoat chuong trinh.\n");
            break;
        }

        // Xoa '\n' o cuoi neu co
        len = strlen(choice);
        if (len > 0 && choice[len - 1] == '\n') {
            choice[len - 1] = '\0';
        }

        // Chi tiep tuc neu la 'y' hoac 'Y'
        if (!(choice[0] == 'y' || choice[0] == 'Y')) {
            printf("\nKet thuc chuong trinh. Tam biet!\n");
            break;
        }
    }

    return 0;
}