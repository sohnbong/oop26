#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

class Buffer {
private:
    std::size_t size_ = 0;
    int* data_ = nullptr;

public:
    explicit Buffer(std::size_t size)
        : size_(size), data_(size > 0 ? new int[size]{} : nullptr) {
        std::cout << "[Constructor] size=" << size_ << " (addr: " << data_ << ")\n";
    }

    ~Buffer() {
        //std::cout << "[Destroy] size=" << size_ << " (addr: " << data_ << ")\n";
        delete[] data_;
    }

    // Copy constructor: allocates new memory and copies all elements (expensive)
    Buffer(const Buffer& other)
        : size_(other.size_),
          data_(other.size_ > 0 ? new int[other.size_] : nullptr) {
        if (other.data_) {
            std::copy(other.data_, other.data_ + other.size_, data_);
        }
        std::cout << "[Copy Constructor] Deep copy occurred! size=" << size_ << "\n";
    }

    // Move constructor: transfers ownership of the pointer and resets the source (fast)
    Buffer(Buffer&& other) noexcept
        : size_(other.size_), data_(other.data_) {
        other.size_ = 0;
        other.data_ = nullptr; // Prevent double deletion when 'other' is destroyed
        std::cout << "[Move Constructor] Ownership transferred! size=" << size_
                  << " (addr: " << data_ << ")\n";
    }

    std::size_t size() const noexcept { return size_; }
};

int main() {
    std::vector<Buffer> vec;
    vec.reserve(3); // Reserve capacity in advance so reallocation does not happen during push_back

    Buffer a(1000);
    Buffer b(2000);
    // Transfer ownership of b into the vector since b is no longer needed
    vec.push_back(a);
    vec.push_back(std::move(b));
    std::cout << "a.size() after push_back(a): " << a.size() << "\n";
    std::cout << "b.size() after push_back(std::move(b)): " << b.size() << "\n";

    // Buffer(3000) is rvalue (temporary object). Move constructor is called.
    vec.push_back(Buffer(3000));

    return 0;
}

