#include "multilist.h"

void createListUser(listUser &L) {
    L.first = nullptr;
}

adrUser createElmUser(user dataUser) {
    adrUser p = new elmUser;

    p->info = dataUser;
    p->next = nullptr;

    createListTicket(p->child);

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

bool isAdmin(adrUser U) {
    return U != nullptr && U->info.role == "admin";
}

bool isUserBiasa(adrUser U) {
    return U != nullptr && U->info.role == "user";
}
