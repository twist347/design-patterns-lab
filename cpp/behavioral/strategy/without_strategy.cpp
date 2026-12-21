// - Callers cannot supply their own pricing rules.
// - Adding a rate requires changes to DeliveryType and ShippingCalculator.

#include <expected>
#include <print>
#include <string_view>

using Money = int;
using Result = std::expected<Money, std::string_view>;

void show(std::string_view name, const Result &res) {
    if (res) {
        std::println("{} - {}", name, *res);
    } else {
        std::println("{} - {}", name, res.error());
    }
}

enum class DeliveryType {
    Standard,
    Express,
    Discount
};

class ShippingCalculator {
public:
    ShippingCalculator(DeliveryType type) : type_{type} {
    }

    Result calculate(int kg) const {
        if (kg <= 0) {
            return std::unexpected{"kg must be > 0"};
        }

        switch (type_) {
            case DeliveryType::Standard:
                return standard_price(kg);
            case DeliveryType::Express:
                return express_price(kg);
            case DeliveryType::Discount:
                return discount_price(kg);
        }

        return std::unexpected{"unknown"};
    }

private:
    static Money standard_price(int kg) {
        return 100 + 10 * kg;
    }

    static Money express_price(int kg) {
        return 300 + 10 * kg;
    }

    static Money discount_price(int kg) {
        static constexpr double discount = 0.8;
        return standard_price(kg) * discount;
    }

    DeliveryType type_;
};

int main() {
    ShippingCalculator standard{DeliveryType::Standard};
    ShippingCalculator express{DeliveryType::Express};
    ShippingCalculator discount{DeliveryType::Discount};

    show("standard", standard.calculate(5));
    show("express", express.calculate(5));
    show("discount", discount.calculate(5));
}
