# Template Method

`ShippingCalculator::calculate()` defines the order of the calculation. It
rejects nonpositive weights, gets the base fee, adds 10 per kilogram and
applies a discount. Each rate supplies `base_fee()`. The optional hook
`apply_discount()` returns the price unchanged by default.

| Example | How the steps are selected |
| --- | --- |
| [Without Template Method](without_template_method.cpp) | Each rate repeats the weight check and the per-kilogram calculation. |
| [Virtual methods](with_template_method_virtual.cpp) | The public, nonvirtual `calculate()` calls private virtual methods. The object's dynamic type determines which overrides run. |
| [CRTP](with_template_method_crtp.cpp) | Each rate passes its own type to `ShippingCalculator<Derived>`. The base uses that type to call the rate's methods. |
| [Deducing this](with_template_method_deducing_this.cpp) | C++23 deduces the type of `self` from the expression used to call `calculate()`. |

## Follow the discount

For 5 kg, the standard fee of 100 plus 50 for weight gives 150. The discount
hook keeps 80% of that price, so the customer pays 120.

In the virtual example, `DiscountShipping` inherits `StandardShipping` and
overrides only the discount hook. In the CRTP example, inheriting a standard
rate already bound to `ShippingCalculator<StandardShipping>` would leave
`self` typed as `StandardShipping`. The discount hook would be skipped.
Giving `DiscountShipping` its own specialization fixes that.

With deducing this, only `calculate()` needs a type parameter. The explicit
object parameter `this const Self &self` can also be written as
`this const auto &self` without the separate template declaration.
Calling `discount.calculate(5)` deduces `DiscountShipping` directly. Calling
through a `const StandardShipping &` selects the standard rate (150), since
dispatch uses the static type. The virtual example still returns 120.

## Compare with Strategy

The [Strategy example](../strategy/) delegates the pricing rule to a
separate object. Here the calculator owns the pricing sequence and exposes
individual steps for customization. All four programs use the same fees and
output helper from [shipping.hpp](shipping.hpp).

```text
standard - 150
express - 350
discount - 120
invalid - kg must be > 0
```
