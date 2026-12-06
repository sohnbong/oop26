#include <iostream>
#include <utility>

using namespace std;

class X {
  int* data;
  int id;

public:
  X(int val) { cout << "Regular Constructor!\n"; 
               data=new int;   *data=val;   id=val*100; } // Constructor
  X(const X& other); // Copy Constructor
  X(X&& other);      // Move Constructor
  ~X() { delete data; } // Destructor
  X& operator=(const X& other);  // Assignment Operator
  X& operator=(X&& other);       // Move Assignment Operator
  void set(int val) { *data=val; }
  int get() const { return (data ? *data : 0) ; }
};

X::X(const X& other) 
{
  std::cout << "Copy Constructor!\n";
  if (other.data) {
    data=new int;
    *data = *other.data;
  } else data=nullptr;
  id=other.id;
}

X& X::operator=(const X& other)
{
  std::cout << "Assignment Operator!\n";
  int* newdata;
  if (this != &other) {
    if (other.data) {
      newdata = new int;
      *newdata=*other.data;
    } else newdata=nullptr;
    if (data) delete data;
    data=newdata;
    id=other.id;
  }
  return *this;
}

X::X(X&& other) 
{
  std::cout << "Move Constructor!\n";
  data=other.data; 
  id=other.id;
  other.data=nullptr;
  other.id=0;
}

X& X::operator=(X&& other)
{
  std::cout << "Move Assignment Operator!\n";
  if (this != &other) {
    if (data) delete data;
    data = other.data;
    id=other.id;
    other.data = nullptr;
    other.id=0;
  }
  return *this;
}

int main()
{
  X a(10);            // Regular Constructor
  X b(a);             // Copy Constructor
  a.set(20);

  X c=a;              // Copy Constructor
  X g(30);            // Regular Constructor
  g=a;                // Assignment Operator 
  X d(std::move(a));  // Move Constructor
  X e=std::move(b);   // Move Constructor
  X f(40);            // Regular Constructor
  f = std::move(c);   // Move Assignment Operator
  cout << "a:" << a.get() << std::endl;
  cout << "b:" << b.get() << std::endl;
  cout << "c:" << c.get() << std::endl;
  cout << "d:" << d.get() << std::endl;
  cout << "e:" << e.get() << std::endl;
  cout << "f:" << f.get() << std::endl;
  cout << "g:" << g.get() << std::endl;

  return 0;
}

