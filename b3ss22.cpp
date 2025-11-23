#include <stdio.h>
#include <string.h>

typedef struct {
    int ngay;
    int thang;
    int nam;
} Date;

typedef struct {
    char maSV[20];
    char hoTen[50];
    Date ngaySinh;
    char diaChi[100];
    char dienThoai[20];
} SinhVien;

void nhapDanhSach(SinhVien ds[], int *n) {
    printf("Nhap so luong sinh vien: ");
    scanf("%d", n);
    getchar();

    for (int i = 0; i < *n; i++) {
        printf("\n--- Sinh vien %d ---\n", i + 1);

        printf("Ma sinh vien: ");
        fgets(ds[i].maSV, 20, stdin);
        ds[i].maSV[strcspn(ds[i].maSV, "\n")] = '\0';

        printf("Ho va ten: ");
        fgets(ds[i].hoTen, 50, stdin);
        ds[i].hoTen[strcspn(ds[i].hoTen, "\n")] = '\0';

        printf("Ngay sinh (ngay thang nam): ");
        scanf("%d %d %d", &ds[i].ngaySinh.ngay, &ds[i].ngaySinh.thang, &ds[i].ngaySinh.nam);
        getchar();

        printf("Dia chi: ");
        fgets(ds[i].diaChi, 100, stdin);
        ds[i].diaChi[strcspn(ds[i].diaChi, "\n")] = '\0';

        printf("Dien thoai: ");
        fgets(ds[i].dienThoai, 20, stdin);
        ds[i].dienThoai[strcspn(ds[i].dienThoai, "\n")] = '\0';
    }
}

void hienThiDanhSach(SinhVien ds[], int n) {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("\n--- Sinh vien %d ---\n", i + 1);
        printf("Ma SV: %s\n", ds[i].maSV);
        printf("Ho ten: %s\n", ds[i].hoTen);
        printf("Ngay sinh: %02d/%02d/%04d\n",
               ds[i].ngaySinh.ngay, ds[i].ngaySinh.thang, ds[i].ngaySinh.nam);
        printf("Dia chi: %s\n", ds[i].diaChi);
        printf("Dien thoai: %s\n", ds[i].dienThoai);
    }
}

void themSinhVien(SinhVien ds[], int *n) {
    printf("\n--- Them sinh vien ---\n");

    printf("Ma sinh vien: ");
    fgets(ds[*n].maSV, 20, stdin);
    ds[*n].maSV[strcspn(ds[*n].maSV, "\n")] = '\0';

    printf("Ho ten: ");
    fgets(ds[*n].hoTen, 50, stdin);
    ds[*n].hoTen[strcspn(ds[*n].hoTen, "\n")] = '\0';

    printf("Ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &ds[*n].ngaySinh.ngay,
                     &ds[*n].ngaySinh.thang,
                     &ds[*n].ngaySinh.nam);
    getchar();

    printf("Dia chi: ");
    fgets(ds[*n].diaChi, 100, stdin);
    ds[*n].diaChi[strcspn(ds[*n].diaChi, "\n")] = '\0';

    printf("Dien thoai: ");
    fgets(ds[*n].dienThoai, 20, stdin);
    ds[*n].dienThoai[strcspn(ds[*n].dienThoai, "\n")] = '\0';

    (*n)++;
    printf("Da them sinh vien!\n");
}

int timViTri(SinhVien ds[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maSV, ma) == 0)
            return i;
    }
    return -1;
}

void xoaSinhVien(SinhVien ds[], int *n) {
    char ma[20];
    printf("Nhap ma sinh vien muon xoa: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int pos = timViTri(ds, *n, ma);

    if (pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++)
        ds[i] = ds[i + 1];

    (*n)--;
    printf("Da xoa sinh vien!\n");
}

void capNhatSinhVien(SinhVien ds[], int n) {
    char ma[20];
    printf("Nhap ma sinh vien muon cap nhat: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = '\0';

    int pos = timViTri(ds, n, ma);

    if (pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    printf("\n--- Cap nhat thong tin ---\n");

    printf("Ho ten moi: ");
    fgets(ds[pos].hoTen, 50, stdin);
    ds[pos].hoTen[strcspn(ds[pos].hoTen, "\n")] = '\0';

    printf("Ngay sinh moi (ngay thang nam): ");
    scanf("%d %d %d", &ds[pos].ngaySinh.ngay,
                     &ds[pos].ngaySinh.thang,
                     &ds[pos].ngaySinh.nam);
    getchar();

    printf("Dia chi moi: ");
    fgets(ds[pos].diaChi, 100, stdin);
    ds[pos].diaChi[strcspn(ds[pos].diaChi, "\n")] = '\0';

    printf("Dien thoai moi: ");
    fgets(ds[pos].dienThoai, 20, stdin);
    ds[pos].dienThoai[strcspn(ds[pos].dienThoai, "\n")] = '\0';

    printf("Da cap nhat thong tin!\n");
}

void sapXepTheoTen(SinhVien ds[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(ds[i].hoTen, ds[j].hoTen) > 0) {
                SinhVien temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Da sap xep danh sach theo ten (A-Z)!\n");
}

int main() {
    SinhVien ds[100];
    int n = 0, ch;

    do {
        printf("\n====== MENU ======\n");
        printf("1. Nhap danh sach sinh vien\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Them sinh vien\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat thong tin sinh vien\n");
        printf("6. Sap xep sinh vien theo ten (A-Z)\n");
        printf("7. Tim kiem sinh vien theo ma\n");
        printf("0. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &ch);
        getchar();

        switch (ch) {
            case 1: nhapDanhSach(ds, &n); break;
            case 2: hienThiDanhSach(ds, n); break;
            case 3: themSinhVien(ds, &n); break;
            case 4: xoaSinhVien(ds, &n); break;
            case 5: capNhatSinhVien(ds, n); break;
            case 6: sapXepTheoTen(ds, n); break;
            case 7: {
                char ma[20];
                printf("Nhap ma sinh vien can tim: ");
                fgets(ma, 20, stdin);
                ma[strcspn(ma, "\n")] = '\0';

                int pos = timViTri(ds, n, ma);
                if (pos == -1) printf("Khong tim thay sinh vien!\n");
                else {
                    printf("\n--- Thong tin sinh vien ---\n");
                    printf("Ma SV: %s\n", ds[pos].maSV);
                    printf("Ho ten: %s\n", ds[pos].hoTen);
                    printf("Ngay sinh: %02d/%02d/%04d\n",
                           ds[pos].ngaySinh.ngay, ds[pos].ngaySinh.thang, ds[pos].ngaySinh.nam);
                    printf("Dia chi: %s\n", ds[pos].diaChi);
                    printf("Dien thoai: %s\n", ds[pos].dienThoai);
                }
                break;
            }
            case 0:
                printf("Thoat chuong trinh...\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (ch != 0);

    return 0;
}

