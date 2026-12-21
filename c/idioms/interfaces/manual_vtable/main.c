#include <stddef.h>
#include <stdio.h>

typedef struct Shape Shape;

typedef struct {
    const char *name;
    double (*area)(const Shape *self);
    double (*perimeter)(const Shape *self);
} ShapeVTable;

struct Shape {
    const ShapeVTable *vtable;
};

// Keep base first so a Shape pointer can be converted back to the enclosing type.
typedef struct {
    Shape base;
    double radius;
} Circle;

static_assert(offsetof(Circle, base) == 0);

constexpr double PI = 3.141592653589793;

double circle_area(const Shape *self) {
    const Circle *circle = (const Circle *)self;
    return PI * circle->radius * circle->radius;
}

double circle_perimeter(const Shape *self) {
    const Circle *circle = (const Circle *)self;
    return 2.0 * PI * circle->radius;
}

static const ShapeVTable circle_vtable = {
    .name = "Circle",
    .area = circle_area,
    .perimeter = circle_perimeter,
};

Circle circle_create(double radius) {
    return (Circle){
        .base = {.vtable = &circle_vtable},
        .radius = radius,
    };
}

typedef struct {
    Shape base;
    double width;
    double height;
} Rect;

static_assert(offsetof(Rect, base) == 0);

double rect_area(const Shape *self) {
    const Rect *rect = (const Rect *)self;
    return rect->width * rect->height;
}

double rect_perimeter(const Shape *self) {
    const Rect *rect = (const Rect *)self;
    return 2.0 * (rect->width + rect->height);
}

static const ShapeVTable rect_vtable = {
    .name = "Rectangle",
    .area = rect_area,
    .perimeter = rect_perimeter,
};

Rect rect_create(double width, double height) {
    return (Rect){
        .base = {.vtable = &rect_vtable},
        .width = width,
        .height = height,
    };
}

void print_measurements(const Shape *shape) {
    const ShapeVTable *vtable = shape->vtable;
    printf(
        "%s area=%.2f perimeter=%.2f\n",
        vtable->name, vtable->area(shape), vtable->perimeter(shape)
    );
}

int main() {
    const Circle small = circle_create(1.0);
    const Rect rect = rect_create(3.0, 4.0);
    const Circle large = circle_create(3.0);

    const Shape *shapes[] = {&small.base, &rect.base, &large.base};
    for (size_t i = 0; i < sizeof shapes / sizeof shapes[0]; ++i) {
        print_measurements(shapes[i]);
    }
}
