#pragma once
#include <figure.h>
#include <point.h>

class Sector final : public Figure {
public:
    Sector();
    Sector(double r, double a);
    double metric() const override;
    void print(std::ostream &out) const override;
    void read(std::istream &in) override;
    bool isSemicircle() const;
    bool containsPoint(Point point) const;
    Figure* clone() const override;
private:
    double radius_;
    double angle_;
};