#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;
long long safeFactorial(int n) {
    if (n < 0) {
        throw underflow_error("Аргумент не может быть отрицательным (underflow_error).");
    }
    long long result = 1;
    for (int i = 1; i <= n; ++i) {
        result *= i;
        if (result < 0) {
            throw underflow_error("Результат вычислений вышел за нижнюю границу типа (underflow_error).");
        }
    }
    return result;
}
int main() {
    setlocale(LC_ALL, "Russian");
    cout << "=== ДОПОЛНИТЕЛЬНОЕ ЗАДАНИЕ (ВАРИАНТ 4: underflow_error) ===" << endl << endl;
    cout << "--- Тест 1: Корректный факториал ---" << endl;
    try {
        cout << "Факториал 5 = " << safeFactorial(5) << endl;
    }
    catch (const underflow_error& e) {
        cerr << "Ошибка: " << e.what() << endl;
    }
    cout << endl << "--- Тест 2: Отрицательный аргумент ---" << endl;
    try {
        cout << "Факториал -3 = " << safeFactorial(-3) << endl;
    }
    catch (const underflow_error& e) {
        cerr << "Поймано исключение (underflow_error): " << e.what() << endl;
    }
    cout << endl << "--- Тест 3: Переполнение (underflow) ---" << endl;
    try {
        cout << "Факториал 25 = " << safeFactorial(25) << endl;
    }
    catch (const underflow_error& e) {
        cerr << "Поймано исключение (underflow_error): " << e.what() << endl;
    }
    cout << endl << "Программа завершена." << endl;
    return 0;
}
