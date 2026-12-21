#include <concepts>
#include <expected>
#include <print>
#include <string_view>
#include <utility>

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
    return static_cast<Money>(standard_price(kg) * discount);
}

void show(std::string_view name, const Result &res) {
    if (res) {
        std::println("{} - {}", name, *res);
    } else {
        std::println("{} - {}", name, res.error());
    }
}

template <typename T>
concept ShippingStrategy = requires(const T &strategy, int kg) {
    { strategy.price(kg) } -> std::same_as<Money>;
};

struct StandardShipping {
    Money price(int kg) const {
        return standard_price(kg);
    }
};

struct ExpressShipping {
    Money price(int kg) const {
        return express_price(kg);
    }
};

struct DiscountShipping {
    Money price(int kg) const {
        return discount_price(kg);
    }
};

template <ShippingStrategy Strategy>
class ShippingCalculator {
public:
    explicit ShippingCalculator(Strategy strategy) : strategy_{std::move(strategy)} {}

    Result calculate(int kg) const {
        if (kg <= 0) {
            return std::unexpected{"kg must be > 0"};
        }

        return strategy_.price(kg);
    }

private:
    Strategy strategy_;
};

int main() {
    ShippingCalculator standard{StandardShipping{}};
    ShippingCalculator express{ExpressShipping{}};
    ShippingCalculator discount{DiscountShipping{}};

    show("standard", standard.calculate(5));
    show("express", express.calculate(5));
    show("discount", discount.calculate(5));
}
