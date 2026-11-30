#include <iostream>
#include <utility> // std::move

class Buffer {
    int* data;
public:

    // 1. Recular constructor
    Buffer(int value) {
        data=new int(value);
        std::cout << "Regular constructor!\n"; 
    }

    // 2. Move constructor (core part)
    Buffer(Buffer&& other) noexcept {
        data=other.data;
        other.data = nullptr; // Clear source pointer to prevent double free
        std::cout << "Move constructor!\n";
    }
    int get() { return (data ? *data:0); }
    ~Buffer() { delete data; } // Destructor
};

int main() {
    Buffer a(42);
    Buffer b(std::move(a)); // Move resource ownership from a to b

    std::cout << "a:" << a.get() << "\n";
    std::cout << "b:" << b.get() << "\n";

    return 0;
}

