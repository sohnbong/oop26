#include <iostream>
#include <utility>

struct X {
    int id;
    explicit X(int i) : id(i) { std::cout << "Constructor: " << id << '\n'; }
    X(const X& o) : id(o.id) { std::cout << "Copy Constructor: " << id << '\n'; }
    X(X&& o) noexcept : id(o.id) { std::cout << "Move Constructor: " << id << '\n'; }
    ~X() { std::cout << "Destructor: " << id << '\n'; }
};

void f(X&& t) {
    std::cout << "f function start (t.id = " << t.id << ")\n";
    std::cout << "f function end \n";
}

int main() {
    X x(1);
    std::cout << "--- before funciton call ---\n";
    f(std::move(x));         // 2. move(x) -> t binding -> f execution -> f termination (no copy/move constructor call)
    std::cout << "--- after function call ---\n";
    std::cout << "[In main] x.id: " << x.id << '\n';
    X y(10);
    X z(std::move(y));
}                            // 3. x,y,z is destructed when main function returns
