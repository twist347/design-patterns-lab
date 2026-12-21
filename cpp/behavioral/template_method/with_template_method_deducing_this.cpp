#include "shipping.hpp"

class ShippingCalculator {
public:
    template <typename Self>
    Result calculate(this const Self &self, int kg) {
        if (kg <= 0) {
            return std::unexpected{"kg must be > 0"};
        }

        const Money price = self.base_fee() + price_per_kg * kg;
        return self.apply_discount(price);
    }

protected:
    ~ShippingCalculator() = default;

    Money apply_discount(Money price) const {
        return price;
    }
};

struct StandardShipping : ShippingCalculator {
    StandardShipping() = default;

    Money base_fee() const {
        return standard_fee;
    }
};

struct ExpressShipping final : ShippingCalculator {
    ExpressShipping() = default;

    Money base_fee() const {
        return express_fee;
    }
};

struct DiscountShipping final : StandardShipping {
    DiscountShipping() = default;

    Money apply_discount(Money price) const {
        return price * 80 / 100;
    }
};

int main() {
    StandardShipping standard;
    ExpressShipping express;
    DiscountShipping discount;

    show("standard", standard.calculate(5));
    show("express", express.calculate(5));
    show("discount", discount.calculate(5));
    show("invalid", discount.calculate(0));
}
