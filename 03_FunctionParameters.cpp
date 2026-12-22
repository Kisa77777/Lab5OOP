#include <iostream>
#include <windows.h>
using namespace std;

class Base
{
public:
    Base()
    {
        cout << "Конструктор Base()" << endl;
    }

    Base(Base* obj)
    {
        cout << "Конструктор Base(Base*)" << endl;
    }

    Base(Base& obj)
    {
        cout << "Конструктор Base(Base&)" << endl;
    }

    virtual void show()
    {
        cout << "Метод Base::show()" << endl;
    }

    virtual ~Base()
    {
        cout << "Деструктор Base" << endl;
    }
};

class Desc : public Base
{
public:
    Desc()
    {
        cout << "Конструктор Desc()" << endl;
    }

    Desc(Desc* obj) : Base()
    {
        cout << "Конструктор Desc(Desc*)" << endl;
    }

    Desc(Desc& obj) : Base()
    {
        cout << "Конструктор Desc(Desc&)" << endl;
    }

    void show() override
    {
        cout << "Метод Desc::show()" << endl;
    }

    ~Desc() override
    {
        cout << "Деструктор Desc" << endl;
    }
};

void func1(Base obj)
{
    cout << "Функция func1: передача по значению" << endl;
    obj.show();
}

void func2(Base* obj)
{
    cout << "Функция func2: передача через указатель " << endl;
    obj->show();
}

void func3(Base& obj)
{
    cout << "Функция func3: передача по ссылке " << endl;
    obj.show();
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    cout << "Создание объектов:" << endl;
    Base baseObject;
    Desc descObject;

    cout << endl << "Передача объекта Base:" << endl;
    func1(baseObject);
    func2(&baseObject);
    func3(baseObject);

    cout << endl << "Передача объекта Desc:" << endl;
    func1(descObject);
    func2(&descObject);
    func3(descObject);

    cout << endl << "Завершение программы" << endl;

    return 0;
}