#include <iostream>
#include <string>
#include <windows.h>
using namespace std;
class Publication {
protected:
    string title;
    float price;
public:
    Publication() {
        title = "Без названия";
        price = 0;
    }
    void getdata() {
        cout << "Название: ";
        getline(cin >> ws, title);
        cout << "Цена: ";
        cin >> price;
    }
    void putdata() {
        cout << "Название: " << title << endl;
        cout << "Цена: " << price << endl;
    }
};
class Sales {
protected:
    float sales[3];
public:
    Sales() {
        for (int i = 0; i < 3; i++) sales[i] = 0;
    }
    void getdata() {
        cout << "Продажи за 3 месяца:" << endl;
        for (int i = 0; i < 3; i++) {
            cout << "Месяц " << i + 1 << ": ";
            cin >> sales[i];
        }
    }
    void putdata() {
        cout << "Продажи за 3 месяца: ";
        for (int i = 0; i < 3; i++) {
            cout << sales[i] << " ";
        }
        cout << endl;
    }
};
class Book : public Publication, public Sales {
private:
    int pages;
public:
    Book() {
        pages = 0;
    }
    void getdata() {
        Publication::getdata();
        cout << "Количество страниц: ";
        cin >> pages;
        Sales::getdata();
    }
    void putdata() {
        cout << "\n--- Книга ---" << endl;
        Publication::putdata();
        cout << "Количество страниц: " << pages << endl;
        Sales::putdata();
    }
};
class Type : public Publication, public Sales {
private:
    int minutes;
public:
    Type() {
        minutes = 0;
    }
    void getdata() {
        Publication::getdata();
        cout << "Время записи (минуты): ";
        cin >> minutes;
        Sales::getdata();
    }
    void putdata() {
        cout << "\n--- Аудиокнига ---" << endl;
        Publication::putdata();
        cout << "Время записи: " << minutes << " мин." << endl;
        Sales::putdata();
    }
};
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");
    Book b;
    Type t;
    cout << "=== Ввод книги ===" << endl;
    b.getdata();
    cout << "\n=== Ввод аудиокниги ===" << endl;
    t.getdata();
    cout << "\n=== Вывод данных ===" << endl;
    b.putdata();
    t.putdata();
    return 0;
}
