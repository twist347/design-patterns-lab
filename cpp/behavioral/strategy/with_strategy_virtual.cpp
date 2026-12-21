#include <expected>
#include <print>
#include <string_view>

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

struct ShippingStrategy {
    virtual ~ShippingStrategy() = default;
    virtual Money price(int kg) const = 0;
};

struct StandardShipping final : ShippingStrategy {
    Money price(int kg) const override {
        return standard_price(kg);
    }
};

struct ExpressShipping final : ShippingStrategy {
    Money price(int kg) const override {
        return express_price(kg);
    }
};

struct DiscountShipping final : ShippingStrategy {
    Money price(int kg) const override {
        return discount_price(kg);
    }
};

class ShippingCalculator {
public:
    explicit ShippingCalculator(const ShippingStrategy &strategy) : strategy_{strategy} {
    }

    Result calculate(int kg) const {
        if (kg <= 0) {
            return std::unexpected{"kg must be > 0"};
        }

        return strategy_.price(kg);
    }
private:
    const ShippingStrategy &strategy_;
};

int main() {
    StandardShipping standard_rate;
    ExpressShipping express_rate;
    DiscountShipping discount_rate;

    ShippingCalculator standard{standard_rate};
    ShippingCalculator express{express_rate};
    ShippingCalculator discount{discount_rate};

    show("standard", standard.calculate(5));
    show("express", express.calculate(5));
    show("discount", discount.calculate(5));
}
