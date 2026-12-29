#include "multilist.h"

void createListUser(listUser &L) {
    L.first = nullptr;
}

string generateIdUser(listUser L) {
    int jumlah = 0;
    adrUser p = L.first;

    while(p != nullptr) {
        jumlah++;
        p = p->next;
    }

    jumlah++;

    string id = "USR";

    if(jumlah < 10) {
        id += "00";
    } else if(jumlah < 100) {
        id += "0";
    }

    id += to_string(jumlah);

    return id;
}

void tambahDummyUser(listUser &L) {
    user data;

    data.idUser = "USR001";
    data.nama = "demo";
    data.email = "demo@festiva.com";
    data.noTelp = "081234567890";
    data.password = "user123";

    adrUser P = createElmUser(data);

    insertLastUser(L, P);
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
    string hasil = "";
    int i = 0;
    int awal = 0;
    int akhir = nama.length() - 1;

    while(i < nama.length() && nama[i] == ' ') {
        i++;
    }

    awal = i;

    if(awal == nama.length()) {
        return "";
    }

    while(akhir >= awal && nama[akhir] == ' ') {
        akhir--;
    }

    while(awal <= akhir) {
        hasil += nama[awal];
        awal++;
    }

    return hasil;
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
