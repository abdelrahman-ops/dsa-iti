
#include <iostream>
using namespace std;

void insertionSort(int Arr[], int Size) {

    for(int i = 1; i < Size; i++) {

        int key = Arr[i];
        int j = i - 1;

        while(j >= 0 && Arr[j] > key) {
            Arr[j + 1] = Arr[j];
            j--;
        }

        Arr[j + 1] = key;
    }
}

void print(int Array[], int Size) {

    cout << "Sorted array: [";

    for(int i = 0; i < Size; i++) {
        cout << Array[i];

        if(i < Size - 1)
            cout << ", ";
    }

    cout << "]" << endl;
}

int main() {

    int S;

    cout << "Enter size: ";
    cin >> S;

    int Arr[S];

    cout << "Enter elements: ";

    for(int i = 0; i < S; i++) {
        cin >> Arr[i];
    }

    insertionSort(Arr, S);

    print(Arr, S);

    return 0;
}
