#include <print>
#include <vector>

template <typename dtype>
void sort(std::vector<dtype>& data) {
    for (std::size_t i = 1; i < data.size(); i++) {
        auto value = data[i];
        std::size_t j = i;

        while (j > 0 && data[j - 1] > value) {
            data[j] = data[j - 1];
            j--;
        }

        data[j] = value;
    }
}

int main() {
    std::vector<int> data{7, 2, 5, 1, 4};

    sort(data);

    for (auto value : data)
        std::println("{}", value);
}
