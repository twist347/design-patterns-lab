#include "shipping.hpp"

// Each calculator repeats the weight check and the per-kilogram charge.
struct StandardShipping {
    Result calculate(int kg) const {
        if (kg <= 0) {
            return std::unexpected{"kg must be > 0"};
        }

        return standard_fee + price_per_kg * kg;
    }
};

struct ExpressShipping {
    Result calculate(int kg) const {
        if (kg <= 0) {
            return std::unexpected{"kg must be > 0"};
        }

        return express_fee + price_per_kg * kg;
    }
};

struct DiscountShipping {
    Result calculate(int kg) const {
        if (kg <= 0) {
            return std::unexpected{"kg must be > 0"};
        }

        const Money price = standard_fee + price_per_kg * kg;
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
