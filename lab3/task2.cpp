#include <iostream>
#include <vector>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;
class Base {
protected:
    int id;
public:
    Base() : id(rand() % 1000) {}
    virtual ~Base() {}
    virtual void show() const {
        cout << "[Base] ID: " << id << " -> базовое поведение" << endl;
    }
    virtual Base* clone() const {
        return new Base(*this);
    }
};
class Derived : public Base {
private:
    string info;
public:
    Derived() : info("Дополнительные данные Derived") {}
    void show() const override {
        cout << "[Derived] ID: " << id << " | " << info << " -> расширенное поведение" << endl;
    }
    Base* clone() const override {
        return new Derived(*this);
    }
};
void add(vector<unique_ptr<Base>>& storage, const Base& obj) {
    storage.push_back(unique_ptr<Base>(obj.clone()));
}
int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));
    vector<unique_ptr<Base>> storage;
    for (int i = 0; i < 6; i++) {
        int r = rand() % 100;
        if (r % 2 == 0) {
            Base b;
            cout << "Создан Base (четное число " << r << ")" << endl;
            add(storage, b);
        }
        else {
            Derived d;
            cout << "Создан Derived (нечетное число " << r << ")" << endl;
            add(storage, d);
        }
    }
    cout << "\nПоведение:" << endl;
    for (auto& obj : storage) {
        obj->show();
    }
    return 0;
}
