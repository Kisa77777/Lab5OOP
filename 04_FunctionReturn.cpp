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

    Base(const Base& obj)
    {
        cout << "Конструктор копирования Base" << endl;
    }

    virtual ~Base()
    {
        cout << "Деструктор Base" << endl;
    }

    void show()
    {
        cout << "Объект класса Base" << endl;
    }
};

// Возврат статического объекта по значению
Base func1()
{
    static Base obj;
    cout << "func1: возврат по значению" << endl;
    return obj;
}

// Возврат статического объекта через указатель
Base* func2()
{
    static Base obj;
    cout << "func2: возврат указателя" << endl;
    return &obj;
}

// Возврат статического объекта по ссылке
Base& func3()
{
    static Base obj;
    cout << "func3: возврат ссылки" << endl;
    return obj;
}

// Возврат динамического объекта по значению
Base func4()
{
    Base* obj = new Base;
    cout << "func4: возврат динамического объекта по значению" << endl;

    Base result = *obj;
    delete obj;

    return result;
}

// Возврат динамического объекта через указатель
Base* func5()
{
    cout << "func5: возврат динамического указателя" << endl;
    return new Base;
}

// Возврат динамического объекта по ссылке
Base& func6()
{
    cout << "func6: возврат динамического объекта по ссылке" << endl;
    return *new Base;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    cout << "Возврат статических объектов:" << endl;

    Base obj1 = func1();
    obj1.show();

    Base* ptr1 = func2();
    ptr1->show();

    Base& ref1 = func3();
    ref1.show();

    cout << endl;
    cout << "Возврат динамических объектов:" << endl;

    Base obj2 = func4();
    obj2.show();

    Base* ptr2 = func5();
    ptr2->show();
    delete ptr2;

    Base& ref2 = func6();
    ref2.show();
    delete& ref2;

    cout << endl;
    cout << "Завершение программы" << endl;

    return 0;
}
