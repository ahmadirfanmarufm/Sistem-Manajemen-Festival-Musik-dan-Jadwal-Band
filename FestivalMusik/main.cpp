#include "multilist.h"

using namespace std;

int main() {
    listKonser L;
    listUser LU;

    createListKonser(L);
    createListUser(LU);

    runLoginMenu(L, LU);

    return 0;
}
