#include "multilist.h"

void createListUser(listUser &L) {
    L.first = nullptr;
}

string generateIdUser(listUser L) {
    int nomorTerbesar = 0;

    if(L.first == nullptr) {
        return "USR001";
    }

    adrUser p = L.first;

    while(p != nullptr) {
        if(p->info.idUser.length() >= 6 &&
           p->info.idUser.substr(0, 3) == "USR") {

            int nomor = 0;
            size_t i = 3;
            bool valid = true;

            while(i < p->info.idUser.length()) {
                if(p->info.idUser[i] < '0' ||
                   p->info.idUser[i] > '9') {
                    valid = false;
                    break;
                }

                nomor = nomor * 10 + (p->info.idUser[i] - '0');
                i++;
            }

            if(valid && nomor > nomorTerbesar) {
                nomorTerbesar = nomor;
            }
        }

        p = p->next;
    }

    nomorTerbesar++;

    string id = "USR";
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

adrUser createElmUser(user dataUser) {
    adrUser p = new elmUser;

    p->info = dataUser;
    p->next = nullptr;

    createListTicket(p->ticketList);

    return p;
}

void insertLastUser(listUser &L, adrUser p) {
    if(p != nullptr) {
        p->next = nullptr;

        if(L.first == nullptr) {
            L.first = p;
        } else {
            adrUser q = L.first;

            while(q->next != nullptr) {
                q = q->next;
            }

            q->next = p;
        }
    }
}

adrUser searchUser(listUser L, string idUser) {
    adrUser p = L.first;

    while(p != nullptr) {
        if(p->info.idUser == idUser) {
            return p;
        }

        p = p->next;
    }

    return nullptr;
}

void deleteUser(listUser &L, string idUser) {
    adrUser p = L.first;
    adrUser prec = nullptr;

    while(p != nullptr && p->info.idUser != idUser) {
        prec = p;
        p = p->next;
    }

    if(p == nullptr) {
        cout << "User tidak ditemukan!\n";
        return;
    }

    deleteAllTicket(p);

    if(prec == nullptr) {
        L.first = p->next;
    } else {
        prec->next = p->next;
    }

    p->next = nullptr;
    delete p;

    cout << "Data user berhasil dihapus!\n";
}

string rapikanNamaUser(string nama) {
    size_t awal = nama.find_first_not_of(" \t");

    if(awal == string::npos) {
        return "";
    }

    size_t akhir = nama.find_last_not_of(" \t");

    return nama.substr(awal, akhir - awal + 1);
}

adrUser searchUserByName(listUser L, string nama) {
    nama = rapikanNamaUser(nama);
    adrUser p = L.first;

    while(p != nullptr) {
        if(p->info.nama == nama) {
            return p;
        }

        p = p->next;
    }

    return nullptr;
}
