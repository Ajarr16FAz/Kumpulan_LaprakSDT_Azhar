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
