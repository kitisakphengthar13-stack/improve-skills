#include <print>
#include <vector>

template <typename dtype>
dtype average(const std::vector<dtype>& numbers) {
    if (numbers.empty()) 
        return 0;

    dtype sum = 0;
    for (const auto& num: numbers) {
        sum += num;
    }
    return sum / numbers.size();
}

int main() {
    double num1 = 4.5, num2 = 5.5, num3 = 6.5;

    std::vector<double> data{num1, num2, num3};
    std::vector<double>* vector_ptr = &data;
    
    // Calculates 5.5 and stores it in summary
    auto summary = average(*vector_ptr);
    
    // Print 'summary' instead of '*vector_ptr'
    std::println("The average of the three numbers is: {}", summary);
    
    return 0;
}
