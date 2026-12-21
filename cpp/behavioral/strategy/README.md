# Strategy

Strategy is a behavioral design pattern that lets the caller supply one of
several interchangeable algorithms. All four versions of `ShippingCalculator`
validate the weight before calculating the shipping price.

| Example | How the rate is selected |
| --- | --- |
| [Without Strategy](without_strategy.cpp) | The caller passes a `DeliveryType`. A `switch` in `calculate()` selects a private pricing method. |
| [Function strategy](with_strategy.cpp) | The caller passes a pricing function. The calculator stores it in a `std::function`. |
| [Virtual strategy](with_strategy_virtual.cpp) | The caller passes a `ShippingStrategy` object by reference. It must outlive the calculator. |
| [Template strategy](with_strategy_template.cpp) | The calculator stores the strategy by value. The compiler checks the `ShippingStrategy` concept and generates a distinct calculator type for each strategy type. |

To add free pickup in the first example, add `DeliveryType::Pickup`, a private
`pickup_price()` method, and a new `case` in `calculate()`. With Strategy, the
caller can supply a new function or pricing object without changing
`ShippingCalculator`. In the template version, a plain struct with a
`Money price(int kg) const` method satisfies the concept.
