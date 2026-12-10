#include <iostream>
using namespace std;
int main() {
    setlocale(LC_ALL, "Russian");
    const int SIZE = 10;
    short* arr = new short[SIZE];
    cout << "Введите " << SIZE << " чисел типа short:" << endl;
    for (int i = 0; i < SIZE; i++) {
        cout << "Элемент [" << i << "]: ";
        cin >> arr[i];
    }
    cout << "\nСодержимое массива: ";
    for (int i = 0; i < SIZE; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    cout << "Адрес начала массива: " << arr << endl;
    cout << "\nРасстояние элементов от начала массива (в байтах):" << endl;
    for (int i = 0; i < SIZE; i++) {
        long long distance = (char*)(arr + i) - (char*)arr;
        cout << "Элемент [" << i << "] (значение: " << arr[i]
             << ") - смещение: " << distance << " байт" << endl;
    }
    delete[] arr;
    return 0;
}
