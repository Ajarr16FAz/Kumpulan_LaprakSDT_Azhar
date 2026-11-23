# <h1 align="center">Laporan Praktikum Modul 8 - QUEUE </h1>
<p align="center">Muhammad Azhar Nur Hafizh - 109082500049</p>

## Dasar Teori
Queue atau antrean adalah struktur data linear yang proses penambahan elemennya dilakukan pada satu ujung, yaitu belakang (tail), sedangkan penghapusan elemennya dilakukan pada ujung lainnya, yaitu depan (head). Karena itu, elemen yang pertama masuk akan menjadi elemen pertama yang dikeluarkan, atau yang dikenal dengan prinsip FIFO (First In First Out) [1]. Pada praktikum ini, queue direpresentasikan menggunakan array dan dipisahkan menjadi tiga bagian, yaitu file header (`queue.h`), file implementasi (`queue.cpp`), dan program utama (`main.cpp`).

### A. Konsep Dasar Queue<br/>
Queue bekerja seperti antrean dalam kehidupan sehari-hari.
#### 1. Pengertian dan Prinsip FIFO
Queue merupakan struktur data yang dapat diumpamakan seperti antrean pada loket pembelian tiket kereta api: orang yang pertama kali masuk antrean akan dilayani lebih dulu, dan yang terakhir masuk akan dilayani paling akhir [1]. Berbeda dengan stack yang hanya memakai satu ujung (LIFO), queue memakai dua ujung, yaitu head untuk pengambilan dan tail untuk penyisipan.
#### 2. Operasi Dasar Queue
Operasi utama pada queue meliputi:
- `enqueue` (insert): menambahkan elemen pada akhir antrean (tail).
- `dequeue` (delete): menghapus elemen pada awal antrean (head) dan mengembalikan nilainya.
- `isEmpty`: memeriksa apakah queue kosong.
- `isFull`: memeriksa apakah queue penuh [1].

Pada praktikum ini, operasi tersebut diwujudkan dalam prosedur `createQueue`, `isEmptyQueue`, `isFullQueue`, `enqueue`, `dequeue`, dan `printInfo`.
#### 3. Kondisi Batas Queue
Queue memiliki dua kondisi batas. Kondisi kosong terjadi ketika tidak ada elemen di dalam antrean, yang pada praktikum ini ditandai dengan `head = -1` dan `tail = -1`. Kondisi penuh terjadi ketika antrean sudah mencapai kapasitas maksimum array. Kedua kondisi ini harus diperiksa sebelum `enqueue` dan `dequeue` dijalankan agar tidak terjadi kesalahan akses data.

### B. Implementasi Queue<br/>
Queue dapat dibangun dengan dua pendekatan umum, yaitu array (representasi tabel) dan linked list (representasi pointer) [1].
#### 1. Perbedaan Representasi Tabel dan Pointer
Pada representasi tabel, jumlah elemen queue terbatas dan tidak ada manajemen memori. Pada representasi pointer, jumlah elemen tidak terbatas dan memerlukan manajemen memori berupa alokasi dan dealokasi [1]. Praktikum ini menggunakan representasi tabel dengan array berkapasitas 5 elemen.
#### 2. Penunjuk Head dan Tail
Pada queue berbasis array, variabel `head` menandai indeks elemen terdepan dan variabel `tail` menandai indeks elemen terakhir. Saat `enqueue`, nilai `tail` dimajukan lalu data disimpan pada posisi tersebut. Saat `dequeue`, data pada posisi `head` diambil lalu antrean disesuaikan sesuai mekanisme yang dipakai [1].
#### 3. Mekanisme Queue pada Representasi Tabel
Terdapat tiga alternatif mekanisme yang diterapkan pada praktikum ini [1]:
- **Alternatif 1 (head diam, tail bergerak):** `head` selalu berada di indeks awal selama queue tidak kosong, dan hanya `tail` yang bergerak maju saat penambahan. Saat `dequeue`, seluruh elemen setelah `head` digeser satu posisi ke depan lalu `tail` mundur. Cara ini mencerminkan pergeseran orang yang mengantre di dunia nyata, tetapi kurang efisien karena adanya proses penggeseran.
- **Alternatif 2 (head bergerak, tail bergerak):** `head` maju ketika elemen dihapus sehingga tidak perlu ada penggeseran pada `dequeue`. Kekurangannya, dapat terjadi kondisi penuh semu, yaitu `tail` sudah mencapai indeks maksimum padahal masih ada ruang kosong di depan `head`. Pada kondisi ini elemen harus digeser untuk menciptakan ruang kosong.
- **Alternatif 3 (head dan tail berputar):** `head` dan `tail` bergerak melingkar, sehingga setelah mencapai indeks maksimum akan kembali ke indeks awal. Mekanisme ini disebut circular buffer. Cara ini efisien karena tidak memerlukan penggeseran elemen.
#### 4. Kelebihan dan Keterbatasan
Queue berbasis array memiliki akses langsung melalui indeks dan implementasinya sederhana. Namun, ukurannya bersifat tetap karena ditentukan saat deklarasi. Setiap alternatif juga memiliki konsekuensi tersendiri: Alternatif 1 membutuhkan penggeseran saat `dequeue`, Alternatif 2 bisa mengalami penuh semu, dan Alternatif 3 menyelesaikan kedua masalah tersebut dengan perhitungan indeks melingkar [1].

### C. ADT dan Modularisasi Program<br/>
Abstract Data Type (ADT) mengelompokkan tipe data beserta operasi-operasinya dalam satu kesatuan. Pada praktikum ini, ADT Queue dipisahkan menjadi tiga file:
- `queue.h`: berisi definisi tipe (`infotype`, `Queue`) dan prototype operasi.
- `queue.cpp`: berisi implementasi seluruh operasi.
- `main.cpp`: program utama yang memakai ADT tersebut.

Pemisahan ini membuat kode lebih rapi dan mudah dipakai ulang. Konsekuensinya, semua file `.cpp` harus dikompilasi bersamaan agar tidak muncul error `undefined reference` saat proses linking.

## Guided 

### 1. queue.h

```C++

#ifndef QUEUE_H_INCLUDE
#define QUEUE_H_INCLUDE

#include <iostream>

#define Nil NULL

typedef int infotype;
typedef bool boolean;
typedef struct elmQ *address;

struct elmQ {
    infotype info;
    address next;
};

struct queue {
    address head;
    address tail;
};

typedef struct queue queue;

boolean isEmpty(queue Q);
void CreateQueue(queue &Q);

address alokasi(infotype X);
void dealokasi(address P);

address findElm(queue Q, infotype X);
boolean fFindElm(queue Q, address P);

void insert(queue &Q, address P);
void deleteQueue(queue &Q, address &P);

void printInfo(queue Q);
int nbList(queue Q);
void delAll(queue &Q);

#endif

```
File queue.h merupakan file deklarasi yang berfungsi untuk mendefinisikan struktur data Queue serta mendeklarasikan fungsi-fungsi yang akan digunakan dalam program.

Pada file ini terdapat struktur elmQ yang menyimpan data berupa integer (info) dan pointer (next) untuk menunjuk ke elemen berikutnya. Selain itu, terdapat struktur queue yang memiliki dua pointer, yaitu head sebagai penunjuk elemen pertama dan tail sebagai penunjuk elemen terakhir.

File ini juga berisi prototype fungsi seperti isEmpty(), CreateQueue(), alokasi(), insert(), deleteQueue(), dan fungsi lainnya yang digunakan untuk mengelola Queue.
### 2. queue.cpp

```C++

#include "queue.h"
#include <iostream>
#include <new>

using namespace std;

boolean isEmpty(queue Q) {
    return (Q.head == Nil);
}

void CreateQueue(queue &Q) {
    Q.head = Nil;
    Q.tail = Nil;
}

address alokasi(infotype X) {
    address P = new (nothrow) elmQ;

    if (P != Nil) {
        P->info = X;
        P->next = Nil;
    }

    return P;
}

void dealokasi(address P) {
    delete P;
}

address findElm(queue Q, infotype X) {
    address P = Q.head;

    while (P != Nil) {
        if (P->info == X) {
            return P;
        }

        P = P->next;
    }

    return Nil;
}

boolean fFindElm(queue Q, address P) {
    address R = Q.head;

    while (R != Nil) {
        if (R == P) {
            return true;
        }

        R = R->next;
    }

    return false;
}

void insert(queue &Q, address P) {
    if (P == Nil) {
        return;
    }

    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        Q.tail->next = P;
        Q.tail = P;
    }
}

void deleteQueue(queue &Q, address &P) {
    if (isEmpty(Q)) {
        P = Nil;
        return;
    }

    P = Q.head;

    if (Q.head == Q.tail) {
        Q.head = Nil;
        Q.tail = Nil;
    } else {
        Q.head = Q.head->next;
    }

    P->next = Nil;
}

void printInfo(queue Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong" << endl;
    } else {
        address P = Q.head;

        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }

        cout << endl;
    }
}

int nbList(queue Q) {
    int jumlah = 0;
    address P = Q.head;

    while (P != Nil) {
        jumlah++;
        P = P->next;
    }

    return jumlah;
}

void delAll(queue &Q) {
    address P;

    while (!isEmpty(Q)) {
        deleteQueue(Q, P);
        dealokasi(P);
    }
}

```
File queue.cpp merupakan file implementasi yang berisi isi dari fungsi-fungsi yang telah dideklarasikan pada queue.h.
Pada file ini, setiap fungsi memiliki tugas masing-masing, seperti membuat Queue kosong, mengalokasikan dan membebaskan memori, mencari elemen, menambahkan elemen ke bagian belakang Queue, serta menghapus elemen dari bagian depan Queue.
Selain itu, terdapat fungsi printInfo() untuk menampilkan seluruh isi Queue, nbList() untuk menghitung jumlah elemen, dan delAll() untuk menghapus seluruh elemen yang tersimpan.

### 3. main.cpp

```C++

#include "queue.h"
#include <iostream>

using namespace std;

int main() {
    queue Q;
    address P;

    CreateQueue(Q);

    cout << "===== PROGRAM ADT QUEUE =====" << endl;

    cout << "\n1. Membuat Queue Kosong" << endl;
    if (isEmpty(Q)) {
        cout << "Queue berhasil dibuat dan masih kosong." << endl;
    }

    cout << "\n2. Menambahkan Elemen Queue" << endl;

    P = alokasi(10);
    insert(Q, P);

    P = alokasi(20);
    insert(Q, P);

    P = alokasi(30);
    insert(Q, P);

    cout << "Isi Queue: ";
    printInfo(Q);

    cout << "Jumlah Elemen: " << nbList(Q) << endl;

    cout << "\n3. Mencari Elemen Queue" << endl;

    P = findElm(Q, 20);

    if (P != Nil) {
        cout << "Elemen 20 ditemukan." << endl;
    } else {
        cout << "Elemen 20 tidak ditemukan." << endl;
    }

    cout << "\n4. Mengecek Address Elemen" << endl;

    if (fFindElm(Q, P)) {
        cout << "Address elemen terdapat dalam Queue." << endl;
    } else {
        cout << "Address elemen tidak terdapat dalam Queue." << endl;
    }

    cout << "\n5. Menghapus Elemen Pertama" << endl;

    deleteQueue(Q, P);

    if (P != Nil) {
        cout << "Elemen yang dihapus: " << P->info << endl;
        dealokasi(P);
    }

    cout << "Isi Queue sekarang: ";
    printInfo(Q);

    cout << "Jumlah Elemen: " << nbList(Q) << endl;

    cout << "\n6. Menghapus Semua Elemen Queue" << endl;

    delAll(Q);

    if (isEmpty(Q)) {
        cout << "Semua elemen berhasil dihapus." << endl;
    }

    cout << "Jumlah Elemen: " << nbList(Q) << endl;

    cout << "\n===== PROGRAM SELESAI =====" << endl;

    return 0;
}

```
Program diawali dengan membuat Queue kosong menggunakan CreateQueue(). Selanjutnya, program menambahkan beberapa elemen, menampilkan isi Queue, mencari elemen tertentu, mengecek alamat elemen, dan menghapus elemen pertama.
Pada bagian akhir, program menjalankan delAll() untuk menghapus seluruh elemen yang tersisa. Dengan adanya file ini, seluruh fungsi yang terdapat pada queue.cpp dapat diuji secara langsung.

##### Output guided
![Output 1 ](guided1.png)

## Unguided 

### 1. Buatlah ADT Queue menggunakan ARRAY sebagai berikut di dalam file “queue.h”:
### Unqueu.h
```c++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

typedef int infotype;

const int MAX_QUEUE = 5;

struct Queue {
    infotype info[MAX_QUEUE];
    int head;
    int tail;
};

/* membuat queue kosong, head = -1 dan tail = -1 */
void createQueue(Queue &Q);

/* mengembalikan true jika queue kosong */
bool isEmptyQueue(Queue Q);

/* mengembalikan true jika queue penuh */
bool isFullQueue(Queue Q);

/* menambahkan elemen x pada akhir queue */
void enqueue(Queue &Q, infotype x);

/* mengambil elemen terdepan queue, mengembalikan nilainya */
infotype dequeue(Queue &Q);

/* menampilkan head, tail, dan seluruh isi queue */
void printInfo(Queue Q);

#endif

```

### Unmain.cpp
```C++
#include "Unqueue.h"

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue info" << endl;
    cout << "----------------------" << endl;

    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);

    return 0;
}
```

### Output Unguided 1 :

##### Output 1

File header `Unqueue.h` mendefinisikan ADT Queue dengan representasi array untuk menyimpan bilangan bulat. Di dalamnya terdapat include guard `QUEUE_H` untuk menghindari file dimuat berulang kali, `typedef int infotype` sebagai tipe data elemen, konstanta `MAX_QUEUE` bernilai 5 sebagai kapasitas antrean, serta struct `Queue` yang berisi array `info` berkapasitas 5 elemen dan dua variabel penunjuk, yaitu `head` untuk elemen terdepan dan `tail` untuk elemen terakhir. Queue dinyatakan kosong jika `head` dan `tail` bernilai -1. File ini juga memuat prototype enam operasi, yaitu `createQueue` untuk membentuk queue kosong, `isEmptyQueue` untuk memeriksa apakah queue kosong, `isFullQueue` untuk memeriksa apakah queue penuh, `enqueue` untuk menambahkan elemen pada akhir antrean, `dequeue` untuk mengambil elemen terdepan dan mengembalikan nilainya, dan `printInfo` untuk menampilkan nilai `head`, `tail`, beserta seluruh isi queue. Seluruh operasi mengikuti prinsip FIFO (First In First Out), sedangkan isi dari setiap fungsinya ditulis pada file `Unqueue1.cpp`, `Unqueue2.cpp`, dan `Unqueue3.cpp`.

### Unmain.cpp
File `Unmain.cpp` adalah program utama yang menguji seluruh operasi queue pada soal dan dipakai bersama oleh ketiga alternatif. Program dimulai dengan mencetak "Hello World", membuat queue kosong lewat `createQueue`, lalu mencetak judul tabel `H - T` dan `Queue info`. Setelah itu `printInfo` dipanggil untuk menampilkan antrean kosong (`-1 - -1`). Selanjutnya program melakukan `enqueue` nilai 5, 2, dan 7, kemudian `dequeue` satu kali sehingga 5 keluar lebih dulu sesuai prinsip FIFO, lalu `enqueue` nilai 4, dan `dequeue` dua kali berturut-turut sehingga 2 dan 7 keluar, menyisakan 4. Setiap operasi diikuti `printInfo` untuk memperlihatkan perubahan `head`, `tail`, dan isi antrean. Pada Alternatif 1, `head` tetap 0 dan isi antrean digeser sehingga baris terakhir tercetak `0 - 0 | 4`. Pada Alternatif 2 dan 3 yang hasilnya sama untuk program ini, `head` ikut bergerak maju sehingga tercetak `1 - 2 | 2 7`, `1 - 3 | 2 7 4`, `2 - 3 | 7 4`, dan `3 - 3 | 4`. Perbedaan Alternatif 2 dan 3 belum terlihat di sini karena `tail` tidak pernah mencapai indeks terakhir.


### 2. Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 2 (head bergerak, tail bergerak).
### Unqueue1.cpp
```C++
#include "Unqueue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == -1 && Q.tail == -1;
}

bool isFullQueue(Queue Q) {
    return Q.tail == MAX_QUEUE - 1;
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
        return;
    }
    if (isEmptyQueue(Q)) {
        Q.head = 0;
        Q.tail = 0;
    } else {
        Q.tail++;
    }
    Q.info[Q.tail] = x;
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) {
        createQueue(Q);                 // elemen terakhir, queue jadi kosong
    } else {
        for (int i = Q.head; i < Q.tail; i++) {
            Q.info[i] = Q.info[i + 1];  // geser elemen ke depan
        }
        Q.tail--;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << "\t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i] << " ";
        }
    }
    cout << endl;
}
```

### Unqueue2.cpp
```C++
#include "Unqueue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == -1 && Q.tail == -1;
}

/* penuh sungguhan: head di awal dan tail di akhir */
bool isFullQueue(Queue Q) {
    return Q.head == 0 && Q.tail == MAX_QUEUE - 1;
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
        return;
    }
    if (isEmptyQueue(Q)) {
        Q.head = 0;
        Q.tail = 0;
    } else if (Q.tail == MAX_QUEUE - 1) {
        /* penuh semu: geser elemen ke awal array */
        int n = Q.tail - Q.head + 1;
        for (int i = 0; i < n; i++) {
            Q.info[i] = Q.info[Q.head + i];
        }
        Q.head = 0;
        Q.tail = n;
    } else {
        Q.tail++;
    }
    Q.info[Q.tail] = x;
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) {
        createQueue(Q);                 // elemen terakhir, queue jadi kosong
    } else {
        Q.head++;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << "\t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i] << " ";
        }
    }
    cout << endl;
}
```

### Unqueue3.cpp
```C++
#include "Unqueue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == -1 && Q.tail == -1;
}

/* penuh jika successor dari tail adalah head */
bool isFullQueue(Queue Q) {
    return !isEmptyQueue(Q) && (Q.tail + 1) % MAX_QUEUE == Q.head;
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
        return;
    }
    if (isEmptyQueue(Q)) {
        Q.head = 0;
        Q.tail = 0;
    } else {
        Q.tail = (Q.tail + 1) % MAX_QUEUE;
    }
    Q.info[Q.tail] = x;
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) {
        createQueue(Q);                 // elemen terakhir, queue jadi kosong
    } else {
        Q.head = (Q.head + 1) % MAX_QUEUE;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << "\t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        int i = Q.head;
        while (true) {
            cout << Q.info[i] << " ";
            if (i == Q.tail) break;
            i = (i + 1) % MAX_QUEUE;
        }
    }
    cout << endl;
}
```
### Output Unguided 2 :
![Output Program 2](ungui2.png)

### Unqueue1.cpp, Unqueue2.cpp, dan Unqueue3.cpp
Ketiga file ini berisi implementasi dari semua operasi yang dideklarasikan di `Unqueue.h`, dengan isi yang berbeda sesuai mekanisme queue yang diminta pada tiap soal. Fungsi `createQueue` pada ketiganya sama, yaitu mengisi `head` dan `tail` dengan -1, `isEmptyQueue` bernilai benar jika keduanya -1, dan `printInfo` mencetak pasangan `head - tail` diikuti seluruh elemen dari `head` sampai `tail`, atau tulisan `empty queue` jika antrean kosong. Perbedaannya ada pada cara `head` dan `tail` bergerak. Pada `Unqueue1.cpp` (Alternatif 1, head diam, tail bergerak), `head` selalu bernilai 0 selama antrean tidak kosong dan antrean dianggap penuh jika `tail` berada di indeks terakhir. Saat `enqueue`, hanya `tail` yang maju, sedangkan saat `dequeue`, seluruh elemen setelah `head` digeser satu posisi ke depan lalu `tail` mundur satu langkah. Cara ini mirip orang yang maju satu langkah saat antrean di depannya selesai dilayani, tetapi kurang efisien karena ada proses penggeseran. Pada `Unqueue2.cpp` (Alternatif 2, head bergerak, tail bergerak), `dequeue` hanya memajukan `head` sehingga tidak ada penggeseran. Antrean dianggap penuh jika `head` di indeks 0 dan `tail` di indeks terakhir. Jika `tail` sudah di indeks terakhir tetapi `head` belum di 0 (kondisi penuh semu), `enqueue` lebih dulu menggeser seluruh elemen ke awal array untuk membuat ruang kosong. Pada `Unqueue3.cpp` (Alternatif 3, head dan tail berputar), kenaikan `head` dan `tail` dihitung dengan operator modulo `% MAX_QUEUE` sehingga setelah mencapai indeks terakhir keduanya kembali ke indeks 0. Antrean dianggap penuh jika elemen setelah `tail` adalah `head`, sehingga seluruh ruang array dapat terpakai tanpa penggeseran. Pada ketiganya, `enqueue` pada antrean penuh menampilkan pesan "Queue penuh!", dan `dequeue` pada antrean kosong menampilkan pesan "Queue kosong!". Jika elemen yang diambil adalah satu-satunya elemen, `head` dan `tail` dikembalikan ke -1.

### 3. Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 3 (head dan tail berputar).
```C++
#include "Unqueue.h"
int main() {
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue info" << endl;
    cout << "----------------------" << endl;

    for (int i = 1; i <= 5; i++) {
        enqueue(Q, i); printInfo(Q);
    }
    enqueue(Q, 99);                 // antrean penuh
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);
    enqueue(Q, 6); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    enqueue(Q, 8);                  // penuh lagi
    while (!isEmptyQueue(Q)) {
        dequeue(Q); printInfo(Q);
    }
    dequeue(Q);                     // antrean kosong

    return 0;
}
```
### Output Unguided 3 :

##### Output 1
![Output Program 3](ungui3.png)

### Unmain_extra.cpp
File `Unmain_extra.cpp` adalah program uji tambahan untuk memperlihatkan perbedaan Alternatif 2 dan Alternatif 3 yang tidak terlihat pada `Unmain.cpp`. Program mengisi antrean dengan nilai 1 sampai 5 hingga penuh, lalu mencoba `enqueue` nilai 99 sehingga muncul pesan "Queue penuh!". Setelah itu `dequeue` dilakukan dua kali sehingga 1 dan 2 keluar, lalu `enqueue` nilai 6 dan 7, dan `enqueue` nilai 8 yang kembali memunculkan pesan antrean penuh. Terakhir, antrean dikosongkan dengan `dequeue` berulang, dan satu `dequeue` tambahan memunculkan pesan "Queue kosong!". Pada Alternatif 2, saat nilai 6 ditambahkan `tail` sudah di indeks terakhir sedangkan `head` bernilai 2, sehingga elemen digeser ke awal dan antrean berubah dari `2 - 4 | 3 4 5` menjadi `0 - 3 | 3 4 5 6`. Pada Alternatif 3 tidak ada penggeseran, karena `tail` berputar ke indeks 0 sehingga antrean menjadi `2 - 0 | 3 4 5 6` dan kemudian `2 - 1 | 3 4 5 6 7`. Hasil ini menunjukkan bahwa Alternatif 3 lebih efisien karena tidak perlu memindahkan elemen untuk memanfaatkan ruang kosong di depan `head`.

## Kesimpulan
Berdasarkan seluruh praktikum ini, dapat disimpulkan bahwa Queue adalah struktur data linear yang bekerja dengan prinsip FIFO (First In First Out), sehingga data yang pertama dimasukkan menjadi data yang pertama dikeluarkan. Berbeda dengan stack yang hanya memakai satu ujung, queue memakai dua ujung, yaitu `tail` untuk penyisipan (`enqueue`) dan `head` untuk penghapusan (`dequeue`). Queue dapat direpresentasikan menggunakan array dengan bantuan variabel `head` dan `tail`, dan seluruh operasinya, yaitu `createQueue`, `isEmptyQueue`, `isFullQueue`, `enqueue`, `dequeue`, dan `printInfo`, mengacu pada kedua penunjuk tersebut. Pada unguided 1, mekanisme Alternatif 1 (head diam, tail bergerak) berhasil diterapkan dan menghasilkan urutan data yang sesuai prinsip FIFO, tetapi proses `dequeue` memerlukan penggeseran seluruh elemen sehingga kurang efisien. Pada unguided 2, mekanisme Alternatif 2 (head bergerak, tail bergerak) menghilangkan proses penggeseran saat `dequeue`, namun dapat menimbulkan kondisi penuh semu, yaitu `tail` sudah mencapai indeks maksimum padahal masih ada ruang kosong di depan `head`. Pada unguided 3, mekanisme Alternatif 3 (head dan tail berputar) atau circular buffer mengatasi kedua kekurangan tersebut karena indeks kembali ke awal setelah mencapai batas array, sehingga ruang kosong dapat dimanfaatkan kembali tanpa penggeseran elemen. Dari ketiga mekanisme tersebut, dapat disimpulkan bahwa pemilihan cara pengelolaan `head` dan `tail` sangat memengaruhi efisiensi dan pemakaian ruang array. Selain itu, praktikum ini menegaskan pentingnya pemisahan program ke dalam file header (`queue.h`), implementasi (`queue.cpp`), dan program utama (`main.cpp`), serta kewajiban mengompilasi semua file `.cpp` secara bersamaan agar tidak muncul error `undefined reference` saat proses linking.

## Referensi
[1] Modul Praktikum Struktur Data, Modul 8 Queue. Telkom University.
<br>[2] Selamet, R. (2016). Implementasi Struktur Data List, Queue dan Stack dalam Java. Media Informatika, 15(3). Diakses melalui https://jurnal.likmi.ac.id/Jurnal/11_2016/112016_03_Rachmat.pdf