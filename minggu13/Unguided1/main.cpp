#include "multilist.h"

int main() {
    listinduk L;
    address P;
    address_anak Q, D;
    CreateList(L);

    /* insert induk: peg 1, peg 2, peg 3 */
    insertLast(L, alokasi(1));
    insertLast(L, alokasi(2));
    insertLast(L, alokasi(3));

    /* insert anak: cari induk dulu, lalu insert last anak */
    P = findElm(L, 1);
    insertLastAnak(P->lanak, alokasiAnak(11));
    insertLastAnak(P->lanak, alokasiAnak(12));
    insertLastAnak(P->lanak, alokasiAnak(13));

    P = findElm(L, 3);
    insertLastAnak(P->lanak, alokasiAnak(31));
    insertLastAnak(P->lanak, alokasiAnak(32));

    cout << "=== Setelah insert ===" << endl;
    printInfo(L);
    cout << "Jumlah induk: " << nbList(L) << endl << endl;

    /* delete last anak dari induk 1 */
    P = findElm(L, 1);
    delLastAnak(P->lanak, D);
    dealokasiAnak(D);
    cout << "=== Setelah delete last anak induk 1 ===" << endl;
    printInfo(L);
    cout << endl;

    /* delete induk 1 (anaknya ikut terhapus) */
    delP(L, 1);
    cout << "=== Setelah delete induk 1 ===" << endl;
    printInfo(L);
    cout << endl;

    /* cari anak */
    P = findElm(L, 3);
    Q = findElm(P->lanak, 32);
    cout << "Anak 32 pada induk 3: " << (Q != Nil ? "ditemukan" : "tidak ada") << endl;

    delAll(L);
    cout << "=== Setelah delAll ===" << endl;
    printInfo(L);
    return 0;
}