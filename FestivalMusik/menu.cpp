
#include "multilist.h"
#include <sstream>
#include <cstdlib>

string generateIdBand(adrKonser K) {
    int nomorTerbesar = 0;

    if(K == nullptr) {
        return "BND001";
    }

    adrBand p = K->band.first;

    while(p != nullptr) {
        if(p->info.idBand.length() == 6 &&
           p->info.idBand.substr(0, 3) == "BND") {

            int nomor = 0;
            int i = 3;
            bool valid = true;

            while(i < 6) {
                if(p->info.idBand[i] < '0' ||
                   p->info.idBand[i] > '9') {
                    valid = false;
                    break;
                }

                nomor = nomor * 10 + (p->info.idBand[i] - '0');
                i++;
            }

            if(valid && nomor > nomorTerbesar) {
                nomorTerbesar = nomor;
            }
        }

        p = p->next;
    }

    nomorTerbesar++;

    string id = "BND";
    if(nomorTerbesar < 100) {
        id += "0";
    }
    if(nomorTerbesar < 10) {
        id += "0";
    }

    string angka = "";
    int sisa = nomorTerbesar;

    if(sisa == 0) {
        angka = "0";
    }

    while(sisa > 0) {
        char digit = (sisa % 10) + '0';
        angka = digit + angka;
        sisa = sisa / 10;
    }

    id += angka;

    return id;
}

void bersihkanLayar() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void garis() {
    cout << "====================================================\n";
}

void tampilkanHeader() {
    cout << "\n";
    garis();
    cout << "              FESTIVA MANAGEMENT SYSTEM\n";
    cout << "           Festival Management Console\n";
    garis();
}

void tampilkanJudul(string judul) {
    cout << "\n";
    garis();
    cout << "  " << judul << endl;
    garis();
}

void jeda() {
    cout << "\nTekan ENTER untuk melanjutkan...";
    string input;
    getline(cin, input);
}

int inputAngka(string pesan, string contoh) {
    string input;
    int angka;
    char karakterTambahan;

    while(true) {
        cout << pesan << " [" << contoh << "] : ";
        getline(cin, input);

        stringstream ss(input);

        if(ss >> angka && !(ss >> karakterTambahan)) {
            return angka;
        }

        cout << "Input tidak valid. Masukkan angka yang benar.\n";
    }
}

int inputAngka(string pesan) {
    string input;
    int angka;
    char karakterTambahan;

    while(true) {
        cout << pesan;
        getline(cin, input);

        stringstream ss(input);

        if(ss >> angka && !(ss >> karakterTambahan)) {
            return angka;
        }

        cout << "Input harus berupa angka. Silakan coba lagi.\n";
    }
}

void tambahKonser(listKonser &L) {
    bersihkanLayar();
    tampilkanJudul("TAMBAH DATA KONSER");

    konser data;

    data.hari = inputAngka("Hari ke-", "1");

    if(data.hari <= 0) {
        cout << "\n[INFO] Hari konser harus lebih dari 0!\n";
        return;
    }

    if(searchKonser(L, data.hari) != nullptr) {
        cout << "\n[INFO] Hari tersebut sudah memiliki data konser!\n";
        return;
    }

    data.tanggal = inputText("Tanggal", "20-12-2026");
    data.lokasi = inputText("Lokasi", "Jakarta");
    data.tema = inputText("Tema Festival", "Rock Festival");
    data.jumlahPenonton = inputAngka("Jumlah Penonton", "5000");

    if(data.jumlahPenonton < 0) {
        cout << "\n[INFO] Jumlah penonton tidak boleh negatif!\n";
        return;
    }

    adrKonser p = createElmKonser(data);
    insertLastKonser(L, p);

    cout << "\n[BERHASIL] Data konser berhasil ditambahkan!\n";
}

void cariKonser(listKonser L) {
    bersihkanLayar();
    tampilkanJudul("CARI DATA KONSER");

    int hari = inputAngka("Masukkan hari konser: ");

    adrKonser p = searchKonser(L, hari);

    if(p == nullptr) {
        cout << "\n[INFO] Konser tidak ditemukan.\n";
        return;
    }

    cout << "\nData konser ditemukan:\n";
    cout << "Hari            : " << p->info.hari << endl;
    cout << "Tanggal         : " << p->info.tanggal << endl;
    cout << "Lokasi          : " << p->info.lokasi << endl;
    cout << "Tema            : " << p->info.tema << endl;
    cout << "Jumlah Penonton : " << p->info.jumlahPenonton << endl;

    cout << "\nDaftar Band:\n";
    showAllBand(p->band);
}

void menuKonser(listKonser &L) {
    int pilihan = -1;

    while(pilihan != 0) {
        bersihkanLayar();
        tampilkanJudul("KONSER MANAGEMENT");

        cout << "  1. Tambah Konser\n";
        cout << "  2. Tampilkan Semua Konser\n";
        cout << "  3. Cari Konser\n";
        cout << "  4. Hapus Konser\n";
        cout << "  0. Kembali ke Menu Utama\n";

        garis();

        pilihan = inputAngka("Pilih menu: ");

        if(pilihan == 1) {
            tambahKonser(L);
            jeda();
        }
        else if(pilihan == 2) {
            bersihkanLayar();
            tampilkanJudul("DAFTAR SELURUH KONSER");

            showAllKonser(L);
            jeda();
        }
        else if(pilihan == 3) {
            cariKonser(L);
            jeda();
        }
        else if(pilihan == 4) {
            bersihkanLayar();
            tampilkanJudul("HAPUS DATA KONSER");

            int hari = inputAngka("Masukkan hari konser: ");
            deleteKonser(L, hari);

            jeda();
        }
        else if(pilihan == 0) {
            // Kembali ke menu utama
        }
        else {
            cout << "\nPilihan tidak tersedia!\n";
            jeda();
        }
    }
}

adrKonser pilihKonser(listKonser L) {
    tampilkanJudul("PILIH HARI FESTIVAL");

    if(L.first == nullptr) {
        cout << "\nBelum ada konser yang terdaftar.\n";
        return nullptr;
    }

    showAllKonser(L);

    int hari = inputAngka("\nMasukkan hari konser: ");

    adrKonser K = searchKonser(L, hari);

    if(K == nullptr) {
        cout << "\n[INFO] Konser tidak ditemukan.\n";
    }

    return K;
}

void tambahBand(listKonser &L) {
    bersihkanLayar();
    tampilkanJudul("TAMBAH BAND KE FESTIVAL");

    adrKonser K = pilihKonser(L);

    if(K == nullptr) {
        return;
    }

    band data;

    data.idBand = generateIdBand(K);

    cout << "\nID Band (Otomatis) : " << data.idBand << endl;

    data.nama = inputText("Nama Band", "The Midnight");
    data.genre = inputText("Genre", "Alternative Rock");
    data.jamMulai = inputText("Jam Mulai", "14:00");
    data.jamSelesai = inputText("Jam Selesai", "15:00");

    if(checkScheduleConflict(K, data)) {
        cout << "\n[DITOLAK] Band tidak dapat ditambahkan.\n";
        return;
    }

    adrBand p = createElmBand(data);
    insertLastBand(K, p);

    cout << "\n[BERHASIL] Band berhasil ditambahkan ke festival!\n";
    cout << "ID Band: " << data.idBand << endl;
}

void cariBand(listKonser &L) {
    bersihkanLayar();
    tampilkanJudul("CARI BAND");

    adrKonser K = pilihKonser(L);

    if(K == nullptr) {
        return;
    }

    string idBand = inputText("\nMasukkan ID Band: ");

    adrBand p = searchBand(K, idBand);

    if(p == nullptr) {
        cout << "\n[INFO] Band tidak ditemukan.\n";
        return;
    }

    cout << "\nData band ditemukan:\n";
    cout << "ID Band     : " << p->info.idBand << endl;
    cout << "Nama Band   : " << p->info.nama << endl;
    cout << "Genre       : " << p->info.genre << endl;
    cout << "Jam Tampil  : " << p->info.jamMulai
         << " - " << p->info.jamSelesai << endl;
}

void hapusBand(listKonser &L) {
    bersihkanLayar();
    tampilkanJudul("HAPUS BAND");

    adrKonser K = pilihKonser(L);

    if(K == nullptr) {
        return;
    }

    string idBand = inputText("\nMasukkan ID Band: ");

    deleteBand(K, idBand);
}

void tampilkanBand(listKonser &L) {
    bersihkanLayar();
    tampilkanJudul("DAFTAR BAND FESTIVAL");

    adrKonser K = pilihKonser(L);

    if(K == nullptr) {
        return;
    }

    cout << "\nBand yang tampil pada hari ke-" << K->info.hari << ":\n";
    showAllBand(K->band);
}

void urutkanBand(listKonser &L) {
    bersihkanLayar();
    tampilkanJudul("URUTKAN JADWAL BAND");

    adrKonser K = pilihKonser(L);

    if(K == nullptr) {
        return;
    }

    sortBandByTime(K);

    cout << "\nJadwal setelah diurutkan:\n";
    showAllBand(K->band);
}

void menuBand(listKonser &L) {
    int pilihan = -1;

    while(pilihan != 0) {
        bersihkanLayar();
        tampilkanJudul("BAND & PERFORMANCE MANAGEMENT");

        cout << "  1. Tambah Band\n";
        cout << "  2. Tampilkan Band\n";
        cout << "  3. Cari Band\n";
        cout << "  4. Hapus Band\n";
        cout << "  5. Urutkan Jadwal Band\n";
        cout << "  0. Kembali ke Menu Utama\n";

        garis();

        pilihan = inputAngka("Pilih menu: ");

        if(pilihan == 1) {
            tambahBand(L);
            jeda();
        }
        else if(pilihan == 2) {
            tampilkanBand(L);
            jeda();
        }
        else if(pilihan == 3) {
            cariBand(L);
            jeda();
        }
        else if(pilihan == 4) {
            hapusBand(L);
            jeda();
        }
        else if(pilihan == 5) {
            urutkanBand(L);
            jeda();
        }
        else if(pilihan == 0) {
            // Kembali ke menu utama
        }
        else {
            cout << "\nPilihan tidak tersedia!\n";
            jeda();
        }
    }
}

void runFestivalMenu(listKonser &L) {
    int pilihan = -1;

    while(pilihan != 0) {
        bersihkanLayar();
        tampilkanHeader();

        cout << "\n  MAIN MENU\n\n";

        cout << "  [1]  Konser Management\n";
        cout << "       Kelola hari, tanggal, lokasi, dan tema festival\n\n";

        cout << "  [2]  Band & Performance Management\n";
        cout << "       Kelola band dan jadwal penampilan\n\n";

        cout << "  [0]  Kembali ke Menu Awal\n";
        garis();

        pilihan = inputAngka("Pilih menu: ");

        if(pilihan == 1) {
            menuKonser(L);
        }
        else if(pilihan == 2) {
            menuBand(L);
        }
        else if(pilihan == 0) {
            return;
        }
        else {
            cout << "\nPilihan tidak tersedia. Silakan coba lagi.\n";
            jeda();
        }
    }
}

void registrasiUser(listUser &LU) {
    bersihkanLayar();
    tampilkanJudul("REGISTRASI USER");

    string nama = rapikanNamaUser(inputText("Masukkan username: "));

    if(nama.empty() || searchUserByName(LU, nama) != nullptr) {
        cout << "\n[GAGAL] Username kosong atau sudah digunakan!\n";
        return;
    }

    user data;
    data.idUser = generateIdUser(LU);
    data.nama = nama;
    data.email = "";
    data.noTelp = "";

    adrUser U = createElmUser(data);
    insertLastUser(LU, U);

    cout << "\n[BERHASIL] Akun berhasil dibuat!\n";
    cout << "ID User  : " << U->info.idUser << endl;
    cout << "Username : " << U->info.nama << endl;
    cout << "Silakan kembali ke menu login.\n";
}

adrUser loginUser(listUser LU) {
    bersihkanLayar();
    tampilkanJudul("LOGIN USER");

    string nama = inputText("Masukkan username: ");
    adrUser U = searchUserByName(LU, nama);

    if(U == nullptr) {
        cout << "\n[GAGAL] Username tidak ditemukan!\n";
        return nullptr;
    }

    cout << "\n[BERHASIL] Selamat datang, "
         << U->info.nama << "!\n";

    return U;
}

string inputText(string pesan, string contoh) {
    string input;
    cout << pesan << " [" << contoh << "] : ";
    getline(cin, input);
    return input;
}

string inputText(string pesan) {
    string input;
    cout << pesan;
    getline(cin, input);
    return input;
}

void pembelianTicket(listKonser &L, adrUser U) {
    bersihkanLayar();
    tampilkanJudul("PEMBELIAN TICKET");

    adrKonser K = pilihKonser(L);

    if(K == nullptr) {
        return;
    }

    ticket data;
    data.harga = 100000;

    time_t sekarang = time(nullptr);
    tm* tanggal = localtime(&sekarang);
    char hasil[20];

    if(tanggal != nullptr &&
       strftime(hasil, sizeof(hasil), "%d-%m-%Y", tanggal) != 0) {
        data.tanggalPembelian = hasil;
    } else {
        data.tanggalPembelian = "-";
    }

    cout << "\nHari Konser : " << K->info.hari << endl;
    cout << "Tema        : " << K->info.tema << endl;
    cout << "Harga       : Rp" << data.harga << endl;

    garis();

    cout << "  1. Beli Ticket\n";
    cout << "  0. Batalkan\n";

    int pilihan = inputAngka("Pilih menu: ");

    if(pilihan == 1) {
        beliTicket(L, U, K->info.hari, data);
    }
}

void menuUser(listKonser &L, listUser &LU, adrUser U) {
    int pilihan = -1;

    while(pilihan != 0) {
        bersihkanLayar();
        tampilkanJudul("USER MENU");

        cout << "  Username : " << U->info.nama << endl;
        cout << "  ID User  : " << U->info.idUser << "\n\n";

        cout << "  [1]  Lihat Daftar Konser\n";
        cout << "  [2]  Beli Ticket Konser\n";
        cout << "  [3]  Ticket Saya\n";
        cout << "  [4]  Refund Ticket\n";
        cout << "  [5]  Hapus Akun\n";
        cout << "  [0]  Logout\n";

        garis();

        pilihan = inputAngka("Pilih menu: ");

        if(pilihan == 1) {
            bersihkanLayar();
            tampilkanJudul("DAFTAR KONSER");

            if(L.first == nullptr) {
                cout << "Belum ada konser yang terdaftar!\n";
            } else {
                showAllKonser(L);
            }

            jeda();
        }
        else if(pilihan == 2) {
            pembelianTicket(L, U);
            jeda();
        }
        else if(pilihan == 3) {
            bersihkanLayar();
            tampilkanJudul("TICKET SAYA");

            showUserTickets(U);
            jeda();
        }
        else if(pilihan == 4) {
            bersihkanLayar();
            tampilkanJudul("REFUND TICKET");

            if(U->ticketList.first == nullptr) {
                cout << "\n[INFO] Belum ada ticket yang bisa direfund.\n";
            } else {
                showUserTickets(U);

                string idTicket = rapikanNamaUser(
                    inputText("\nMasukkan ID Ticket: "));

                adrTicket P = searchTicket(U, idTicket);

                if(P == nullptr) {
                    cout << "\n[GAGAL] Ticket tidak ditemukan!\n";
                } else {
                    int hargaRefund = P->info.harga;

                    cout << "\nJenis Ticket : "
                         << P->info.jenisTicket << endl;
                    cout << "Nominal Refund : Rp"
                         << hargaRefund << endl;

                    cout << "\n  [1] Konfirmasi Refund\n";
                    cout << "  [0] Batalkan\n";

                    int konfirmasi = inputAngka("Pilih menu: ");

                    if(konfirmasi == 1) {
                        deleteTicket(U, idTicket);

                        cout << "\n[BERHASIL] Refund ticket berhasil!\n";
                        cout << "Nominal refund: Rp"
                             << hargaRefund << endl;
                    } else {
                        cout << "\n[INFO] Refund dibatalkan.\n";
                    }
                }
            }

            jeda();
        }
        else if(pilihan == 5) {
            bersihkanLayar();
            tampilkanJudul("HAPUS AKUN");

            cout << "Username : " << U->info.nama << endl;
            cout << "ID User  : " << U->info.idUser << endl;

            cout << "\nAkun dan seluruh ticket akan dihapus permanen.\n";
            cout << "Ticket tidak otomatis direfund.\n";

            cout << "\n  [1] Konfirmasi Hapus Akun\n";
            cout << "  [0] Batalkan\n";

            int konfirmasi = inputAngka("Pilih menu: ");

            if(konfirmasi == 1) {
                string idUser = U->info.idUser;

                deleteUser(LU, idUser);
                U = nullptr;

                cout << "\n[BERHASIL] Akun berhasil dihapus!\n";
                cout << "Anda akan kembali ke menu login.\n";

                jeda();
                return;
            } else {
                cout << "\n[INFO] Penghapusan akun dibatalkan.\n";
            }

            jeda();
        }
        else if(pilihan == 0) {
            return;
        }
        else {
            cout << "\nPilihan tidak tersedia!\n";
            jeda();
        }
    }
}

void menuLoginUser(listKonser &L, listUser &LU) {
    int pilihan = -1;

    while(pilihan != 0) {
        bersihkanLayar();
        tampilkanJudul("USER ACCESS");

        cout << "  [1]  Login\n";
        cout << "       Masuk dengan username terdaftar\n\n";

        cout << "  [2]  Buat Akun\n";
        cout << "       Daftar sebagai user baru\n\n";

        cout << "  [0]  Kembali ke Menu Awal\n";

        garis();

        pilihan = inputAngka("Pilih menu: ");

        if(pilihan == 1) {
            adrUser U = loginUser(LU);
            jeda();

            if(U != nullptr) {
                menuUser(L, LU, U);
            }
        }
        else if(pilihan == 2) {
            registrasiUser(LU);
            jeda();
        }
        else if(pilihan == 0) {
            return;
        }
        else {
            cout << "\nPilihan tidak tersedia!\n";
            jeda();
        }
    }
}

void runLoginMenu(listKonser &L, listUser &LU) {
    int pilihan = -1;

    while(pilihan != 0) {
        bersihkanLayar();
        tampilkanHeader();

        cout << "\n  SELECT USER ACCESS\n\n";

        cout << "  [1]  Admin\n";
        cout << "       Kelola konser, band, dan jadwal festival\n\n";

        cout << "  [2]  User\n";
        cout << "       Login, buat akun, dan beli ticket konser\n\n";

        cout << "  [0]  Exit Application\n";

        garis();

        pilihan = inputAngka("Pilih menu: ");

        if(pilihan == 1) {
            runFestivalMenu(L);
        }
        else if(pilihan == 2) {
            menuLoginUser(L, LU);
        }
        else if(pilihan == 0) {
            bersihkanLayar();

            cout << "\n";
            garis();
            cout << "       Terima kasih telah menggunakan FESTIVA!\n";
            cout << "              Festival Management System\n";
            garis();
        }
        else {
            cout << "\nPilihan tidak tersedia. Silakan coba lagi.\n";
            jeda();
        }
    }
}
