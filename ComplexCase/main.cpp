#include <iostream>
#include"complex.h"
using namespace std;

int main()
{
    Complex a(2,3),b(4,5),res;
    res=a.add(b);
    a.show();
    cout<<"=";
    b.show();
    cout<<"=";
    res.show();
    cout<<endl;

    res=add(a,b);
    a.show();
    cout<<"=";
    b.show();
    cout<<"=";
    res.show();
    cout<<endl;
    return 0;
}
