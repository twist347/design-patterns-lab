#include <expected>
#include <print>
#include <string_view>
#include <functional>

using Money = int;
using Result = std::expected<Money, std::string_view>;

Money standard_price(int kg) {
    return 100 + 10 * kg;
}

Money express_price(int kg) {
    return 300 + 10 * kg;
}

Money discount_price(int kg) {
    static constexpr double discount = 0.8;
    return standard_price(kg) * discount;
}

void show(std::string_view name, const Result &res) {
    if (res) {
        std::println("{} - {}", name, *res);
    } else {
        std::println("{} - {}", name, res.error());
    }
}

using ShippingStrategy = std::function<Money(int)>;

class ShippingCalculator {
public:
    ShippingCalculator(ShippingStrategy strategy) : strategy_{std::move(strategy)} {}

    Result calculate(int kg) const {
        if (kg <= 0) {
            return std::unexpected{"kg must be > 0"};
        }
        if (!strategy_) {
            return std::unexpected{"no strategy"};
        }

        return strategy_(kg);
    }
private:
    ShippingStrategy strategy_;
};

int main() {
    ShippingCalculator standard{standard_price};
    ShippingCalculator express{express_price};
    ShippingCalculator discount{discount_price};

    show("standard", standard.calculate(5));
    show("express", express.calculate(5));
    show("discount", discount.calculate(5));
}
