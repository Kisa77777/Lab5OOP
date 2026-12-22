#include <iostream>
#include <windows.h>
using namespace std;

class Base
{
public:
    // Невиртуальный метод
    void show()
    {
        cout << "Метод Base::show()" << endl;
    }

    // Виртуальный метод
    virtual void print()
    {
        cout << "Метод Base::print()" << endl;
    }

    // Метод вызывает невиртуальный метод
    void method1()
    {
        cout << "Base::method1(): ";
        show();
    }

    // Метод вызывает виртуальный метод
    void method2()
    {
        cout << "Base::method2(): ";
        print();
    }

    virtual ~Base()
    {
        cout << "Деструктор Base" << endl;
    }
};

class Desc : public Base
{
public:
    // Перекрытие невиртуального метода
    void show()
    {
        cout << "Метод Desc::show()" << endl;
    }

    // Переопределение виртуального метода
    void print() override
    {
        cout << "Метод Desc::print()" << endl;
    }

    ~Desc() override
    {
        cout << "Деструктор Desc" << endl;
    }
};

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    cout << "Создание объекта Desc" << endl;

    Desc obj;

    cout << "\nОбращение через объект Desc:" << endl;
    obj.show();
    obj.print();

    cout << "\nОбращение через указатель Base:" << endl;

    Base* ptr = &obj;

    ptr->show();
    ptr->print();

    cout << "\nВызов method1:" << endl;
    ptr->method1();

    cout << "\nВызов method2:" << endl;
    ptr->method2();

    cout << "\nЗавершение программы" << endl;

    return 0;
}

