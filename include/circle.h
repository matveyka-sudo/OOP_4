#pragma once
#include <figure.h>
#include <point.h>

class Circle final : public Figure {
public:
    Circle() = default;
    Circle(double x);
    double metric() const override;
    void print(std::ostream& out) const  override;
    void read(std::istream& in) override;
    double radius() const;
    bool containsPoint(Point p) const;
    Figure* clone() const override;
private:
    double radius_ = 0;
};