#include "shipping.hpp"

class ShippingCalculator {
public:
    virtual ~ShippingCalculator() = default;

    Result calculate(int kg) const {
        if (kg <= 0) {
            return std::unexpected{"kg must be > 0"};
        }

        const Money price = base_fee() + price_per_kg * kg;
        return apply_discount(price);
    }

private:
    virtual Money base_fee() const = 0;

    virtual Money apply_discount(Money price) const {
        return price;
    }
};

class StandardShipping : public ShippingCalculator {
    Money base_fee() const override {
        return standard_fee;
    }
};

class ExpressShipping final : public ShippingCalculator {
    Money base_fee() const override {
        return express_fee;
    }
};

class DiscountShipping final : public StandardShipping {
    Money apply_discount(Money price) const override {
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
