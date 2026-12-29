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
    int jumlah = 0;

    if(U == nullptr) {
        return "TKT001";
    }

    adrTicket P = U->ticketList.first;

    while(P != nullptr) {
        jumlah++;
        P = P->next;
    }

    jumlah++;

    string id = "TKT";

    if(jumlah < 10) {
        id += "00";
    } else if(jumlah < 100) {
        id += "0";
    }

    id += to_string(jumlah);

    return id;
}

void beliTicket(listKonser LK, adrUser U, int hari, ticket data) {
    if(U == nullptr) {
        cout << "[GAGAL] User tidak ditemukan!\n";
        return;
    }

    adrKonser K = LK.first;

    while(K != nullptr && K->info.hari != hari) {
        K = K->next;
    }

    if(K == nullptr) {
        cout << "[GAGAL] Day ke-" << hari << " belum tersedia!\n";
        return;
    }

    if(data.harga < 0) {
        cout << "[GAGAL] Harga tiket tidak boleh negatif!\n";
        return;
    }

    data.idTicket = generateIdTicket(U);

    data.jenisTicket = "Tiket Day ";
    data.jenisTicket += to_string(hari);

    data.status = "Aktif";

    adrTicket P = createElmTicket(data, K);

    insertLastTicket(U, P);

    cout << "[BERHASIL] " << data.jenisTicket << " (" << data.idTicket << ") berhasil dibeli oleh " << U->info.nama << ".\n";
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

bool checkTicketKonser(listUser LU, adrKonser K) {
    adrUser U = LU.first;

    while(U != nullptr) {
        adrTicket P = U->ticketList.first;

        while(P != nullptr) {
            if(P->konserTujuan == K) {
                return true;
            }

            P = P->next;
        }

        U = U->next;
    }

    return false;
}
