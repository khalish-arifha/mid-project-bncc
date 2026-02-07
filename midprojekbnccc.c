#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_QUEUE 100
#define MAX_STORAGE 1000
#define MAX_STACK 100
#define NAMA_FILE "gudang_data.txt"

typedef struct {
    int id;
    char nama_barang[50];
    int jumlah;
    char tanggal_pesan[20];
} Pesanan;

typedef struct {
    Pesanan data[MAX_QUEUE];
    int head;
    int tail;
    int count;
} Queue;

typedef struct {
    Pesanan data[MAX_STACK];
    int top;
} Stack;

void SortAscID();
void SortDescID();
void SortAscNama();
void SortDescNama();
void SortAscJumlah();
void SortDescJumlah();

Pesanan storage[MAX_STORAGE];
int storage_count = 0;
int next_id = 1;

int linearSearchByNama(char *nama_cari) {
    for (int i = 0; i < storage_count; i++) {
        if (strcmp(storage[i].nama_barang, nama_cari) == 0) {
            return i;
        }
    }
    return -1;
}

int binarySearchByID(int id_cari) {
    int left = 0, right = storage_count - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (storage[mid].id == id_cari) {
            return mid;
        }
        if (storage[mid].id < id_cari) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

void updateData(int index) {
    if (index < 0 || index >= storage_count) {
        printf("Error: Index tidak valid!\n");
        return;
    }

    printf("\n=== UPDATE DATA ===\n");
    printf("Data saat ini:\n");
    printf("ID: %d (tidak bisa diubah)\n", storage[index].id);
    printf("Nama Barang: %s\n", storage[index].nama_barang);
    printf("Jumlah: %d\n", storage[index].jumlah);
    printf("Tanggal: %s\n", storage[index].tanggal_pesan);

    printf("\nMasukkan data baru:\n");
    printf("Nama Barang [%s]: ", storage[index].nama_barang);
    char input[50];
    scanf(" %[^\n]", input);
    if (strlen(input) > 0) {
        strcpy(storage[index].nama_barang, input);
    }

    printf("Jumlah [%d]: ", storage[index].jumlah);
    char jumlah_str[10];
    scanf(" %[^\n]", jumlah_str);
    if (strlen(jumlah_str) > 0) {
        storage[index].jumlah = atoi(jumlah_str);
    }

    printf("Tanggal Pesan (DD-MM-YYYY) [%s]: ", storage[index].tanggal_pesan);
    scanf(" %[^\n]", input);
    if (strlen(input) > 0) {
        strcpy(storage[index].tanggal_pesan, input);
    }

    printf("\nData berhasil diperbarui!\n");
}

void menuSearchEdit() {
    if (storage_count == 0) {
        printf("\nStorage utama kosong. Tidak ada data untuk dicari.\n");
        return;
    }

    int pilihan_cari;
    printf("\n=== PENCARIAN DAN EDIT DATA ===\n");
    printf("Cari berdasarkan:\n");
    printf("1. ID\n");
    printf("2. Nama Barang\n");
    printf("Pilihan: ");
    scanf("%d", &pilihan_cari);

    int index_ditemukan = -1;

    if (pilihan_cari == 1) {

        int id_cari;
        printf("Masukkan ID yang dicari: ");
        scanf("%d", &id_cari);

        SortAscID();
        index_ditemukan = binarySearchByID(id_cari);
    }
    else if (pilihan_cari == 2) {

        char nama_cari[50];
        printf("Masukkan Nama Barang yang dicari: ");
        scanf(" %[^\n]", nama_cari);

        index_ditemukan = linearSearchByNama(nama_cari);
    }
    else {
        printf("Pilihan tidak valid!\n");
        return;
    }

    if (index_ditemukan == -1) {
        printf("\nData tidak ditemukan!\n");
        return;
    }

    printf("\n=== DATA DITEMUKAN ===\n");
    printf("ID: %d\n", storage[index_ditemukan].id);
    printf("Nama Barang: %s\n", storage[index_ditemukan].nama_barang);
    printf("Jumlah: %d\n", storage[index_ditemukan].jumlah);
    printf("Tanggal: %s\n", storage[index_ditemukan].tanggal_pesan);

    char pilihan_update;
    printf("\nApakah Anda ingin mengupdate data ini? (y/n): ");
    scanf(" %c", &pilihan_update);

    if (pilihan_update == 'y' || pilihan_update == 'Y') {
        updateData(index_ditemukan);
    }
}

int hitungTotalJumlah(int index) {
    if (index >= storage_count) {
        return 0;
    }
    return storage[index].jumlah + hitungTotalJumlah(index + 1);
}

int cariJumlahMaksimum(int index, int maks_sekarang) {
    if (index >= storage_count) {
        return maks_sekarang;
    }
    if (storage[index].jumlah > maks_sekarang) {
        maks_sekarang = storage[index].jumlah;
    }
    return cariJumlahMaksimum(index + 1, maks_sekarang);
}

int cariJumlahMinimum(int index, int min_sekarang) {
    if (index >= storage_count) {
        return min_sekarang;
    }
    if (storage[index].jumlah < min_sekarang) {
        min_sekarang = storage[index].jumlah;
    }
    return cariJumlahMinimum(index + 1, min_sekarang);
}

float hitungRataRata(int index, int total) {
    if (index >= storage_count) {
        if (storage_count == 0) return 0.0;
        return (float)total / storage_count;
    }
    return hitungRataRata(index + 1, total + storage[index].jumlah);
}

void menuLaporanStatistik() {
    if (storage_count == 0) {
        printf("\nStorage utama kosong. Tidak ada data untuk laporan.\n");
        return;
    }

    printf("\n=== LAPORAN STATISTIK GUDANG ===\n");
    printf("Jumlah data: %d\n\n", storage_count);

    int total_jumlah = hitungTotalJumlah(0);
    int maks_jumlah = cariJumlahMaksimum(0, storage[0].jumlah);
    int min_jumlah = cariJumlahMinimum(0, storage[0].jumlah);
    float rata_jumlah = hitungRataRata(0, 0);

    printf("Statistik Jumlah Barang:\n");
    printf("1. Total jumlah semua barang: %d\n", total_jumlah);
    printf("2. Jumlah maksimum dalam satu pesanan: %d\n", maks_jumlah);
    printf("3. Jumlah minimum dalam satu pesanan: %d\n", min_jumlah);
    printf("4. Rata-rata jumlah per pesanan: %.2f\n", rata_jumlah);

    printf("\nDistribusi Jumlah Barang:\n");
    printf("Jumlah < 10: ");
    int count_kecil = 0;
    for (int i = 0; i < storage_count; i++) {
        if (storage[i].jumlah < 10) count_kecil++;
    }
    printf("%d pesanan (%.1f%%)\n", count_kecil, (float)count_kecil/storage_count*100);

    printf("Jumlah 10-50: ");
    int count_sedang = 0;
    for (int i = 0; i < storage_count; i++) {
        if (storage[i].jumlah >= 10 && storage[i].jumlah <= 50) count_sedang++;
    }
    printf("%d pesanan (%.1f%%)\n", count_sedang, (float)count_sedang/storage_count*100);

    printf("Jumlah > 50: ");
    int count_besar = 0;
    for (int i = 0; i < storage_count; i++) {
        if (storage[i].jumlah > 50) count_besar++;
    }
    printf("%d pesanan (%.1f%%)\n", count_besar, (float)count_besar/storage_count*100);
}

void loadDataFromFile() {
    FILE *file = fopen(NAMA_FILE, "r");
    if (file == NULL) {
        printf("File data tidak ditemukan. Membuat file baru...\n");
        return;
    }

    printf("Memuat data dari file...\n");

    int count_loaded = 0;
    Pesanan temp;

    while (!feof(file) && storage_count < MAX_STORAGE) {
        if (fscanf(file, "%d,%[^,],%d,%s\n",
                  &temp.id,
                  temp.nama_barang,
                  &temp.jumlah,
                  temp.tanggal_pesan) == 4) {

            if (temp.id >= next_id) {
                next_id = temp.id + 1;
            }

            storage[storage_count] = temp;
            storage_count++;
            count_loaded++;
        }
    }

    fclose(file);
    printf("Data berhasil dimuat: %d pesanan\n", count_loaded);
}

void saveDataToFile() {
    FILE *file = fopen(NAMA_FILE, "w");
    if (file == NULL) {
        printf("Error: Gagal membuka file untuk penyimpanan!\n");
        return;
    }

    printf("Menyimpan data ke file...\n");

    for (int i = 0; i < storage_count; i++) {
        fprintf(file, "%d,%s,%d,%s\n",
                storage[i].id,
                storage[i].nama_barang,
                storage[i].jumlah,
                storage[i].tanggal_pesan);
    }

    fclose(file);
    printf("Data berhasil disimpan: %d pesanan\n", storage_count);
}

void initQueue(Queue *q) {
    q->head = 0;
    q->tail = -1;
    q->count = 0;
}

int isQueueFull(Queue *q) {
    return q->count == MAX_QUEUE;
}

int isQueueEmpty(Queue *q) {
    return q->count == 0;
}

void inputPesanan(Queue *q) {
    if (isQueueFull(q)) {
        printf("Error: Antrean penuh! Tidak dapat menambah data baru.\n");
        return;
    }

    Pesanan pesanan_baru;
    pesanan_baru.id = next_id++;

    printf("\n=== INPUT PESANAN BARU ===\n");
    printf("ID Pesanan: %d\n", pesanan_baru.id);

    printf("Nama Barang: ");
    scanf(" %[^\n]", pesanan_baru.nama_barang);

    printf("Jumlah: ");
    scanf("%d", &pesanan_baru.jumlah);

    printf("Tanggal Pesan (DD-MM-YYYY): ");
    scanf("%s", pesanan_baru.tanggal_pesan);

    q->tail = (q->tail + 1) % MAX_QUEUE;
    q->data[q->tail] = pesanan_baru;
    q->count++;

    printf("\nPesanan berhasil ditambahkan ke antrean!\n");
    printf("Posisi dalam antrean: %d\n", q->count);
}

void processPesanan(Queue *q) {
    if (isQueueEmpty(q)) {
        printf("Error: Antrean kosong! Tidak ada data untuk diproses.\n");
        return;
    }

    if (storage_count >= MAX_STORAGE) {
        printf("Error: Storage utama penuh!\n");
        return;
    }

    Pesanan pesanan_proses = q->data[q->head];

    printf("\n=== PROSES PESANAN ===\n");
    printf("ID Pesanan: %d\n", pesanan_proses.id);
    printf("Nama Barang: %s\n", pesanan_proses.nama_barang);
    printf("Jumlah: %d\n", pesanan_proses.jumlah);
    printf("Tanggal Pesan: %s\n", pesanan_proses.tanggal_pesan);
    printf("Posisi dalam antrean: 1 dari %d\n", q->count);

    char konfirmasi;
    printf("\nKonfirmasi pemindahan ke storage utama? (y/n): ");
    scanf(" %c", &konfirmasi);

    if (konfirmasi == 'y' || konfirmasi == 'Y') {
        storage[storage_count] = pesanan_proses;
        storage_count++;

        q->head = (q->head + 1) % MAX_QUEUE;
        q->count--;

        printf("Pesanan berhasil dipindahkan ke storage utama!\n");
        printf("Sisa antrean: %d pesanan\n", q->count);
    } else {
        printf("Pemrosesan dibatalkan.\n");
    }
}

void initStack(Stack *s) {
    s->top = -1;
}

int isStackFull(Stack *s) {
    return s->top == MAX_STACK - 1;
}

int isStackEmpty(Stack *s) {
    return s->top == -1;
}

void hapusDataDariStorage(Stack *s, int index_hapus) {
    if (index_hapus < 0 || index_hapus >= storage_count) {
        printf("Error: Index tidak valid!\n");
        return;
    }

    if (isStackFull(s)) {
        printf("Error: Tempat sampah penuh! Tidak dapat menghapus data.\n");
        return;
    }

    printf("\n=== DATA YANG AKAN DIHAPUS ===\n");
    printf("ID: %d\n", storage[index_hapus].id);
    printf("Nama Barang: %s\n", storage[index_hapus].nama_barang);
    printf("Jumlah: %d\n", storage[index_hapus].jumlah);
    printf("Tanggal: %s\n", storage[index_hapus].tanggal_pesan);

    char konfirmasi;
    printf("\nYakin ingin menghapus data ini? (y/n): ");
    scanf(" %c", &konfirmasi);

    if (konfirmasi == 'y' || konfirmasi == 'Y') {
        s->top++;
        s->data[s->top] = storage[index_hapus];

        for (int i = index_hapus; i < storage_count - 1; i++) {
            storage[i] = storage[i + 1];
        }
        storage_count--;

        printf("Data berhasil dihapus dan dipindahkan ke tempat sampah!\n");
    } else {
        printf("Penghapusan dibatalkan.\n");
    }
}

void restoreDataDariStack(Stack *s) {
    if (isStackEmpty(s)) {
        printf("Error: Tempat sampah kosong! Tidak ada data untuk dikembalikan.\n");
        return;
    }

    if (storage_count >= MAX_STORAGE) {
        printf("Error: Storage utama penuh! Tidak dapat mengembalikan data.\n");
        return;
    }

    Pesanan data_restore = s->data[s->top];

    printf("\n=== DATA YANG AKAN DIKEMBALIKAN ===\n");
    printf("ID: %d\n", data_restore.id);
    printf("Nama Barang: %s\n", data_restore.nama_barang);
    printf("Jumlah: %d\n", data_restore.jumlah);
    printf("Tanggal: %s\n", data_restore.tanggal_pesan);

    char konfirmasi;
    printf("\nYakin ingin mengembalikan data ini? (y/n): ");
    scanf(" %c", &konfirmasi);

    if (konfirmasi == 'y' || konfirmasi == 'Y') {
        storage[storage_count] = data_restore;
        storage_count++;

        s->top--;

        printf("Data berhasil dikembalikan ke storage utama!\n");
    } else {
        printf("Pengembalian data dibatalkan.\n");
    }
}

void menuHapusData(Stack *s) {
    if (storage_count == 0) {
        printf("\nStorage utama kosong. Tidak ada data untuk dihapus.\n");
        return;
    }

    printf("\n=== DATA DI STORAGE UTAMA ===\n");
    printf("%-3s %-5s %-20s %-10s %-15s\n", "No", "ID", "Nama Barang", "Jumlah", "Tanggal");
    printf("----------------------------------------------------------------\n");

    for (int i = 0; i < storage_count; i++) {
        printf("%-3d %-5d %-20s %-10d %-15s\n",
               i + 1,
               storage[i].id,
               storage[i].nama_barang,
               storage[i].jumlah,
               storage[i].tanggal_pesan);
    }

    int index_hapus;
    printf("\nMasukkan nomor data yang ingin dihapus (1-%d): ", storage_count);
    scanf("%d", &index_hapus);

    if (index_hapus < 1 || index_hapus > storage_count) {
        printf("Nomor tidak valid!\n");
        return;
    }

    hapusDataDariStorage(s, index_hapus - 1);
}

void SortAscID() {
    for (int i = 0; i < storage_count - 1; i++) {
        for (int j = 0; j < storage_count - i - 1; j++) {
            if (storage[j].id > storage[j + 1].id) {
                Pesanan temp = storage[j];
                storage[j] = storage[j + 1];
                storage[j + 1] = temp;
            }
        }
    }
}

void SortDescID() {
    for (int i = 0; i < storage_count - 1; i++) {
        for (int j = 0; j < storage_count - i - 1; j++) {
            if (storage[j].id < storage[j + 1].id) {
                Pesanan temp = storage[j];
                storage[j] = storage[j + 1];
                storage[j + 1] = temp;
            }
        }
    }
}

void SortAscNama() {
    for (int i = 0; i < storage_count - 1; i++) {
        for (int j = 0; j < storage_count - i - 1; j++) {
            if (strcmp(storage[j].nama_barang, storage[j + 1].nama_barang) > 0) {
                Pesanan temp = storage[j];
                storage[j] = storage[j + 1];
                storage[j + 1] = temp;
            }
        }
    }
}

void SortDescNama() {
    for (int i = 0; i < storage_count - 1; i++) {
        for (int j = 0; j < storage_count - i - 1; j++) {
            if (strcmp(storage[j].nama_barang, storage[j + 1].nama_barang) < 0) {
                Pesanan temp = storage[j];
                storage[j] = storage[j + 1];
                storage[j + 1] = temp;
            }
        }
    }
}

void SortAscJumlah() {
    for (int i = 0; i < storage_count - 1; i++) {
        for (int j = 0; j < storage_count - i - 1; j++) {
            if (storage[j].jumlah > storage[j + 1].jumlah) {
                Pesanan temp = storage[j];
                storage[j] = storage[j + 1];
                storage[j + 1] = temp;
            }
        }
    }
}

void SortDescJumlah() {
    for (int i = 0; i < storage_count - 1; i++) {
        for (int j = 0; j < storage_count - i - 1; j++) {
            if (storage[j].jumlah < storage[j + 1].jumlah) {
                Pesanan temp = storage[j];
                storage[j] = storage[j + 1];
                storage[j + 1] = temp;
            }
        }
    }
}

void tampilkanDataTerurut() {
    if (storage_count == 0) {
        printf("\nStorage utama kosong.\n");
        return;
    }

    int pilihan_sort, pilihan_order;

    printf("\n=== PILIHAN PENGURUTAN ===\n");
    printf("Urut berdasarkan:\n");
    printf("1. ID\n");
    printf("2. Nama Barang\n");
    printf("3. Jumlah\n");
    printf("Pilihan: ");
    scanf("%d", &pilihan_sort);

    printf("\nUrutan:\n");
    printf("1. Ascending\n");
    printf("2. Descending\n");
    printf("Pilihan: ");
    scanf("%d", &pilihan_order);

    switch(pilihan_sort) {
        case 1:
            if (pilihan_order == 1) {
                SortAscID();
                printf("\n=== DATA DIURUTKAN BERDASARKAN ID (ASCENDING) ===\n");
            } else {
                SortDescID();
                printf("\n=== DATA DIURUTKAN BERDASARKAN ID (DESCENDING) ===\n");
            }
            break;

        case 2:
            if (pilihan_order == 1) {
                SortAscNama();
                printf("\n=== DATA DIURUTKAN BERDASARKAN NAMA BARANG (ASCENDING) ===\n");
            } else {
                SortDescNama();
                printf("\n=== DATA DIURUTKAN BERDASARKAN NAMA BARANG (DESCENDING) ===\n");
            }
            break;

        case 3:
            if (pilihan_order == 1) {
                SortAscJumlah();
                printf("\n=== DATA DIURUTKAN BERDASARKAN JUMLAH (ASCENDING) ===\n");
            } else {
                SortDescJumlah();
                printf("\n=== DATA DIURUTKAN BERDASARKAN JUMLAH (DESCENDING) ===\n");
            }
            break;

        default:
            printf("Pilihan tidak valid!\n");
            return;
    }

    printf("Jumlah data: %d\n", storage_count);
    printf("\n%-5s %-20s %-10s %-15s\n", "ID", "Nama Barang", "Jumlah", "Tanggal");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < storage_count; i++) {
        printf("%-5d %-20s %-10d %-15s\n",
               storage[i].id,
               storage[i].nama_barang,
               storage[i].jumlah,
               storage[i].tanggal_pesan);
    }
}

void tampilkanStorage() {
    if (storage_count == 0) {
        printf("\nStorage utama kosong.\n");
        return;
    }

    printf("\n=== STORAGE UTAMA ===\n");
    printf("Jumlah pesanan dalam storage: %d\n", storage_count);
    printf("\n%-5s %-20s %-10s %-15s\n", "ID", "Nama Barang", "Jumlah", "Tanggal");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < storage_count; i++) {
        printf("%-5d %-20s %-10d %-15s\n",
               storage[i].id,
               storage[i].nama_barang,
               storage[i].jumlah,
               storage[i].tanggal_pesan);
    }
}

void tampilkanMenu() {
    printf("\n=== SISTEM GUDANG ===\n");
    printf("1. Input Pesanan Baru\n");
    printf("2. Proses Pesanan\n");
    printf("3. Tampilkan Storage Utama\n");
    printf("4. Hapus Data dari Storage\n");
    printf("5. Restore Data dari Stack\n");
    printf("6. Tampilkan Data Terurut\n");
    printf("7. Cari dan Edit Data\n");
    printf("8. Laporan Statistik\n");
    printf("9. Keluar dan Simpan\n");
    printf("Pilihan: ");
}

int main() {
    Queue antrean;
    Stack tempat_sampah;

    initQueue(&antrean);
    initStack(&tempat_sampah);
    loadDataFromFile();

    int pilihan;

    do {
        tampilkanMenu();
        scanf("%d", &pilihan);

        switch(pilihan) {
            case 1:
                inputPesanan(&antrean);
                break;
            case 2:
                processPesanan(&antrean);
                break;
            case 3:
                tampilkanStorage();
                break;
            case 4:
                menuHapusData(&tempat_sampah);
                break;
            case 5:
                restoreDataDariStack(&tempat_sampah);
                break;
            case 6:
                tampilkanDataTerurut();
                break;
            case 7:
                menuSearchEdit();
                break;
            case 8:
                menuLaporanStatistik();
                break;
            case 9:
                saveDataToFile();
                printf("Keluar dari program.\n");
                break;
            default:
                printf("Pilihan tidak valid!\n");
        }
    } while(pilihan != 9);

    return 0;
}
