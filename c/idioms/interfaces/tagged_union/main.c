#include <stdio.h>

constexpr double PI = 3.141592653589793;

typedef struct {
    double radius;
} Circle;

typedef struct {
    double width;
    double height;
} Rectangle;

typedef enum {
    SHAPE_CIRCLE,
    SHAPE_RECTANGLE,
} ShapeKind;

typedef struct {
    ShapeKind kind;
    union {
        Circle circle;
        Rectangle rect;
    };
} Shape;

// Set the tag and the corresponding union member together.
Shape shape_circle(double radius) {
    return (Shape){
        .kind = SHAPE_CIRCLE,
        .circle = {.radius = radius},
    };
}

Shape shape_rectangle(double width, double height) {
    return (Shape){
        .kind = SHAPE_RECTANGLE,
        .rect = {.width = width, .height = height},
    };
}

void print_measurements(const Shape *shape) {
    switch (shape->kind) {
        case SHAPE_CIRCLE: {
            const double r = shape->circle.radius;
            printf(
                "Circle area=%.2f perimeter=%.2f\n",
                PI * r * r, 2.0 * PI * r
            );
            break;
        }

        case SHAPE_RECTANGLE: {
            const double w = shape->rect.width;
            const double h = shape->rect.height;
            printf(
                "Rectangle area=%.2f perimeter=%.2f\n",
                w * h, 2.0 * (w + h)
            );
            break;
        }
    }
}

int main() {
    const Shape shapes[] = {
        shape_circle(1.0),
        shape_rectangle(3.0, 4.0),
        shape_circle(3.0),
    };

    for (size_t i = 0; i < sizeof shapes / sizeof shapes[0]; ++i) {
        print_measurements(&shapes[i]);
    }
}
