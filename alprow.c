#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_DATA 100
#define MOTOR 1
#define MOBIL 2
#define TRUCK 3

typedef struct {
    char plat[20];
    int jenis, slot;
    time_t waktuMasuk;
} Kendaraan;

// Data tiap jenis kendaraan (indeks 1 = motor, 2 = mobil, 3 = truck)
const char  *namaJenis[]  = {"", "Motor", "Mobil", "Truck"};
const int    kapasitas[]  = {0, 10, 5, 0};
const double tarifDasar[] = {0, 5000, 10000, 20000};
const int    periodeJam[] = {1, 48, 48, 24};
const double diskonPer[]  = {0, 0.02, 0.015, 0.025};
const double diskonMaks[] = {0, 0.20, 0.20, 0.10};

Kendaraan data[MAX_DATA];
int jumlahData = 0;
int slotTerisi[3][11] = {0};   // [jenis][nomor slot]

// Membaca angka dengan validasi agar program tidak macet
int bacaInt() {
    int x, c;
    while (scanf("%d", &x) != 1) {
        while ((c = getchar()) != '\n' && c != EOF);
        printf("Input harus angka: ");
    }
    return x;
}

// Format plat: huruf (maks 3) + angka (1-4) + huruf (maks 3)
int platValid(const char p[]) {
    int i = 0, awal = 0, angka = 0, akhir = 0;

    while (isalpha((unsigned char)p[i])) { awal++;  i++; }
    while (isdigit((unsigned char)p[i])) { angka++; i++; }
    while (isalpha((unsigned char)p[i])) { akhir++; i++; }

    return p[i] == '\0' && awal <= 3 && angka >= 1 && angka <= 4 && akhir <= 3;
}

// Membaca plat, ubah ke huruf besar, lalu validasi (1 = valid)
int bacaPlat(char plat[]) {
    scanf(" %19s", plat);
    for (int i = 0; plat[i]; i++)
        plat[i] = toupper((unsigned char)plat[i]);

    if (!platValid(plat)) {
        printf("Format plat tidak valid! Contoh: DK1234AB\n");
        return 0;
    }
    return 1;
}

// Linear Search berdasarkan nomor plat
int cariKendaraan(const char plat[]) {
    for (int i = 0; i < jumlahData; i++)
        if (strcmp(data[i].plat, plat) == 0)
            return i;
    return -1;
}

void tampilData(const Kendaraan *k) {
    printf("Plat: %s | Jenis: %s | ", k->plat, namaJenis[k->jenis]);
    if (k->jenis == TRUCK) printf("Tempat: Area kendaraan besar\n");
    else                   printf("Slot: %d\n", k->slot);
    printf("Waktu masuk: %s", ctime(&k->waktuMasuk));
}

// Mencetak tiket parkir dengan barcode (simulasi tampilan)
void cetakTiket(const Kendaraan *k) {
    // Kode tiket 5 digit dari plat dan waktu masuk
    unsigned long h = (unsigned long)k->waktuMasuk;
    for (int i = 0; k->plat[i]; i++) h = h * 31 + k->plat[i];

    char kode[6];
    sprintf(kode, "%05lu", h % 100000);

    printf("\n+------------------------------+\n");
    printf("|         TIKET PARKIR         |\n");
    printf("+------------------------------+\n");
    printf("Plat  : %s\n", k->plat);
    printf("Jenis : %s\n", namaJenis[k->jenis]);
    if (k->jenis == TRUCK) printf("Tempat: Area kendaraan besar\n");
    else                   printf("Slot  : %d\n", k->slot);
    printf("Masuk : %s", ctime(&k->waktuMasuk));
    printf("Kode  : %s\n\n", kode);

    // Barcode: tiap digit = 4 bit, bit 1 = batang tebal, bit 0 = batang tipis
    for (int baris = 0; baris < 3; baris++) {
        printf(" ");
        for (int d = 0; d < 5; d++)
            for (int b = 3; b >= 0; b--)
                printf((((kode[d] - '0') >> b) & 1) ? "### " : "# ");
        printf("\n");
    }
    printf("+------------------------------+\n");
}

void kendaraanMasuk() {
    Kendaraan k;

    if (jumlahData >= MAX_DATA) {
        printf("\nKapasitas data penuh!\n");
        return;
    }

    printf("\n=== KENDARAAN MASUK ===\nNomor plat: ");
    if (!bacaPlat(k.plat)) return;
    if (cariKendaraan(k.plat) != -1) {
        printf("Kendaraan sudah terdaftar!\n");
        return;
    }

    printf("1. Motor  2. Mobil  3. Truck\nPilih jenis: ");
    k.jenis = bacaInt();

    if (k.jenis == TRUCK) {
        printf("Area 1 are cukup untuk truck ini? (1=Ya, 0=Tidak): ");
        if (bacaInt() != 1) {
            printf("Kendaraan tidak dapat masuk!\n");
            return;
        }
        k.slot = 0;
    } else if (k.jenis == MOTOR || k.jenis == MOBIL) {
        printf("Slot tersedia: ");
        for (int i = 1; i <= kapasitas[k.jenis]; i++)
            if (!slotTerisi[k.jenis][i]) printf("%d ", i);

        printf("\nPilih slot: ");
        k.slot = bacaInt();
        if (k.slot < 1 || k.slot > kapasitas[k.jenis] ||
            slotTerisi[k.jenis][k.slot]) {
            printf("Slot tidak tersedia!\n");
            return;
        }
        slotTerisi[k.jenis][k.slot] = 1;
    } else {
        printf("Jenis kendaraan tidak valid!\n");
        return;
    }

    k.waktuMasuk = time(NULL);
    data[jumlahData++] = k;

    printf("\nKendaraan berhasil dicatat!\n");
    cetakTiket(&k);
}

// Bubble Sort berdasarkan waktu masuk (berhenti lebih awal jika sudah urut)
void urutkanKendaraan() {
    for (int i = 0; i < jumlahData - 1; i++) {
        int tukar = 0;
        for (int j = 0; j < jumlahData - i - 1; j++) {
            if (data[j].waktuMasuk > data[j + 1].waktuMasuk) {
                Kendaraan temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
                tukar = 1;
            }
        }
        if (!tukar) break;
    }
}

void tampilkanKendaraan() {
    printf("\n=== DATA KENDARAAN PARKIR ===\n");
    if (jumlahData == 0) {
        printf("Belum ada kendaraan yang parkir.\n");
        return;
    }
    for (int i = 0; i < jumlahData; i++) {
        printf("\n%d. ", i + 1);
        tampilData(&data[i]);
    }
}

// Biaya = durasi/24 x tarif, dikurangi diskon (maksimal sesuai jenis)
double hitungBiaya(int jenis, double durasi) {
    double diskon = (int)(durasi / periodeJam[jenis]) * diskonPer[jenis];
    if (diskon > diskonMaks[jenis]) diskon = diskonMaks[jenis];
    return durasi / 24.0 * tarifDasar[jenis] * (1.0 - diskon);
}

void kendaraanKeluar() {
    char plat[20];

    printf("\n=== KENDARAAN KELUAR ===\nNomor plat: ");
    if (!bacaPlat(plat)) return;

    int pos = cariKendaraan(plat);
    if (pos == -1) {
        printf("Data kendaraan tidak ditemukan!\n");
        return;
    }

    Kendaraan k = data[pos];
    double durasi = difftime(time(NULL), k.waktuMasuk) / 3600.0;

    printf("\n=== RINCIAN PEMBAYARAN ===\n");
    printf("Plat: %s | Jenis: %s\n", k.plat, namaJenis[k.jenis]);
    printf("Durasi parkir: %.2f jam\n", durasi);
    printf("Total pembayaran: Rp%.2f\n", hitungBiaya(k.jenis, durasi));

    if (k.jenis != TRUCK) slotTerisi[k.jenis][k.slot] = 0;   // bebaskan slot

    for (int i = pos; i < jumlahData - 1; i++)               // hapus data aktif
        data[i] = data[i + 1];
    jumlahData--;

    printf("\nTransaksi selesai. Kendaraan telah keluar.\n");
}

int main() {
    int menu;
    char plat[20];

    do {
        printf("\n================================\n");
        printf("   SISTEM MANAJEMEN PARKIR\n");
        printf("================================\n");
        printf("1. Kendaraan Masuk\n2. Cari Kendaraan\n3. Urutkan Kendaraan\n");
        printf("4. Kendaraan Keluar\n5. Tampilkan Data Parkir\n6. Keluar Program\n");
        printf("Pilih menu: ");
        menu = bacaInt();

        switch (menu) {
            case 1:
                kendaraanMasuk();
                break;
            case 2: {
                printf("Masukkan nomor plat: ");
                if (!bacaPlat(plat)) break;

                int pos = cariKendaraan(plat);
                if (pos != -1) {
                    printf("Kendaraan ditemukan!\n");
                    tampilData(&data[pos]);
                } else {
                    printf("Data kendaraan tidak ditemukan!\n");
                }
                break;
            }
            case 3:
                urutkanKendaraan();
                tampilkanKendaraan();
                break;
            case 4:
                kendaraanKeluar();
                break;
            case 5:
                tampilkanKendaraan();
                break;
            case 6:
                printf("Program selesai. Terima kasih!\n");
                break;
            default:
                printf("Pilihan tidak valid!\n");
        }
    } while (menu != 6);

    return 0;
}