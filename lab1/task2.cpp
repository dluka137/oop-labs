#include <iostream>
#include <string>
using namespace std;
class Book {
private:
    string author;
    string title;
    int type; // 1 - художественная, 2 - техническая
public:
    Book() {
        author = "Неизвестен";
        title = "Без названия";
        type = 1;
    }
    Book(string a, string t, int tp) {
        if (a.empty()) a = "Неизвестен";
        if (t.empty()) t = "Без названия";
        author = a;
        title = t;
        type = tp;
    }
    string getAuthor() { return author; }
    string getTitle() { return title; }
    int getType() { return type; }
};
class Library {
private:
    Book* books;
    int count;
public:
    Library(int n) {
        count = n;
        books = new Book[n];
    }
    void fill() {
        for (int i = 0; i < count; i++) {
            string a, t;
            int tp;
            cout << "\nКнига " << i + 1 << ":" << endl;
            cout << "Автор: ";
            cin >> a;
            cout << "Название: ";
            cin >> t;
            cout << "Тип (1 - художественная, 2 - техническая): ";
            cin >> tp;
            books[i] = Book(a, t, tp);
        }
    }
    void showWithSwitch() {
        int art = 0, tech = 0;
        for (int i = 0; i < count; i++) {
            switch (books[i].getType()) {
            case 1: art++; break;
            case 2: tech++; break;
            }
        }
        cout << "\n[Через switch]" << endl;
        cout << "Художественной литературы: " << art << endl;
        cout << "Технической литературы: " << tech << endl;
    }
    void showWithoutSwitch() {
        int art = 0, tech = 0;
        for (int i = 0; i < count; i++) {
            if (books[i].getType() == 1) art++;
            else tech++;
        }
        cout << "\n[Без switch]" << endl;
        cout << "Художественной литературы: " << art << endl;
        cout << "Технической литературы: " << tech << endl;
    }
    ~Library() {
        delete[] books;
    }
};
int main() {
    setlocale(LC_ALL, "Russian");
    int n;
    cout << "Введите количество книг: ";
    cin >> n;
    Library lib(n);
    lib.fill();
    lib.showWithSwitch();
    lib.showWithoutSwitch();
    return 0;
}
