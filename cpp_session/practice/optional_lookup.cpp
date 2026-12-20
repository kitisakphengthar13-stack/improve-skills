#include <map>
#include <optional>
#include <print>
#include <string>

std::optional<double> find_price(const std::map<std::string, double>& prices,
    const std::string& name) {
    auto it = prices.find(name);

    if (it == prices.end())
        return std::nullopt;

    return it->second;
}

int main() {
    std::map<std::string, double> prices{{"Apple", 25.0}, {"Orange", 15.0}};

    for (const auto& name : {"Apple", "Banana"}) {
        auto price = find_price(prices, name);

        if (price)
            std::println("{}: {}", name, *price);
        else
            std::println("{}: Not found", name);
    }
}
