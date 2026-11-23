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