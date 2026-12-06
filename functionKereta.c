ssssssss
#include <stdio.h>
#include "kereta.h"

// Menambahkan penumpang baru
void tambahPenumpang(Penumpang *p, int *jumlah) {
    if (*jumlah >= MAX_PENUMPANG) {
        printf("Data penumpang sudah penuh!\n");
        return;
    }

    int idBaru;
    printf("Masukkan ID Penumpang : ");
    scanf("%d", &idBaru);

    // Cek agar ID tidak duplikat
    if (cariPenumpang(p, *jumlah, idBaru) != -1) {
        printf("ID Penumpang %d sudah terdaftar!\n", idBaru);
        return;
    }

    p[*jumlah].idPenumpang = idBaru;

    printf("Masukkan Nama         : ");
    scanf(" %49[^\n]", p[*jumlah].nama);

    printf("Masukkan No Identitas : ");
    scanf(" %29[^\n]", p[*jumlah].noIdentitas);

    printf("Masukkan No HP        : ");
    scanf(" %19[^\n]", p[*jumlah].noHP);

    (*jumlah)++;
    printf("Penumpang berhasil ditambahkan!\n");
}

// Menampilkan seluruh data penumpang
void tampilkanPenumpang(Penumpang p[], int jumlah) {
    if (jumlah == 0) {
        printf("Data penumpang masih kosong.\n");
        return;
    }

    printf("\n=== DATA PENUMPANG ===\n");
    for (int i = 0; i < jumlah; i++) {
        printf("%d. ID: %d | Nama: %s | No. Identitas: %s | No. HP: %s\n",
               i + 1,
               p[i].idPenumpang,
               p[i].nama,
               p[i].noIdentitas,
               p[i].noHP);
    }
}

// Mencari penumpang berdasarkan ID (mengembalikan index, atau -1 jika tidak ketemu)
int cariPenumpang(Penumpang p[], int jumlah, int idPenumpang) {
    for (int i = 0; i < jumlah; i++) {
        if (p[i].idPenumpang == idPenumpang) {
            return i;
        }
    }
    return -1;
}

// Mengubah data penumpang
void ubahPenumpang(Penumpang p[], int jumlah, int idPenumpang) {
    int idx = cariPenumpang(p, jumlah, idPenumpang);
    if (idx == -1) {
        printf("Penumpang dengan ID %d tidak ditemukan.\n", idPenumpang);
        return;
    }

    printf("Data ditemukan: %s\n", p[idx].nama);
    printf("Masukkan Nama Baru         : ");
    scanf(" %49[^\n]", p[idx].nama);

    printf("Masukkan No Identitas Baru : ");
    scanf(" %29[^\n]", p[idx].noIdentitas);

    printf("Masukkan No HP Baru        : ");
    scanf(" %19[^\n]", p[idx].noHP);

    printf("Data penumpang berhasil diubah!\n");
}

// Menghapus data penumpang
void hapusPenumpang(Penumpang p[], int *jumlah, int idPenumpang) {
    int idx = cariPenumpang(p, *jumlah, idPenumpang);
    if (idx == -1) {
        printf("Penumpang dengan ID %d tidak ditemukan.\n", idPenumpang);
        return;
    }

    // Geser elemen setelah idx ke kiri
    for (int i = idx; i < *jumlah - 1; i++) {
        p[i] = p[i + 1];
    }

    (*jumlah)--;
    printf("Penumpang dengan ID %d berhasil dihapus!\n", idPenumpang);
}

// Menyimpan data penumpang ke file
void simpanPenumpang(Penumpang p[], int jumlah) {
    FILE *file = fopen("penumpang.txt", "w");
    if (file == NULL) {
        printf("Gagal membuka file untuk menyimpan data.\n");
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        fprintf(file, "%d|%s|%s|%s\n",
                p[i].idPenumpang,
                p[i].nama,
                p[i].noIdentitas,
                p[i].noHP);
    }

    fclose(file);
    printf("Data penumpang berhasil disimpan ke penumpang.txt.\n");
}

// Membaca data penumpang dari file
void bacaPenumpang(Penumpang p[], int *jumlah) {
    FILE *file = fopen("penumpang.txt", "r");
    if (file == NULL) {
        *jumlah = 0;
        return;
    }

    *jumlah = 0;
    while (*jumlah < MAX_PENUMPANG &&
           fscanf(file, "%d|%49[^|]|%29[^|]|%19[^\n]\n",
                  &p[*jumlah].idPenumpang,
                  p[*jumlah].nama,
                  p[*jumlah].noIdentitas,
                  p[*jumlah].noHP) == 4) {
        (*jumlah)++;
    }

    fclose(file);
}

//status dan pencarian tiket
// Mencari transaksi berdasarkan ID
// Hasil: posisi (index) di array, atau -1 kalau tidak ketemu
int searchingTransaksi(Transaksi t[], int jumlah, int idTransaksi)
{
    for (int i = 0; i < jumlah; i++)
    {
        if (t[i].idTransaksi == idTransaksi)
        {
            return i;
        }
    }
    return -1;
}
 
// Mengubah status transaksi
// statusBaru: 0 = belum dibayar, 1 = sudah dibayar, 2 = dibatalkan
void ubahStatus(Transaksi t[], int jumlah, int idTransaksi, int statusBaru)
{
    if (statusBaru < 0 || statusBaru > 2)
    {
        printf("Status baru tidak valid!\n");
        return;
    }
 
    int idx = searchingTransaksi(t, jumlah, idTransaksi);
    if (idx == -1)
    {
        printf("Transaksi dengan ID %d tidak ditemukan.\n", idTransaksi);
        return;
    }
 
    t[idx].status = (StatusPembayaran)statusBaru;
    printf("Status transaksi ID %d berhasil diubah.\n", idTransaksi);
}
 
// Menampilkan transaksi yang statusnya sama dengan "status"
void tampilkanBerdasarkanStatus(Transaksi t[], int jumlah, int status)
{
    int ditemukan = 0;
 
    for (int i = 0; i < jumlah; i++)
    {
        if (t[i].status == status)
        {
            printf("ID: %d | Penumpang: %d | Kereta: %d | Tiket: %d | Total: %.2f\n",
                   t[i].idTransaksi,
                   t[i].idPenumpang,
                   t[i].idKereta,
                   t[i].jumlahTiket,
                   t[i].totalHarga);
            ditemukan++;
        }
    }
 
    if (ditemukan == 0)
    {
        printf("Tidak ada transaksi dengan status tersebut.\n");
    }
}
 
// Mengurutkan transaksi berdasarkan ID dari kecil ke besar (bubble sort)
void sortingTransaksi(Transaksi t[], int jumlah)
{
    Transaksi temp;
 
    for (int i = 0; i < jumlah - 1; i++)
    {
        for (int j = 0; j < jumlah - i - 1; j++)
        {
            if (t[j].idTransaksi > t[j + 1].idTransaksi)
            {
                temp = t[j];
                t[j] = t[j + 1];
                t[j + 1] = temp;
            }
        }
    }
}
 
// Menampilkan tiket yang belum dibayar
void tampilkanTiketBelumDibayar(Transaksi t[], int jumlah)
{
    tampilkanBerdasarkanStatus(t, jumlah, belumDibayar);
}
