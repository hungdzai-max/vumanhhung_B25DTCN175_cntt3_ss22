#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    char phoneNumber[15];
    char email[50];
} Contact;

void addContact(Contact contacts[], int *n) {
    printf("\n-- Them lien he moi --\n");

    printf("Nhap ten: ");
    fgets(contacts[*n].name, sizeof(contacts[*n].name), stdin);
    contacts[*n].name[strcspn(contacts[*n].name, "\n")] = '\0';

    printf("Nhap so dien thoai: ");
    fgets(contacts[*n].phoneNumber, sizeof(contacts[*n].phoneNumber), stdin);
    contacts[*n].phoneNumber[strcspn(contacts[*n].phoneNumber, "\n")] = '\0';

    printf("Nhap email: ");
    fgets(contacts[*n].email, sizeof(contacts[*n].email), stdin);
    contacts[*n].email[strcspn(contacts[*n].email, "\n")] = '\0';

    (*n)++;
    printf("Da them lien he thanh cong!\n");
}

void displayContacts(Contact contacts[], int n) {
    if (n == 0) {
        printf("\nDanh ba rong!\n");
        return;
    }

    printf("\n=== Danh sach lien he ===\n");
    for (int i = 0; i < n; i++) {
        printf("\nLien he %d:\n", i + 1);
        printf("Ten: %s\n", contacts[i].name);
        printf("So dien thoai: %s\n", contacts[i].phoneNumber);
        printf("Email: %s\n", contacts[i].email);
    }
}

void searchByName(Contact contacts[], int n) {
    if (n == 0) {
        printf("\nDanh ba rong!\n");
        return;
    }

    char keyword[50];
    printf("\nNhap ten can tim: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcasecmp(contacts[i].name, keyword) == 0) {
            printf("\n-- Ket qua tim kiem --\n");
            printf("Ten: %s\n", contacts[i].name);
            printf("SDT: %s\n", contacts[i].phoneNumber);
            printf("Email: %s\n", contacts[i].email);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Khong tim thay lien he!\n");
}

void deleteByName(Contact contacts[], int *n) {
    if (*n == 0) {
        printf("\nDanh ba rong!\n");
        return;
    }

    char keyword[50];
    printf("\nNhap ten muon xoa: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    int index = -1;
    for (int i = 0; i < *n; i++) {
        if (strcasecmp(contacts[i].name, keyword) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Khong tim thay lien he!\n");
        return;
    }

    
    for (int i = index; i < *n - 1; i++) {
        contacts[i] = contacts[i + 1];
    }

    (*n)--;
    printf("Da xoa lien he thanh cong!\n");
}

int main() {
    Contact contacts[100];
    int n = 0;
    int choice;

    do {
        printf("\n===== MENU DANH BA =====\n");
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                addContact(contacts, &n);
                break;
            case 2:
                displayContacts(contacts, n);
                break;
            case 3:
                searchByName(contacts, n);
                break;
            case 4:
                deleteByName(contacts, &n);
                break;
            case 0:
                printf("Thoat chuong trinh...\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 0);

    return 0;
}
