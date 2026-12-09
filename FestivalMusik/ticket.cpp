#include "multilist.h"
#include <sstream>

void createListTicket(listTicket &L) {
    L.first = nullptr;
}

adrTicket createElmTicket(ticket dataTicket, adrKonser K) {
    adrTicket p = new elmTicket;

    p->info = dataTicket;
    p->konserTujuan = K;
    p->next = nullptr;

    return p;
}

void insertLastTicket(adrUser U, adrTicket P) {
    if(U != nullptr && P != nullptr) {
        P->next = nullptr;

        if(U->child.first == nullptr) {
            U->child.first = P;
        } else {
            adrTicket q = U->child.first;

            while(q->next != nullptr) {
                q = q->next;
            }

            q->next = P;
        }
    }
}

string generateIdTicket(adrUser U) {
    int nomorTerbesar = 0;

    if(U != nullptr) {
        adrTicket p = U->child.first;

        while(p != nullptr) {
            string id = p->info.idTicket;

            if(id.length() == 6 && id.substr(0, 3) == "TKT") {
                int nomor = 0;
                bool valid = true;

                for(int i = 3; i < 6; i++) {
                    if(id[i] < '0' || id[i] > '9') {
                        valid = false;
                        break;
                    }
                    nomor = nomor * 10 + (id[i] - '0');
                }

                if(valid && nomor > nomorTerbesar) {
                    nomorTerbesar = nomor;
                }
            }

            p = p->next;
        }
    }

    nomorTerbesar++;

    stringstream ss;
    ss << "TKT";
    if(nomorTerbesar < 100) ss << "0";
    if(nomorTerbesar < 10)  ss << "0";
    ss << nomorTerbesar;

    return ss.str();
}

void beliTicket(listKonser LK, adrUser U, int hari, ticket data) {
    if(U == nullptr) {
        cout << "[GAGAL] User tidak ditemukan!\n";
        return;
    }

    if(isAdmin(U)) {
        cout << "[GAGAL] Akun admin hanya untuk manajemen festival, tidak bisa membeli tiket.\n";
        return;
    }

    if(!isUserBiasa(U)) {
        cout << "[GAGAL] Role akun tidak valid (harus \"user\" untuk membeli tiket).\n";
        return;
    }

    if(LK.first == nullptr) {
        cout << "[GAGAL] Belum ada Day festival yang terdaftar, tiket tidak bisa dibeli.\n";
        return;
    }

    adrKonser K = searchKonser(LK, hari);

    if(K == nullptr) {
        cout << "[GAGAL] Day ke-" << hari << " belum tersedia, tiket tidak bisa dibeli.\n";
        return;
    }

    if(data.harga < 0) {
        cout << "[GAGAL] Harga tiket tidak boleh negatif!\n";
        return;
    }

    stringstream ss;
    ss << "Tiket Day " << hari;

    data.idTicket = generateIdTicket(U);
    data.jenisTicket = ss.str();
    data.status = "Aktif";

    adrTicket P = createElmTicket(data, K);
    insertLastTicket(U, P);

    cout << "[BERHASIL] " << data.jenisTicket << " (" << data.idTicket
         << ") berhasil ditambahkan ke user " << U->info.nama << ".\n";
}
