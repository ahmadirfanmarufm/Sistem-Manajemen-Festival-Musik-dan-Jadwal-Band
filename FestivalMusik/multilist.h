
#ifndef FESTIVALMUSIK_H_INCLUDED
#define FESTIVALMUSIK_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

struct elmKonser;
struct elmBand;
struct elmUser;
struct elmTicket;

typedef elmKonser* adrKonser;
typedef elmBand* adrBand;
typedef elmUser* adrUser;
typedef elmTicket* adrTicket;

struct konser {
    int hari;
    string tanggal;
    string lokasi;
    string tema;
    int jumlahPenonton;
};

struct band {
    string idBand;
    string nama;
    string genre;
    string jamMulai;
    string jamSelesai;
};

struct user {
    string idUser;
    string nama;
    string email;
    string noTelp;
    string password;
};

struct ticket {
    string idTicket;
    string jenisTicket;
    int harga;
    string tanggalPembelian;
    string status;
};

struct listBand {
    adrBand first;
};

struct listTicket {
    adrTicket first;
};

struct elmBand {
    band info;
    adrBand next;
};

struct elmTicket {
    ticket info;
    adrKonser konserTujuan;
    adrTicket next;
};

struct elmKonser {
    konser info;
    adrKonser next;
    listBand band;
};

struct elmUser {
    user info;
    listTicket ticketList;
    adrUser next;
};

struct listKonser {
    adrKonser first;
};

struct listUser {
    adrUser first;
};

void createListKonser(listKonser &L);
adrKonser createElmKonser(konser data);
void insertLastKonser(listKonser &L, adrKonser P);
adrKonser searchKonser(listKonser L, int hari);
void deleteAllBand(adrKonser p);
void deleteKonser(listKonser &L, listUser LU, int hari);
void showAllKonser(listKonser L);

string generateIdBand(adrKonser K);
void createListBand(listBand &L);
adrBand createElmBand(band data);
void insertLastBand(adrKonser K, adrBand P);
adrBand searchBand(adrKonser K, string idBand);
void deleteBand(adrKonser K, string idBand);
void showAllBand(listBand L);
void sortBandByTime(adrKonser K);
bool checkScheduleConflict(adrKonser K, band data);

void createListUser(listUser &L);
adrUser createElmUser(user data);
void insertLastUser(listUser &L, adrUser P);
adrUser searchUser(listUser L, string idUser);
adrUser searchUserByName(listUser L, string nama);
void deleteUser(listUser &L, string idUser);

string generateIdUser(listUser L);
void tambahDummyUser(listUser &L);
void createListTicket(listTicket &L);
adrTicket createElmTicket(ticket data, adrKonser K);
void insertLastTicket(adrUser U, adrTicket P);
void deleteTicket(adrUser U, string idTicket);
void deleteAllTicket(adrUser U);
adrTicket searchTicket(adrUser U, string idTicket);
void showUserTickets(adrUser U);
bool checkTicketKonser(listUser LU, adrKonser K);

string generateIdTicket(adrUser U);
void beliTicket(listKonser LK, adrUser U, int hari, ticket data);

void menuKonser(listKonser &L, listUser &LU);
void runFestivalMenu(listKonser &L, listUser &LU);
void runLoginMenu(listKonser &L, listUser &LU);
string inputText(string pesan, string contoh);
string inputText(string pesan);
string rapikanNamaUser(string nama);

#endif
