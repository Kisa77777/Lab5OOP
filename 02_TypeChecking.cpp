#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

class Base
{
public:
    virtual string classname()
    {
        return "Base";
    }

    virtual bool isA(string name)
    {
        return name == "Base";
    }

    virtual void show()
    {
        cout << "Объект класса Base" << endl;
    }

    virtual ~Base() {}
};

class Desc : public Base
{
public:
    string classname() override
    {
        return "Desc";
    }

    bool isA(string name) override
    {
        return name == "Desc" || Base::isA(name);
    }

    void show() override
    {
        cout << "Объект класса Desc" << endl;
    }

    void specialMethod()
    {
        cout << "Метод класса Desc" << endl;
    }
};

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Base baseObject;
    Desc descObject;

    Base* ptr1 = &baseObject;
    Base* ptr2 = &descObject;

    cout << "Проверка classname():" << endl;
    cout << "ptr1: " << ptr1->classname() << endl;
    cout << "ptr2: " << ptr2->classname() << endl;

    cout << "\nПроверка isA():" << endl;
    cout << "ptr1 является Base: " << ptr1->isA("Base") << endl;
    cout << "ptr1 является Desc: " << ptr1->isA("Desc") << endl;
    cout << "ptr2 является Base: " << ptr2->isA("Base") << endl;
    cout << "ptr2 является Desc: " << ptr2->isA("Desc") << endl;

    cout << "Опасное приведение типов: " << endl;
    Desc* unsafePtr = static_cast<Desc*>(ptr1);

    cout << "Выполнено приведение Base* к Desc*." << endl;
    cout << "Фактически объект является Base." << endl;
    cout << "Использовать такой указатель опасно." << endl;

    cout << "\nПредварительная проверка через isA():" << endl;

    if (ptr2->isA("Desc"))
    {
        Desc* safePtr = static_cast<Desc*>(ptr2);
        safePtr->specialMethod();
    }

    cout << "\nПроверка через dynamic_cast:" << endl;

    Desc* castPtr1 = dynamic_cast<Desc*>(ptr1);
    Desc* castPtr2 = dynamic_cast<Desc*>(ptr2);

    if (castPtr1 != nullptr)
        cout << "ptr1 является Desc" << endl;
    else
        cout << "ptr1 не является Desc" << endl;

    if (castPtr2 != nullptr)
    {
        cout << "ptr2 является Desc" << endl;
        castPtr2->specialMethod();
    }

    return 0;
}
