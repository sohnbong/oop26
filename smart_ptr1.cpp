#include <iostream>
#include <memory>

using namespace std;

void f1()
{
	int* p = new int(10);
	cout << "f1(): " << *p << endl;
	delete p;
}

void f2()
{
	unique_ptr<int> p = make_unique<int>(10);
	cout << "f2(): " << *p << endl;
}

void g1()
{
	int* p = new int(10);
	int* q = p;
	cout << "g1(): " << *q << endl;
	delete q;
}

void g2()
{
	unique_ptr<int> p = make_unique<int>(10);
	//unique_ptr<int> q = p;  // sharing not allowed
	unique_ptr<int> q = std::move(p);
	cout << "g2(): " << *q << endl;
}

void g3()
{
	shared_ptr<int> p = make_shared<int>(10);
	shared_ptr<int> q = p;
	*p=20;
	cout << "g3(): " << *p << endl;
	cout << "g3(): " << *q << endl;
}

int main()
{
	f1();
	f2();
	g1();
	g2();
	g3();

	return 0;
}
