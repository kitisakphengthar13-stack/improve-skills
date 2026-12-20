#include <array>
#include <cstddef>
#include <optional>
#include <print>

template <typename dtype, std::size_t capacity>
    requires (capacity > 0)
class RingBuffer {
public:
    void push(dtype value) {
        data_[write_] = value;
        write_ = (write_ + 1) % capacity;

        if (size_ == capacity)
            read_ = (read_ + 1) % capacity;
        else
            size_++;
    }

    std::optional<dtype> pop() {
        if (size_ == 0)
            return std::nullopt;

        dtype value = data_[read_];
        read_ = (read_ + 1) % capacity;
        size_--;

        return value;
    }

private:
    std::array<dtype, capacity> data_{};
    std::size_t read_ = 0;
    std::size_t write_ = 0;
    std::size_t size_ = 0;
};

int main() {
    RingBuffer<int, 3> buffer;

    for (int value = 1; value <= 5; value++)
        buffer.push(value);

    while (auto value = buffer.pop())
        std::println("{}", *value);
}
