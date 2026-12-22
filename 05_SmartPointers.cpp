#include <iostream>
#include <memory>
#include <windows.h>
using namespace std;

class Base
{
public:
    Base()
    {
        cout << "Конструктор Base()" << endl;
    }

    void show()
    {
        cout << "Объект класса Base" << endl;
    }

    ~Base()
    {
        cout << "Деструктор Base" << endl;
    }
};

// Передача unique_ptr в функцию
void func1(unique_ptr<Base> obj)
{
    cout << "Функция func1: unique_ptr передан через move" << endl;
    obj->show();
}

// Возврат unique_ptr из функции
unique_ptr<Base> func2()
{
    cout << "Функция func2: возврат unique_ptr" << endl;
    return make_unique<Base>();
}

// Передача shared_ptr в функцию
void func3(shared_ptr<Base> obj)
{
    cout << "Функция func3: передача shared_ptr" << endl;
    cout << "Количество владельцев: " << obj.use_count() << endl;
    obj->show();
}

// Возврат shared_ptr из функции
shared_ptr<Base> func4()
{
    cout << "Функция func4: возврат shared_ptr" << endl;
    return make_shared<Base>();
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    cout << "Работа с unique_ptr:" << endl;

    unique_ptr<Base> ptr1 = make_unique<Base>();
    ptr1->show();

    cout << "Передача unique_ptr в функцию:" << endl;
    func1(move(ptr1));

    if (ptr1 == nullptr)
    {
        cout << "Исходный unique_ptr больше не владеет объектом" << endl;
    }

    cout << endl;
    cout << "Возврат unique_ptr из функции:" << endl;

    unique_ptr<Base> ptr2 = func2();
    ptr2->show();

    cout << endl;
    cout << "Работа с shared_ptr:" << endl;

    shared_ptr<Base> ptr3 = make_shared<Base>();
    ptr3->show();

    cout << "Количество владельцев: " << ptr3.use_count() << endl;

    cout << "Передача shared_ptr в функцию:" << endl;
    func3(ptr3);

    cout << "Количество владельцев после функции: "
        << ptr3.use_count() << endl;

    cout << endl;
    cout << "Возврат shared_ptr из функции:" << endl;

    shared_ptr<Base> ptr4 = func4();
    ptr4->show();

    cout << "Количество владельцев: " << ptr4.use_count() << endl;

    cout << endl;
    cout << "Завершение программы" << endl;

    return 0;
}
