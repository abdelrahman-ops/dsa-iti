#include <iostream>
using namespace std;

class Customer
{
public:
    int id;
    string name;
    Customer()
    {
        this->id=0;
        this->name="";
    }
    Customer(int id, string name)
    {
        this->id=id;
        this->name=name;
    }
    void display()
    {
        cout<<"Customer [ID: "<<id<<", Name: "<<name<<"]";
    }
};

template <class T>
class MyVector
{
    T* arr;
    int _size;
    int _capacity;

public:
    MyVector()
    {
        _size=0;
        _capacity=2;
        arr=new T[_capacity];
    }
    ~MyVector()
    {
        delete[] arr;
        arr=NULL;
    }
    void resize()
    {
        int newCapacity=_capacity * 2;
        T* newArr=new T[newCapacity];
        for(int i=0; i<_size; i++)
        {
            newArr[i]=arr[i];
        }
        delete[] arr;
        arr=newArr;
        _capacity=newCapacity;
        cout<<"** Resized: capacity "<<_capacity/2<<" -> "<<_capacity<<" **"<<endl;
    }
    void push_back(T value)
    {
        if(_size == _capacity)
        {
            resize();
        }
        arr[_size]=value;
        _size++;
    }
    void pop_back()
    {
        if(_size == 0)
        {
            cout<<"Vector is empty, cannot pop."<<endl;
            return;
        }
        _size--;
    }
    void clear()
    {
        _size=0;
    }
    T& operator[](int index)
    {
        if(index < 0 || index >= _size)
        {
            cout<<"Index "<<index<<" out of range!"<<endl;
            return arr[0];
        }
        return arr[index];
    }
    int size()
    {
        return _size;
    }
    int capacity()
    {
        return _capacity;
    }
    void display()
    {
        if(_size == 0)
        {
            cout<<"Vector is empty"<<endl;
            return;
        }
        cout<<"[ ";
        for(int i=0; i<_size; i++)
        {
            cout<<arr[i];
            if(i < _size-1)
                cout<<", ";
        }
        cout<<" ]"<<endl;
    }
};

ostream& operator<<(ostream& os, Customer& c)
{
    os<<"{"<<c.id<<", "<<c.name<<"}";
    return os;
}

int main()
{
    cout<<"===== MyVector<int> ====="<<endl;
    MyVector<int> v;
    cout<<"Initial -> size: "<<v.size()<<", capacity: "<<v.capacity()<<endl;

    v.push_back(10);
    v.push_back(20);
    v.display();

    v.push_back(30);
    v.push_back(40);
    v.display();

    v.push_back(50);
    v.display();

    cout<<"v[0] = "<<v[0]<<endl;
    cout<<"v[2] = "<<v[2]<<endl;
    v[2]=999;
    cout<<"v[2] after assignment = "<<v[2]<<endl;
    v.display();

    v.pop_back();
    cout<<"After pop_back -> size: "<<v.size()<<endl;
    v.display();

    v.clear();
    cout<<"After clear -> size: "<<v.size()<<", capacity: "<<v.capacity()<<endl;
    v.display();

    cout<<endl<<"===== MyVector<double> ====="<<endl;
    MyVector<double> vd;
    vd.push_back(1.1);
    vd.push_back(2.2);
    vd.push_back(3.3);
    vd.display();
    cout<<"vd[1] = "<<vd[1]<<endl;

    cout<<endl<<"===== MyVector<Customer> (Bonus) ====="<<endl;
    MyVector<Customer> vc;
    vc.push_back(Customer(1, "Ali"));
    vc.push_back(Customer(2, "Sara"));
    vc.push_back(Customer(3, "Omar"));
    vc.display();

    cout<<"vc[0] -> ";
    vc[0].display();
    cout<<endl;

    cout<<"vc[1] -> ";
    vc[1].display();
    cout<<endl;

    vc[1]=Customer(99, "Updated");
    cout<<"After vc[1] = Customer(99,\"Updated\"): ";
    vc.display();

    return 0;
}
