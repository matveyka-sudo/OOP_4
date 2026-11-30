#include <circle.h>
#include <cmath>
#include <limits>
#include <numbers>
#include <stdexcept>

double Circle::metric() const {
    double pi = std::numbers::pi;
    return pi*radius_*radius_;
}

void Circle::print(std::ostream& out) const {
    auto text = figureOutput(out);
    text << "Circle: r=" << radius_ << " center=(0,0) area=" << metric() << '\n';
    out << text.str();
}

void Circle::read(std::istream &in) {
    double x;
    in >> std::ws;
    if (in.peek() == 'C') {
        if (!readLabel(in, "Circle:") || !readLabel(in, "r=") || !(in >> x) || !readSummary(in)) {
            return;
        }
    } else if (!(in >> x)) {
        return;
    }
    *this = Circle(x);
}

double Circle::radius() const {
    return radius_;
}

Circle::Circle(double x) : radius_{x} {
    if (!std::isfinite(x) || x < 0.0) {
        throw std::invalid_argument("Radius must be finite and non-negative");
    }
}

bool Circle::containsPoint(Point p) const {
    if (radius_ == 0.0) {
        return p.x_ == 0.0 && p.y_ == 0.0;
    }
    double distance = std::hypot(p.x_ / radius_, p.y_ / radius_);
    double eps_d = 8 * std::numeric_limits<double>::epsilon();
    return distance <= 1.0 + eps_d;
}

Figure* Circle::clone() const {
    return new Circle(*this);
}
