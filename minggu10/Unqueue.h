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