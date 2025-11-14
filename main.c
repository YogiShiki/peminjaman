#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned int id;
    char nama[100];
    char merek[100];
    char model[100];
    unsigned int tahun;
    unsigned int jumlah;
} Alat;

typedef struct {
    char username[50];
    unsigned int idAlat;
    unsigned int jumlah;
} Pinjaman;

// ============= FUNCTION DECLARATION =============
void menuAdmin();
void menuUser(char username[]);
void lihatAlat();
void tambahAlat();
void hapusAlat();
void editAlat();
void pinjamAlat(char username[]);
void lihatPinjamanUser(char username[]);
void kembalikanAlat(char username[]);
void updateStok(int id, int perubahan);

// ============= LOGIN ADMIN =============
int loginAdmin() {
    char user[50], pass[50];
    char fileUser[50], filePass[50];

    printf("\n=== LOGIN ADMIN ===\n");
    printf("Username: "); scanf("%s", user);
    printf("Password: "); scanf("%s", pass);

    FILE *fp = fopen("admin.txt", "r");
    if (!fp) {
        printf("File admin.txt tidak ditemukan!\n");
        return 0;
    }

    fscanf(fp, "%[^,],%s", fileUser, filePass);
    fclose(fp);

    return strcmp(user, fileUser) == 0 && strcmp(pass, filePass) == 0;
}

// ============= LOGIN USER =============
int loginUser(char username[]) {
    char user[50], pass[50];
    char fileUser[50], filePass[50];

    printf("\n=== LOGIN USER ===\n");
    printf("Username: "); scanf("%s", user);
    printf("Password: "); scanf("%s", pass);

    FILE *fp = fopen("user.txt", "r");
    if (!fp) {
        printf("File user.txt tidak ditemukan!\n");
        return 0;
    }

    while (fscanf(fp, "%[^,],%s\n", fileUser, filePass) != EOF) {
        if (strcmp(user, fileUser) == 0 && strcmp(pass, filePass) == 0) {
            strcpy(username, user);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// ============= MENU ADMIN =============
void menuAdmin() {
    int pilih;

    do {
        printf("\n===== MENU ADMIN =====\n");
        printf("1. Lihat Data Alat\n");
        printf("2. Tambah Alat\n");
        printf("3. Edit Alat\n");
        printf("4. Hapus Alat\n");
        printf("0. Logout\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1: lihatAlat(); break;
            case 2: tambahAlat(); break;
            case 3: editAlat(); break;
            case 4: hapusAlat(); break;
        }
    } while (pilih != 0);
}

// ============= MENU USER =============
void menuUser(char username[]) {
    int pilih;

    do {
        printf("\n===== MENU USER (%s) =====\n", username);
        printf("1. Lihat Alat\n");
        printf("2. Pinjam Alat\n");
        printf("3. Lihat Pinjaman Saya\n");
        printf("4. Kembalikan Alat\n");
        printf("0. Logout\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1: lihatAlat(); break;
            case 2: pinjamAlat(username); break;
            case 3: lihatPinjamanUser(username); break;
            case 4: kembalikanAlat(username); break;
        }
    } while (pilih != 0);
}

// ============= LIHAT ALAT =============
void lihatAlat() {
    FILE *fp = fopen("alatlab.txt", "r");
    if (!fp) {
        printf("Belum ada alat.\n");
        return;
    }

    Alat a;
    printf("\n===== DATA ALAT =====\n");
    while (fscanf(fp, "%u,%[^,],%[^,],%[^,],%u,%u\n",
        &a.id, a.nama, a.merek, a.model, &a.tahun, &a.jumlah) != EOF) {

        printf("- ID %u | %s (%s %s) | Tahun %u | Stok %u\n",
            a.id, a.nama, a.merek, a.model, a.tahun, a.jumlah);
    }

    fclose(fp);
}

// ============= TAMBAH ALAT =============
void tambahAlat() {
    FILE *fp = fopen("alatlab.txt", "a");
    Alat a;

    printf("ID Alat: "); scanf("%u", &a.id);
    printf("Nama Alat: "); scanf("%s", a.nama);
    printf("Merek: "); scanf("%s", a.merek);
    printf("Model: "); scanf("%s", a.model);
    printf("Tahun Produksi: "); scanf("%u", &a.tahun);
    printf("Jumlah Unit: "); scanf("%u", &a.jumlah);

    fprintf(fp, "%u,%s,%s,%s,%u,%u\n",
        a.id, a.nama, a.merek, a.model, a.tahun, a.jumlah);

    fclose(fp);
    printf("Alat berhasil ditambahkan!\n");
}

// ============= EDIT ALAT =============
void editAlat() {
    FILE *fp = fopen("alatlab.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    unsigned int id;
    printf("Masukkan ID alat: ");
    scanf("%u", &id);

    Alat a;
    int found = 0;

    while (fscanf(fp, "%u,%[^,],%[^,],%[^,],%u,%u\n",
        &a.id, a.nama, a.merek, a.model, &a.tahun, &a.jumlah) != EOF) {

        if (a.id == id) {
            found = 1;

            printf("Nama baru: "); scanf("%s", a.nama);
            printf("Merek baru: "); scanf("%s", a.merek);
            printf("Model baru: "); scanf("%s", a.model);
            printf("Tahun baru: "); scanf("%u", &a.tahun);
            printf("Jumlah baru: "); scanf("%u", &a.jumlah);
        }

        fprintf(temp, "%u,%s,%s,%s,%u,%u\n",
            a.id, a.nama, a.merek, a.model, a.tahun, a.jumlah);
    }

    fclose(fp);
    fclose(temp);

    remove("alatlab.txt");
    rename("temp.txt", "alatlab.txt");

    if (found) printf("Data berhasil diedit!\n");
    else printf("ID tidak ditemukan!\n");
}

// ============= HAPUS ALAT =============
void hapusAlat() {
    FILE *fp = fopen("alatlab.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    unsigned int id;
    printf("ID alat yang akan dihapus: ");
    scanf("%u", &id);

    Alat a;
    int found = 0;

    while (fscanf(fp, "%u,%[^,],%[^,],%[^,],%u,%u\n",
        &a.id, a.nama, a.merek, a.model, &a.tahun, &a.jumlah) != EOF) {

        if (a.id == id) {
            found = 1;
            continue;
        }
        fprintf(temp, "%u,%s,%s,%s,%u,%u\n",
            a.id, a.nama, a.merek, a.model, a.tahun, a.jumlah);
    }

    fclose(fp);
    fclose(temp);

    remove("alatlab.txt");
    rename("temp.txt", "alatlab.txt");

    if (found) printf("Alat berhasil dihapus!\n");
    else printf("ID tidak ditemukan!\n");
}

// ============= PINJAM ALAT =============
void pinjamAlat(char username[]) {
    unsigned int id, jumlah;
    printf("ID alat yang dipinjam: ");
    scanf("%u", &id);
    printf("Jumlah: ");
    scanf("%u", &jumlah);

    updateStok(id, -jumlah);

    FILE *fp = fopen("pinjaman.txt", "a");
    fprintf(fp, "%s,%u,%u\n", username, id, jumlah);
    fclose(fp);

    printf("Peminjaman dicatat!\n");
}

// ============= LIHAT PINJAMAN USER =============
void lihatPinjamanUser(char username[]) {
    FILE *fp = fopen("pinjaman.txt", "r");

    if (!fp) {
        printf("Belum ada pinjaman.\n");
        return;
    }

    Pinjaman p;
    int found = 0;

    printf("\n===== LIST PINJAMAN =====\n");

    while (fscanf(fp, "%[^,],%u,%u\n",
        p.username, &p.idAlat, &p.jumlah) != EOF) {

        if (strcmp(username, p.username) == 0) {
            found = 1;
            printf("- ID %u | Jumlah: %u\n", p.idAlat, p.jumlah);
        }
    }

    if (!found) printf("Tidak ada pinjaman.\n");

    fclose(fp);
}

// ============= KEMBALIKAN ALAT =============
void kembalikanAlat(char username[]) {
    unsigned int id, jumlah;
    printf("ID alat dikembalikan: ");
    scanf("%u", &id);
    printf("Jumlah: ");
    scanf("%u", &jumlah);

    updateStok(id, jumlah);

    FILE *fp = fopen("pinjaman.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    Pinjaman p;

    while (fscanf(fp, "%[^,],%u,%u\n",
        p.username, &p.idAlat, &p.jumlah) != EOF) {

        if (!(strcmp(username,p.username)==0 && p.idAlat==id)) {
            fprintf(temp, "%s,%u,%u\n", p.username, p.idAlat, p.jumlah);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("pinjaman.txt");
    rename("temp.txt", "pinjaman.txt");

    printf("Alat berhasil dikembalikan!\n");
}

// ============= UPDATE STOK =============
void updateStok(int id, int perubahan) {
    FILE *fp = fopen("alatlab.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    Alat a;

    while (fscanf(fp, "%u,%[^,],%[^,],%[^,],%u,%u\n",
        &a.id, a.nama, a.merek, a.model, &a.tahun, &a.jumlah) != EOF) {

        if (a.id == id) {
            a.jumlah += perubahan;
        }

        fprintf(temp, "%u,%s,%s,%s,%u,%u\n",
            a.id, a.nama, a.merek, a.model, a.tahun, a.jumlah);
    }

    fclose(fp);
    fclose(temp);

    remove("alatlab.txt");
    rename("temp.txt", "alatlab.txt");
}

// ============= MAIN =============
int main() {
    int pilih;
    char username[50];

    do {
        printf("\n===== SISTEM PEMINJAMAN ALAT LAB =====\n");
        printf("1. Login Admin\n");
        printf("2. Login User\n");
        printf("0. Keluar\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        if (pilih == 1) {
            if (loginAdmin()) menuAdmin();
            else printf("Login gagal!\n");
        }
        else if (pilih == 2) {
            if (loginUser(username)) menuUser(username);
            else printf("Login gagal!\n");
        }
    } while (pilih != 0);

    return 0;
}
