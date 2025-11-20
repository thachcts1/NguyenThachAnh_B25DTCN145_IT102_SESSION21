#include <stdio.h>
#include <string.h>

struct Product {
    char id[20];
    char name[50];
    float importPrice;
    float sellPrice;
    int quantity;
};

void inputProducts(struct Product products[], int *n, float *revenue) {
    printf("Nhap so luong san pham: ");
    scanf("%d", n);
    getchar();

    for (int i = 0; i < *n; i++) {
        printf("\n--- Nhap san pham %d ---\n", i + 1);
        printf("Ma san pham: ");
        fgets(products[i].id, sizeof(products[i].id), stdin);
        products[i].id[strcspn(products[i].id, "\n")] = 0;

        printf("Ten san pham: ");
        fgets(products[i].name, sizeof(products[i].name), stdin);
        products[i].name[strcspn(products[i].name, "\n")] = 0;

        printf("Gia nhap: ");
        scanf("%f", &products[i].importPrice);

        printf("Gia ban: ");
        scanf("%f", &products[i].sellPrice);

        printf("So luong: ");
        scanf("%d", &products[i].quantity);
        getchar();

        *revenue -= products[i].quantity * products[i].importPrice;
    }
}

void displayProducts(struct Product products[], int n) {
    if (n == 0) {
        printf("\nChua co san pham!\n");
        return;
    }

    printf("\n===== DANH SACH SAN PHAM =====\n");
    for (int i = 0; i < n; i++) {
        printf("\nSP %d:\n", i + 1);
        printf("Ma SP: %s\n", products[i].id);
        printf("Ten SP: %s\n", products[i].name);
        printf("Gia nhap: %.2f\n", products[i].importPrice);
        printf("Gia ban: %.2f\n", products[i].sellPrice);
        printf("So luong: %d\n", products[i].quantity);
    }
}

int findById(struct Product products[], int n, char id[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(products[i].id, id) == 0)
            return i;
    }
    return -1;
}

void importProduct(struct Product products[], int *n, float *revenue) {
    char id[20];
    printf("Nhap ma san pham: ");
    getchar();
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int index = findById(products, *n, id);
    int qty;
    float price;

    if (index != -1) {
        printf("Nhap so luong nhap: ");
        scanf("%d", &qty);

        *revenue -= qty * products[index].importPrice;
        products[index].quantity += qty;

        printf("Da cap nhat so luong!\n");
    } else {
        printf("San pham moi!\n");

        strcpy(products[*n].id, id);

        printf("Ten san pham: ");
        getchar();
        fgets(products[*n].name, sizeof(products[*n].name), stdin);
        products[*n].name[strcspn(products[*n].name, "\n")] = 0;

        printf("Gia nhap: ");
        scanf("%f", &products[*n].importPrice);

        printf("Gia ban: ");
        scanf("%f", &products[*n].sellPrice);

        printf("So luong: ");
        scanf("%d", &products[*n].quantity);

        *revenue -= products[*n].quantity * products[*n].importPrice;

        (*n)++;

        printf("Da them san pham moi!\n");
    }
}

void updateProduct(struct Product products[], int n) {
    char id[20];
    printf("Nhap ma san pham can cap nhat: ");
    getchar();
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int index = findById(products, n, id);
    if (index == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }

    printf("Nhap ten moi: ");
    fgets(products[index].name, sizeof(products[index].name), stdin);
    products[index].name[strcspn(products[index].name, "\n")] = 0;

    printf("Gia nhap moi: ");
    scanf("%f", &products[index].importPrice);

    printf("Gia ban moi: ");
    scanf("%f", &products[index].sellPrice);

    printf("So luong moi: ");
    scanf("%d", &products[index].quantity);

    printf("Cap nhat thanh cong!\n");
}

void sortProducts(struct Product products[], int n, int type) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            int cmp = products[j].sellPrice > products[j + 1].sellPrice;
            if ((type == 1 && cmp) || (type == 2 && !cmp)) {
                struct Product temp = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temp;
            }
        }
    }
}

void searchProduct(struct Product products[], int n) {
    char name[50];
    printf("Nhap ten san pham can tim: ");
    getchar();
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    printf("\nKet qua tim kiem:\n");

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(products[i].name, name) != NULL) {
            printf("\nMa: %s\nTen: %s\nGia ban: %.2f\nSo luong: %d\n",
                   products[i].id, products[i].name,
                   products[i].sellPrice, products[i].quantity);
            found = 1;
        }
    }

    if (!found) printf("Khong tim thay!\n");
}

void sellProduct(struct Product products[], int n, float *revenue) {
    char id[20];
    int qty;

    printf("Nhap ma san pham can ban: ");
    getchar();
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int index = findById(products, n, id);
    if (index == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }

    if (products[index].quantity == 0) {
        printf("Het hang!\n");
        return;
    }

    printf("Nhap so luong can ban: ");
    scanf("%d", &qty);

    if (qty > products[index].quantity) {
        printf("Khong du hang!\n");
        return;
    }

    products[index].quantity -= qty;
    *revenue += qty * products[index].sellPrice;

    printf("Ban thanh cong!\n");
}

int main() {
    struct Product products[100];
    int n = 0;

    float revenue = 0;

    int choice;

    while (1) {
        printf("\n===== MENU =====\n");
        printf("1. Nhap danh sach san pham\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Nhap san pham (cap nhat so luong neu ton tai)\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep theo gia (1: tang, 2: giam)\n");
        printf("6. Tim kiem san pham theo ten\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: inputProducts(products, &n, &revenue); break;
            case 2: displayProducts(products, n); break;
            case 3: importProduct(products, &n, &revenue); break;
            case 4: updateProduct(products, n); break;
            case 5:
                printf("1. Tang\n2. Giam\n");
                int type;
                scanf("%d", &type);
                sortProducts(products, n, type);
                break;
            case 6: searchProduct(products, n); break;
            case 7: sellProduct(products, n, &revenue); break;
            case 8:
                printf("Doanh thu hien tai: %.2f\n", revenue);
                break;
            case 9:
                printf("Thoat chuong trinh...\n");
                return 0;
            default:
                printf("Lua chon khong hop le!\n");
        }
    }

    return 0;
}

