#pragma once
#include <figure.h>
#include <point.h>

class Ellipse final : public Figure {
public:
    Ellipse(double x, double y);
    Ellipse() = default;
    double metric() const override;
    bool isCircle() const;
    void print(std::ostream &out) const override;
    void read(std::istream &in) override;
    bool containsPoint(Point point) const;
    Figure* clone() const override;
private:
    double a_ = 1.0;
    double b_ = 1.0;
};