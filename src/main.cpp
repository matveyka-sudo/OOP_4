#include <circle.h>
#include <ellipse.h>
#include <figure_array.h>
#include <sector.h>
#include <iostream>
#include <memory>
#include <numbers>

int main() {
    Figure_Array figures;

    auto circle = std::make_unique<Circle>(2.0);
    figures.add(circle.get());
    circle.release();

    auto ellipse = std::make_unique<Ellipse>(2.0, 2.0);
    figures.add(ellipse.get());
    ellipse.release();

    auto sector = std::make_unique<Sector>(2.0, std::numbers::pi);
    figures.add(sector.get());
    sector.release();

    Point point{1.0, 1.0};
    std::cout << std::boolalpha;
    for (std::size_t i = 0; i < figures.size(); ++i) {
        const Figure& figure = figures[i];
        std::cout << figure;
        if (const auto* item = dynamic_cast<const Circle*>(&figure)) {
            std::cout << "Radius: " << item->radius() << '\n';
            std::cout << "Contains point: " << item->containsPoint(point) << '\n';
        } else if (const auto* item = dynamic_cast<const Ellipse*>(&figure)) {
            std::cout << "Is a circle: " << item->isCircle() << '\n';
            std::cout << "Contains point: " << item->containsPoint(point) << '\n';
        } else if (const auto* item = dynamic_cast<const Sector*>(&figure)) {
            std::cout << "Is a semicircle: " << item->isSemicircle() << '\n';
            std::cout << "Contains point: " << item->containsPoint(point) << '\n';
        }
    }

    std::cout << "Total area: " << figures.totalMetric() << '\n';
    std::cout << "First area as double: " << static_cast<double>(figures[0]) << '\n';
    std::cout << "First two areas are equal: " << (figures[0] == figures[1]) << '\n';
}
