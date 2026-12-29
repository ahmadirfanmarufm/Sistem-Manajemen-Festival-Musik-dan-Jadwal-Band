#include "multilist.h"

string generateIdBand(adrKonser K) {
    int jumlah = 0;

    if(K == nullptr) {
        return "BND001";
    }

    adrBand P = K->band.first;

    while(P != nullptr) {
        jumlah++;
        P = P->next;
    }

    jumlah++;

    string id = "BND";

    if(jumlah < 10) {
        id += "00";
    } else if(jumlah < 100) {
        id += "0";
    }

    id += to_string(jumlah);

    return id;
}

int convertTimeToMinutes(string time) {
    if (time.length() != 5 || time[2] != ':') {
        return -1;
    }

    int i = 0;

    while (i < 5) {
        if (i != 2) {
            if (time[i] < '0' || time[i] > '9') {
                return -1;
            }
        }

        i++;
    }

    int hour = (time[0] - '0') * 10 + (time[1] - '0');
    int minute = (time[3] - '0') * 10 + (time[4] - '0');

    if (hour > 23 || minute > 59) {
        return -1;
    }

    return (hour * 60) + minute;
}

void createListBand(listBand &L) {
    L.first = nullptr;
}

adrBand createElmBand(band dataBand) {
    adrBand p = new elmBand;

    p->info = dataBand;
    p->next = nullptr;

    return p;
}

void insertLastBand(adrKonser k, adrBand p) {
    if(k != nullptr && p != nullptr) {
        p->next = nullptr;

        if(k->band.first == nullptr) {
            k->band.first = p;
        } else {
            adrBand q = k->band.first;

            while(q->next != nullptr) {
                q = q->next;
            }

            q->next = p;
        }
    }
}

adrBand searchBand(adrKonser k, string idBand) {
    if(k == nullptr) {
        return nullptr;
    }

    adrBand p = k->band.first;

    while(p != nullptr) {
        if(p->info.idBand == idBand) {
            return p;
        }

        p = p->next;
    }

    return nullptr;
}

void deleteBand(adrKonser k, string idBand) {
    if(k == nullptr) {
        cout << "Konser tidak ditemukan!\n";
        return;
    }

    adrBand p = k->band.first;
    adrBand prec = nullptr;

    while(p != nullptr && p->info.idBand != idBand) {
        prec = p;
        p = p->next;
    }

    if(p == nullptr) {
        cout << "Band tidak ditemukan!\n";
        return;
    }

    if(prec == nullptr) {
        k->band.first = p->next;
    } else {
        prec->next = p->next;
    }

    p->next = nullptr;

    cout << "Data band berhasil dihapus!\n";
}

void showAllBand(listBand L) {
    adrBand p = L.first;

    if(p == nullptr) {
        cout << "Belum ada band!\n";
        return;
    }

    while(p != nullptr) {
        cout << "ID Band    : " << p->info.idBand << endl;
        cout << "Nama Band  : " << p->info.nama << endl;
        cout << "Genre      : " << p->info.genre << endl;
        cout << "Jam Tampil : " << p->info.jamMulai << " - " << p->info.jamSelesai << endl;

        cout << "-----------------------------\n";

        p = p->next;
    }
}

void sortBandByTime(adrKonser k) {
    if(k == nullptr || k->band.first == nullptr) {
        cout << "Tidak ada jadwal band!\n";
        return;
    }

    adrBand p = k->band.first;
    adrBand q;

    while(p->next != nullptr) {
        q = p->next;

        while(q != nullptr) {
            int waktuP = convertTimeToMinutes(p->info.jamMulai);
            int waktuQ = convertTimeToMinutes(q->info.jamMulai);

            if(waktuP != -1 && waktuQ != -1 && waktuP > waktuQ) {
                band temp = p->info;
                p->info = q->info;
                q->info = temp;
            }

            q = q->next;
        }

        p = p->next;
    }

    cout << "Jadwal band berhasil diurutkan!\n";
}

bool checkScheduleConflict(adrKonser k, band dataBand) {
    if(k != nullptr) {
        int waktuMulai = convertTimeToMinutes(dataBand.jamMulai);
        int waktuSelesai = convertTimeToMinutes(dataBand.jamSelesai);

        if(waktuMulai == -1 || waktuSelesai == -1 || waktuMulai >= waktuSelesai) {
            cout << "Format jam tidak valid!";
            return true;
        }

        adrBand p = k->band.first;

        while(p != nullptr) {
            int waktuMulaiLama = convertTimeToMinutes(p->info.jamMulai);
            int waktuSelesaiLama = convertTimeToMinutes(p->info.jamSelesai);

            if(waktuMulaiLama == -1 || waktuSelesaiLama == -1 || waktuMulaiLama >= waktuSelesaiLama) {
                cout << "Terdapat jadwal band yang tidak valid: " << p->info.nama << endl;
                return true;
            }

            if(waktuMulai < waktuSelesaiLama && waktuSelesai > waktuMulaiLama) {
                cout << "Jadwal bertabrakan dengan band: " << p->info.nama << endl;

                return true;
            }

            p = p->next;
        }

        return false;
    } else {
        return false;
    }
}
