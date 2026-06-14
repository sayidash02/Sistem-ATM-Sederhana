#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define JUMLAH_NASABAH 5
#define PANJANG_PIN 4
#define JUMLAH_PETUGAS 2
#define PANJANG_KODE_AKSES 6

typedef struct {
    char username[50];
    char pin[PANJANG_PIN + 1];
    int saldo;
} Nasabah;

typedef struct {
    char username[50];
    char kodeAkses[PANJANG_KODE_AKSES + 1]; 
} Petugas;

typedef struct {
    Nasabah nasabah[JUMLAH_NASABAH];
    int jumlahNasabah;
    int saldoATM[5];
    Petugas petugas[JUMLAH_PETUGAS];
    int jumlahPetugas;
} Bank;

void inisialisasiBank(Bank *bank) {
    bank->jumlahNasabah = 5;
    bank->jumlahPetugas = 2;  
	
	//Nasabah
    strcpy(bank->nasabah[0].username, "Diky");
    strcpy(bank->nasabah[0].pin, "1234");
    bank->nasabah[0].saldo = 5000000;

    strcpy(bank->nasabah[1].username, "Sayyid");
    strcpy(bank->nasabah[1].pin, "0000");
    bank->nasabah[1].saldo = 7500000;
	
	strcpy(bank->nasabah[2].username, "Adit");
	strcpy(bank->nasabah[2].pin, "1180");
	bank->nasabah[2].saldo = 4500000;
	
	strcpy(bank->nasabah[3].username, "Ilman");
	strcpy(bank->nasabah[3].pin, "4422");
	bank->nasabah[3].saldo = 6000000;
	
	//Petugas
    strcpy(bank->petugas[0].username, "Mardi");
    strcpy(bank->petugas[0].kodeAkses, "445721");

    strcpy(bank->petugas[1].username, "Rusli");
    strcpy(bank->petugas[1].kodeAkses, "228430");

    bank->saldoATM[0] = 1000;
    bank->saldoATM[1] = 1000;
    bank->saldoATM[2] = 1000;
    bank->saldoATM[3] = 1000;
    bank->saldoATM[4] = 1000;
}

int autentikasiPengguna(Bank *bank, char *username, char *pin, char *kodeAkses, int *jenisPengguna) {
    for (int i = 0; i < bank->jumlahNasabah; i++) {
        if (strcmp(username, bank->nasabah[i].username) == 0) {
            int percobaan = 3; 

            do {
                if (pin != NULL && strcmp(pin, bank->nasabah[i].pin) != 0) {
                    percobaan--;

                    if (percobaan > 0) {
                        printf("PIN nasabah salah. Sisa percobaan: %d\n", percobaan);
                        printf("Masukkan PIN (4 digit): ");
                        scanf("%s", pin);
                    } else {
                        *jenisPengguna = -1; 
                        return i;       
                    }
                } else {
                    *jenisPengguna = 1; 
                    return i;
                }
            } while (percobaan > 0);
        }
    }

    for (int i = 0; i < bank->jumlahPetugas; i++) {
        if (strcmp(username, bank->petugas[i].username) == 0) {
            if (kodeAkses != NULL && strcmp(kodeAkses, bank->petugas[i].kodeAkses) == 0) {
                *jenisPengguna = 2; 
                return i;
            }
            *jenisPengguna = -2; 
            return -1;
        }
    }

    *jenisPengguna = -3; 
    return -1;
}

void tampilkanSaldo(Nasabah *nasabah) {
    printf("Saldo Nasabah %s: Rp %d\n", nasabah->username, nasabah->saldo);
}

void tampilkanSaldoATM(Bank *bank) {
    printf("\nSaldo Mesin ATM:\n");
    printf("Rp 100,000: %d lembar\n", bank->saldoATM[0]);
    printf("Rp 50,000: %d lembar\n", bank->saldoATM[1]);
    printf("Rp 20,000: %d lembar\n", bank->saldoATM[2]);
    printf("Rp 10,000: %d lembar\n", bank->saldoATM[3]);
    printf("Rp 5,000: %d lembar\n", bank->saldoATM[4]);
}

void isiUlangATM(Bank *bank) {
    int pecahan;

    printf("Masukkan jenis pecahan (1-5) yang ingin diisi ulang:\n");
    printf("1. Rp 100,000\n");
    printf("2. Rp 50,000\n");
    printf("3. Rp 20,000\n");
    printf("4. Rp 10,000\n");
    printf("5. Rp 5,000\n");

    printf("Pilih jenis pecahan (1-5): ");
    scanf("%d", &pecahan);

    if (pecahan < 1 || pecahan > 5) {
        printf("Pilihan tidak valid.\n");
        return;
    }

    int indeksPecahan = pecahan - 1;

    int nilaiPecahan = (pecahan == 1) ? 100000 : (pecahan == 2) ? 50000 : (pecahan == 3) ? 20000 : (pecahan == 4) ? 10000 : 5000;

    int jumlah;
    printf("Masukkan jumlah uang pecahan %d yang ingin diisi ulang: ", nilaiPecahan);
    scanf("%d", &jumlah);

    if (jumlah <= 0) {
        printf("Jumlah pengisian ulang harus lebih dari 0.\n");
        return;
    }

    bank->saldoATM[indeksPecahan] += jumlah;

    printf("Isi ulang ATM berhasil. Saldo pecahan %d sekarang: %d lembar\n", nilaiPecahan, bank->saldoATM[indeksPecahan]);
}

void tampilkanOpsiPecahan() {
    printf("\nPilihan Pecahan Uang untuk Penarikan Tunai:\n");
    printf("1. Rp 100,000\n");
    printf("2. Rp 50,000\n");
    printf("3. Rp 20,000\n");
    printf("4. Rp 10,000\n");
    printf("5. Rp 5,000\n");
}

void tarikUang(Nasabah *nasabah, Bank *bank, int jumlah) {
    tampilkanSaldoATM(bank);

    if (jumlah > 0 && jumlah <= nasabah->saldo) {
        printf("\nProses penarikan uang...\n");

        int sisaJumlah = jumlah;
        int jumlahDitarik = 0;

        do {
            tampilkanOpsiPecahan();

            int opsiPecahan;
            printf("Pilih pecahan uang (1-5): ");
            scanf("%d", &opsiPecahan);

            if (opsiPecahan < 1 || opsiPecahan > 5) {
                printf("Pilihan tidak valid.\n");
                continue;
            }

            int indeksPecahan = opsiPecahan - 1;

            int nilaiPecahan = (opsiPecahan == 1) ? 100000 : (opsiPecahan == 2) ? 50000 : (opsiPecahan == 3) ? 20000 : (opsiPecahan == 4) ? 10000 : 5000;

            int lembarYangDitarik = sisaJumlah / nilaiPecahan;

            if (lembarYangDitarik > bank->saldoATM[indeksPecahan]) {
                lembarYangDitarik = bank->saldoATM[indeksPecahan];
            }

            sisaJumlah -= lembarYangDitarik * nilaiPecahan;
            jumlahDitarik += lembarYangDitarik * nilaiPecahan;

            bank->saldoATM[indeksPecahan] -= lembarYangDitarik;

            printf("Pecahan Rp %d sebanyak %d lembar\n", nilaiPecahan, lembarYangDitarik);

        } while (sisaJumlah > 0);

        nasabah->saldo -= jumlahDitarik;

        printf("Penarikan uang berhasil. Sisa saldo Nasabah %s: Rp %d\n", nasabah->username, nasabah->saldo);
        tampilkanSaldoATM(bank);
    } else {
        printf("Penarikan uang gagal. ");
        if (jumlah <= 0) {
            printf("Jumlah penarikan harus lebih dari 0.\n");
        } else {
            printf("Saldo Nasabah tidak mencukupi.\n");
        }
    }
}

int main() {
    Bank bank;
    inisialisasiBank(&bank);

    char username[50];
    char kodeAkses[PANJANG_KODE_AKSES + 1];
    int indeksPengguna;
    int jenisPengguna;
    int indeksNasabah;
    int indeksPetugas;

    printf("========Selamat datang di Mesin ATM========\n");

    do {
        printf("\nMasukkan Nama Nasabah atau Petugas: ");
        scanf("%s", username);

        if (strcmp(username, "Mardi") == 0 || strcmp(username, "Rusli") == 0) {
            printf("Masukkan Kode Akses (6 digit): ");
            scanf("%s", kodeAkses);
            indeksPengguna = autentikasiPengguna(&bank, username, NULL, kodeAkses, &jenisPengguna);
        } else {
            printf("Masukkan PIN (4 digit): ");
            scanf("%s", kodeAkses);
            indeksPengguna = autentikasiPengguna(&bank, username, kodeAkses, NULL, &jenisPengguna);
        }

        if (indeksPengguna == -1) {
            printf("Autentikasi gagal. Silakan coba lagi.\n");
        } else if (indeksPengguna == -2) {
            if (jenisPengguna == 2) {
                printf("Autentikasi gagal. Kode Akses Petugas salah.\n");
            } else {
                printf("Autentikasi gagal. PIN Nasabah salah.\n");
            }
        } else if (indeksPengguna == -3) {
            printf("Pengguna tidak ditemukan. Silakan coba lagi.\n");
        } else {
            if (jenisPengguna == 1) {
                indeksNasabah = indeksPengguna;
                printf("Nasabah terotentikasi. Indeks: %d\n", indeksNasabah);

                int opsi;
                do {
                    printf("\nMenu Nasabah:\n");
                    printf("1. Penarikan Tunai\n");
                    printf("2. Cek Saldo Nasabah\n");
                    printf("3. Keluar (Keluar dari menu ATM)\n");
                    printf("4. Kembali (Kembali ke menu awal)\n");
                    printf("Pilih opsi (1-4): ");
                    scanf("%d", &opsi);

                    switch (opsi) {
                        case 1:
                            {
                                int jumlah;
                                printf("Masukkan jumlah uang yang ingin ditarik: ");
                                scanf("%d", &jumlah);
                                tarikUang(&bank.nasabah[indeksNasabah], &bank, jumlah);
                            }
                            break;

                        case 2:
                            tampilkanSaldo(&bank.nasabah[indeksNasabah]);
                            break;

                        case 3:
                            printf("Terima kasih telah menggunakan Mesin ATM. Sampai jumpa!\n");
                            break;

                        case 4:
                            printf("Kembali ke menu awal.\n");
                            break;

                        default:
                            printf("Opsi tidak valid. Silakan pilih opsi 0-4.\n");
                            break;
                    }
                } while (opsi != 3);
            } else if (jenisPengguna == 2) {
                indeksPetugas = indeksPengguna;
                printf("Petugas terotentikasi. Indeks: %d\n", indeksPetugas);

                int opsiPetugas;
                do {
                    printf("\nMenu Petugas:\n");
                    printf("1. Cek Saldo ATM\n");
                    printf("2. Isi Ulang ATM\n");
                    printf("3. Keluar (Keluar dari menu ATM)\n");
                    printf("4. Kembali (Kembali ke menu awal)\n");
                    printf("Pilih opsi (1-4): ");
                    scanf("%d", &opsiPetugas);

                    switch (opsiPetugas) {
                        case 1:
                            tampilkanSaldoATM(&bank);
                            break;

                        case 2:
                            isiUlangATM(&bank);
                            tampilkanSaldoATM(&bank);
                            break;

                        case 3:
                            printf("Terima kasih telah menggunakan Mesin ATM. Sampai jumpa!\n");
                            break;

                        case 4:
                            printf("Kembali ke menu awal.\n");
                            break;

                        default:
                            printf("Opsi tidak valid. Silakan pilih opsi 0-4.\n");
                            break;
                    }
                } while (opsiPetugas != 3);
            }
        }
    } while (indeksPengguna == -1 || indeksPengguna == -2 || indeksPengguna == -3);

    return 0;
}

