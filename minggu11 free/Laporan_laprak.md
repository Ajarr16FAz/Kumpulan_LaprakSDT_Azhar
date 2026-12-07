# <h1 align="center">Laporan Praktikum Modul 10 - TREE </h1>
<p align="center">Muhammad Azhar Nur Hafizh - 109082500049</p>

## Dasar Teori
Rekursif adalah teknik pemrograman di mana sebuah fungsi atau prosedur memanggil dirinya sendiri untuk menyelesaikan suatu masalah dengan cara memecahnya menjadi masalah yang lebih kecil dan serupa [1]. Tree (pohon) adalah struktur data non-linear yang menyusun elemen secara hierarkis dalam bentuk simpul (node) yang saling terhubung, dengan satu simpul teratas yang disebut akar (root) [1]. Karena struktur tree bersifat rekursif, yaitu setiap subtree adalah tree juga, hampir semua operasi pada tree paling alami dituliskan secara rekursif. Pada praktikum ini, tree yang digunakan adalah Binary Search Tree (BST) dengan representasi pointer, dan dipisahkan menjadi tiga bagian, yaitu file header (`bst.h`), file implementasi (`bst.cpp`), dan program utama (`main.cpp`).

### A. Konsep Dasar Rekursif<br/>
Rekursif bekerja dengan menyelesaikan masalah besar lewat penyelesaian masalah yang lebih kecil dari jenis yang sama.
#### 1. Pengertian dan Komponen Rekursif
Fungsi rekursif harus memiliki dua komponen utama [1]:
- **Base case (kasus dasar):** kondisi yang menghentikan pemanggilan diri sendiri dan mengembalikan nilai secara langsung.
- **Recursive case (kasus rekursif):** bagian yang memanggil fungsi itu sendiri dengan masukan yang makin mendekati base case.

Contoh klasik adalah faktorial, di mana `0! = 1` sebagai base case dan `n! = n × (n-1)!` sebagai recursive case.
#### 2. Cara Kerja Pemanggilan Rekursif
Setiap pemanggilan fungsi disimpan dalam call stack. Pemanggilan baru ditumpuk di atas pemanggilan sebelumnya hingga base case tercapai, lalu tumpukan diselesaikan satu per satu dari yang paling atas (fase unwinding) [1]. Jika base case tidak ada atau tidak pernah tercapai, pemanggilan akan terus bertambah sampai memori stack habis (stack overflow).
#### 3. Rekursif dan Iteratif
Setiap masalah rekursif pada dasarnya dapat diubah menjadi iteratif memakai perulangan. Rekursif menghasilkan kode yang ringkas dan mudah dibaca untuk masalah yang bersifat hierarkis seperti tree, tetapi membutuhkan memori tambahan untuk call stack. Iteratif umumnya lebih hemat memori, tetapi kodenya cenderung lebih panjang untuk struktur bercabang [1].

### B. Konsep Dasar Tree<br/>
Tree adalah struktur data hierarkis yang terdiri atas simpul dan hubungan induk-anak antar simpul.
#### 1. Terminologi Tree
Istilah-istilah penting pada tree meliputi [1]:
- **Root:** simpul teratas yang tidak memiliki induk.
- **Parent dan Child:** simpul yang berada tepat di atas disebut parent, dan simpul yang berada tepat di bawahnya disebut child.
- **Leaf:** simpul yang tidak memiliki anak.
- **Subtree:** tree yang berakar pada salah satu simpul anak.
- **Level dan Height:** level menunjukkan kedalaman simpul dari root, sedangkan height adalah jarak terpanjang dari root ke leaf.
- **Degree:** jumlah anak dari sebuah simpul.
#### 2. Binary Tree
Binary tree adalah tree yang setiap simpulnya memiliki paling banyak dua anak, yaitu anak kiri (left) dan anak kanan (right) [1]. Karena sifatnya, binary tree didefinisikan secara rekursif: sebuah binary tree adalah kosong, atau terdiri atas sebuah root dengan subtree kiri dan subtree kanan yang juga merupakan binary tree.
#### 3. Binary Search Tree (BST)
BST adalah binary tree dengan aturan urutan nilai: seluruh nilai pada subtree kiri lebih kecil dari nilai root, dan seluruh nilai pada subtree kanan lebih besar dari nilai root. Aturan ini berlaku pada setiap simpul [1]. Dengan aturan ini, pencarian data dapat dilakukan dengan membuang separuh tree pada setiap langkah, sehingga rata-rata berkompleksitas O(log n) pada tree yang seimbang.
#### 4. Kelebihan dan Keterbatasan
BST mendukung penyisipan, pencarian, dan penghapusan yang efisien serta menghasilkan data terurut lewat traversal inorder. Namun, jika data dimasukkan dalam keadaan sudah terurut, tree menjadi miring menyerupai linked list dan kompleksitasnya turun menjadi O(n) [1].

### C. Operasi pada Binary Search Tree<br/>
Seluruh operasi di bawah ini dituliskan secara rekursif dengan representasi pointer.
#### 1. Operasi Dasar
Operasi utama pada BST meliputi:
- `createTree`: membuat tree kosong (`root = NULL`).
- `insertNode`: menyisipkan nilai baru ke posisi yang sesuai. Jika tree kosong (base case), buat simpul baru. Jika nilai lebih kecil dari root, sisipkan ke subtree kiri. Jika lebih besar, sisipkan ke subtree kanan.
- `searchNode`: mencari nilai dengan membandingkannya dengan root, lalu menelusuri subtree kiri atau kanan. Base case-nya adalah tree kosong atau nilai ditemukan.
- `findMin` dan `findMax`: nilai terkecil berada pada simpul paling kiri, dan nilai terbesar berada pada simpul paling kanan.
- `deleteNode`: menghapus simpul dengan tiga kemungkinan kasus, yaitu simpul leaf, simpul dengan satu anak, dan simpul dengan dua anak (diganti dengan nilai minimum pada subtree kanan) [1].
- `height` dan `countNode`: menghitung tinggi tree dan jumlah simpul secara rekursif.
#### 2. Traversal Tree
Traversal adalah proses mengunjungi setiap simpul tepat satu kali. Pada binary tree terdapat tiga jenis traversal depth-first [1]:
- **Pre-order (root, kiri, kanan):** berguna untuk menyalin tree.
- **In-order (kiri, root, kanan):** pada BST menghasilkan data terurut menaik.
- **Post-order (kiri, kanan, root):** berguna untuk menghapus seluruh tree karena anak diproses sebelum induknya.

Ketiganya hanya berbeda pada urutan pemanggilan rekursif dan pencetakan data.
#### 3. Kondisi Batas (Base Case) pada Tree
Pada operasi tree, base case umumnya adalah kondisi tree atau subtree kosong (`root == NULL`). Kondisi ini harus selalu diperiksa lebih dahulu agar program tidak mengakses pointer kosong, yang dapat menyebabkan kesalahan saat program berjalan.

### D. ADT dan Modularisasi Program<br/>
Abstract Data Type (ADT) mengelompokkan tipe data beserta operasi-operasinya dalam satu kesatuan. Pada praktikum ini, ADT BST dipisahkan menjadi tiga file:
- `bst.h`: berisi definisi tipe (`infotype`, `address`, `Node`) dan prototype operasi.
- `bst.cpp`: berisi implementasi seluruh operasi secara rekursif.
- `main.cpp`: program utama yang memakai ADT tersebut.
Setiap `Node` menyimpan data (`info`) serta pointer ke anak kiri (`left`) dan anak kanan (`right`). Tree diakses melalui pointer `root`.

## Guided 

### 1. rekrusif.h
```c++
#ifndef REKRUSIF_H
#define REKRUSIF_H

int pangkat_2(int x);
#endif

```
### Penjelasan
File header ini berisi deklarasi fungsi int pangkat_2(int x); yang menjadi antarmuka antara program utama dan implementasi fungsi. Di dalamnya terdapat include guard #ifndef REKRUSIF_H, #define REKRUSIF_H, dan #endif yang mencegah file header yang sama dimasukkan lebih dari satu kali saat kompilasi, sehingga tidak terjadi kesalahan deklarasi ganda.


### 2. rekrusif.cpp
```c++
#include "rekrusif.h"

int pangkat_2(int x) {
    if (x == 0) {
        return 1;
    } 
    else {
        return 2 * pangkat_2(x - 1);
    }
}

``` 
### Penjelasan
File ini berisi implementasi fungsi pangkat_2 yang menghitung 2 pangkat x secara rekursif. Fungsi memiliki base case, yaitu ketika x == 0 fungsi langsung mengembalikan nilai 1 karena 2⁰ = 1, dan recursive case, yaitu ketika x bukan 0 fungsi mengembalikan 2 * pangkat_2(x - 1). Setiap pemanggilan mengurangi x satu per satu sampai mencapai base case, lalu hasilnya dikalikan kembali satu per satu saat pemanggilan selesai. Sebagai contoh, untuk x = 3 perhitungannya menjadi 2 × 2 × 2 × 1 = 8.


### 3. main.cpp
```c++
#include <iostream>
#include "rekrusif.h"

using namespace std;

int main(){
    int x;
    cout << "Menghitung pangkat 2 secara rekrusif" <<endl;
    cout << "Masukkan nilai x : ";
    cin >> x;

    if (x < 0){
        cout << "Nilai x harus >= 0" << endl;
    } else {
        cout << "Hasil pangkat 2 dari " << x << " adalah : " << pangkat_2(x) << endl;
    }

    return 0;
}

```
### Penjelasan
File ini adalah program utama yang meminta pengguna memasukkan nilai x. Program lebih dulu memeriksa apakah x < 0. Jika ya, program menampilkan pesan bahwa nilai x harus lebih besar atau sama dengan 0, karena nilai negatif tidak akan pernah mencapai base case dan membuat rekursi berjalan tanpa henti hingga terjadi stack overflow. Jika x >= 0, program memanggil fungsi pangkat_2(x) dari rekrusif.cpp dan menampilkan hasilnya ke layar. File ini dapat memakai fungsi tersebut karena menyertakan rekrusif.h lewat #include "rekrusif.h".

##### Output guided
![Output 1](ss/fotoguided1.png)



## Unguided

### 1. soal
### nama file
```c++

```
### 2. soal
### nama file
```c++

```

### 3. soal
### nama file
```c++

```
##### Output Unguided
![Output 1](ss/fotoUnguided1.png)

## Kesimpulan


## Referensi
[1] Modul 10 Praktikum Struktur Data: Rekursif dan Tree.
[2] Makalah Matematika Diskrit 2018: Binary Search Tree dan pencarian rekursif. Institut Teknologi Bandung. Diakses melalui https://informatika.stei.itb.ac.id/~rinaldi.munir/Matdis/2018-2019/Makalah/Makalah-Matdis-2018-016.pdf