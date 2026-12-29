#include "multilist.h"

void createListKonser(listKonser &L) {
    L.first = nullptr;
}

adrKonser createElmKonser(konser dataKonser) {
    adrKonser p = new elmKonser;

    p->info = dataKonser;
    p->next = nullptr;

    createListBand(p->band);

    return p;
}

void insertLastKonser(listKonser &L, adrKonser p) {
    if(p != nullptr) {
        p->next = nullptr;

        if(L.first == nullptr) {
            L.first = p;
        } else {
            adrKonser q = L.first;
            while(q->next != nullptr) {
                q = q->next;
            }

            q->next = p;
        }
    }
}

adrKonser searchKonser(listKonser L, int hari) {
    adrKonser p = L.first;

    while(p != nullptr) {
        if(p->info.hari == hari) {
            return p;
        }

        p = p->next;
    }

    return nullptr;
}

void deleteAllBand(adrKonser p) {
    adrBand b;

    if(p != nullptr) {
        while(p->band.first != nullptr) {
            b = p->band.first;
            p->band.first = b->next;
            b->next = nullptr;
        }
    }
}

void deleteKonser(listKonser &L, listUser LU, int hari) {
    adrKonser p = L.first;
    adrKonser prec = nullptr;

    while(p != nullptr && p->info.hari != hari) {
        prec = p;
        p = p->next;
    }

    if(p == nullptr) {
        cout << "Konser tidak ditemukan\n";
        return;
    }

    if(checkTicketKonser(LU, p)) {
        cout << "Konser tidak dapat dihapus karena masih memiliki Ticket!\n";
        return;
    }

    deleteAllBand(p);

    if(prec == nullptr) {
        L.first = p->next;
    } else {
        prec->next = p->next;
    }

    p->next = nullptr;

    cout << "Data konser berhasil dihapus\n";
}

void showAllKonser(listKonser L) {
    adrKonser p = L.first;

    if(p != nullptr) {
        cout << "\n========== DAFTAR FESTIVAL ==========\n";

        while(p != nullptr) {
            cout << "\nHari          : " << p->info.hari << endl;
            cout << "Tanggal         : " << p->info.tanggal << endl;
            cout << "Lokasi          : " << p->info.lokasi << endl;
            cout << "Tema            : " << p->info.tema << endl;
            cout << "Jumlah Penonton : " << p->info.jumlahPenonton << endl;

            cout << "\nDaftar Band:\n";

            if(p->band.first == nullptr) {
                cout << "Belum ada band yang dijadwalkan!\n";
            } else {
                showAllBand(p->band);
            }

            cout << "-------------------------------------\n";

            p = p->next;
        }
    }
}
