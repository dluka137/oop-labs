#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;
class ProgramError {
protected:
    string message;
public:
    ProgramError(string msg) : message(msg) {}
    virtual void print() const {
        cout << "Ошибка в программе: " << message << endl;
    }
    virtual ~ProgramError() {}
};
class InsufficientPrivileges : public ProgramError {
public:
    InsufficientPrivileges(string msg) : ProgramError(msg) {}
    void print() const override {
        cout << "[Недостаточно привилегий]: " << message << endl;
    }
};
class ConversionError : public ProgramError {
public:
    ConversionError(string msg) : ProgramError(msg) {}
    void print() const override {
        cout << "[Ошибка преобразования]: " << message << endl;
    }
};
class ImpossibleConversion : public ProgramError {
public:
    ImpossibleConversion(string msg) : ProgramError(msg) {}
    void print() const override {
        cout << "[Невозможно преобразовать значение]: " << message << endl;
    }
};
class CannotCastToInterface : public ProgramError {
public:
    CannotCastToInterface(string msg) : ProgramError(msg) {}
    void print() const override {
        cout << "[Невозможно привести к интерфейсу]: " << message << endl;
    }
};
template <typename T>
class PointerArray {
private:
    T** arr;
    int capacity;
public:
    PointerArray(int size) : capacity(size) {
        if (capacity <= 0) {
            throw invalid_argument("Размер массива должен быть больше нуля.");
        }
        arr = new T*[capacity];
        for (int i = 0; i < capacity; ++i) {
            arr[i] = nullptr;
        }
    }
    ~PointerArray() {
        for (int i = 0; i < capacity; ++i) {
            if (arr[i] != nullptr) {
                delete arr[i];
            }
        }
        delete[] arr;
    }
    T*& operator[](int index) {
        if (index < 0 || index >= capacity) {
            throw out_of_range("Индекс вне диапазона массива!");
        }
        return arr[index];
    }
    int getSize() const {
        return capacity;
    }
};
int main() {
    setlocale(LC_ALL, "Russian");
    cout << "=== ЛАБОРАТОРНАЯ РАБОТА №4. ВАРИАНТ 6 ===" << endl << endl;
    cout << "--- 1. Иерархия классов ошибок ---" << endl;
    ProgramError* errors[4];
    errors[0] = new InsufficientPrivileges("Уровень доступа менее 5.");
    errors[1] = new ConversionError("Не удалось привести int к string.");
    errors[2] = new ImpossibleConversion("Строка не является числом.");
    errors[3] = new CannotCastToInterface("Класс не реализует интерфейс Serializable.");
    for (int i = 0; i < 4; ++i) {
        errors[i]->print();
        delete errors[i];
    }
    cout << endl;
    cout << "--- 2. Шаблонный класс PointerArray ---" << endl;
    PointerArray<int> intArray(3);
    intArray[0] = new int(10);
    intArray[1] = new int(20);
    intArray[2] = new int(30);
    cout << "Массив int: ";
    for (int i = 0; i < intArray.getSize(); ++i) {
        cout << *intArray[i] << " ";
    }
    cout << endl;
    PointerArray<string> strArray(2);
    strArray[0] = new string("Привет");
    strArray[1] = new string("Мир");
    cout << "Массив string: ";
    for (int i = 0; i < strArray.getSize(); ++i) {
        cout << *strArray[i] << " ";
    }
    cout << endl;
    PointerArray<ProgramError> errArray(2);
    errArray[0] = new InsufficientPrivileges("Ошибка в errArray 1");
    errArray[1] = new ConversionError("Ошибка в errArray 2");
    cout << "Массив ошибок: " << endl;
    for (int i = 0; i < errArray.getSize(); ++i) {
        errArray[i]->print();
    }
    cout << endl;
    cout << "--- 3. Проверка выхода за границы массива ---" << endl;
    try {
        cout << "Пытаемся обратиться к intArray[5] (размер 3)..." << endl;
        intArray[5] = new int(99);
    }
    catch (const out_of_range& e) {
        cerr << "Поймано исключение (out_of_range): " << e.what() << endl;
    }
    cout << endl << "Программа успешно завершена. Память очищена." << endl;
    return 0;
}
