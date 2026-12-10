#include <iostream>
#include <vector>
#include <string>
using namespace std;
class Detail;
class Assembly;
template<typename T>
void addToStorage(vector<Detail*>& storage, const string& name);
class Detail {
protected:
    string name;
    Detail(const string& n) : name(n) {}
public:
    virtual ~Detail() {}
    virtual void show() const {
        cout << "Деталь: " << name << endl;
    }
    template<typename T>
    friend void addToStorage(vector<Detail*>& storage, const string& name);
};
class Assembly : public Detail {
protected:
    int partsCount;
    Assembly(const string& n, int c) : Detail(n), partsCount(c) {}
public:
    void show() const override {
        cout << "Сборка: " << name << " (деталей: " << partsCount << ")" << endl;
    }
    template<typename T>
    friend void addToStorage(vector<Detail*>& storage, const string& name);
};
template<>
void addToStorage<Detail>(vector<Detail*>& storage, const string& name) {
    storage.push_back(new Detail(name));
}
template<>
void addToStorage<Assembly>(vector<Detail*>& storage, const string& name) {
    storage.push_back(new Assembly(name, 5));
}
int main() {
    setlocale(LC_ALL, "Russian");
    vector<Detail*> storage;
    addToStorage<Detail>(storage, "Болт");
    addToStorage<Assembly>(storage, "Двигатель");
    addToStorage<Detail>(storage, "Гайка");
    addToStorage<Assembly>(storage, "Корпус");
    for (auto* d : storage) {
        d->show();
    }
    for (auto* d : storage) {
        delete d;
    }
    storage.clear();
    return 0;
}
