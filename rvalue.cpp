#include <iostream>

void f(int&& x) {
  x*=2;
  std::cout << x << " " << &x << "\n";
}

int main()
{
  int y=7;
  //f(y);     // Error! y is lvalue 	
  f(10);    // OK!
  f(y+8);   // OK!  
}

