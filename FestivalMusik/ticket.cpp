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

        if(U->ticketList.first == nullptr) {
            U->ticketList.first = P;
        } else {
            adrTicket q = U->ticketList.first;

            while(q->next != nullptr) {
                q = q->next;
            }

            q->next = P;
        }
    }
}

string generateIdTicket(adrUser U) {
    int nomorTerbesar = 0;

    if(U == nullptr) {
        return "TKT001";
    }

    adrTicket p = U->ticketList.first;

    while(p != nullptr) {
        if(p->info.idTicket.length() >= 6 &&
           p->info.idTicket.substr(0, 3) == "TKT") {

            int nomor = 0;
            size_t i = 3;
            bool valid = true;

            while(i < p->info.idTicket.length()) {
                if(p->info.idTicket[i] < '0' ||
                   p->info.idTicket[i] > '9') {
                    valid = false;
                    break;
                }

                nomor = nomor * 10 + (p->info.idTicket[i] - '0');
                i++;
            }

            if(valid && nomor > nomorTerbesar) {
                nomorTerbesar = nomor;
            }
        }

        p = p->next;
    }

    nomorTerbesar++;

    string id = "TKT";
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

void beliTicket(listKonser LK, adrUser U, int hari, ticket data) {
    if(U == nullptr) {
        cout << "[GAGAL] User tidak ditemukan!\n";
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

adrTicket searchTicket(adrUser U, string idTicket) {
    if(U == nullptr) {
        return nullptr;
    }

    adrTicket p = U->ticketList.first;

    while(p != nullptr) {
        if(p->info.idTicket == idTicket) {
            return p;
        }

        p = p->next;
    }

    return nullptr;
}

void deleteTicket(adrUser U, string idTicket) {
    if(U == nullptr) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    adrTicket p = U->ticketList.first;
    adrTicket prec = nullptr;

    while(p != nullptr && p->info.idTicket != idTicket) {
        prec = p;
        p = p->next;
    }

    if(p == nullptr) {
        cout << "Ticket tidak ditemukan!\n";
        return;
    }

    if(prec == nullptr) {
        U->ticketList.first = p->next;
    } else {
        prec->next = p->next;
    }

    p->next = nullptr;
    delete p;

    cout << "Data ticket berhasil dihapus!\n";
}

void deleteAllTicket(adrUser U) {
    if(U != nullptr) {
        adrTicket p;

        while(U->ticketList.first != nullptr) {
            p = U->ticketList.first;
            U->ticketList.first = p->next;
            p->next = nullptr;
            delete p;
        }
    }
}

void showUserTickets(adrUser U) {
    if(U == nullptr || U->ticketList.first == nullptr) {
        cout << "\nBelum ada tiket yang dibeli.\n";
        return;
    }

    adrTicket p = U->ticketList.first;

    while(p != nullptr) {
        cout << "ID Ticket         : " << p->info.idTicket << endl;
        cout << "Jenis Ticket      : " << p->info.jenisTicket << endl;
        cout << "Harga             : Rp" << p->info.harga << endl;
        cout << "Tanggal Pembelian : " << p->info.tanggalPembelian << endl;
        cout << "Status            : " << p->info.status << endl;
        cout << "-------------------------------------\n";

        p = p->next;
    }
}
