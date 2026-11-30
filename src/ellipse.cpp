#include <ellipse.h>
#include <numbers>
#include <stdexcept>
#include <cmath>
#include <limits>

Ellipse::Ellipse(double x, double y) {
    if (!std::isfinite(x) || !std::isfinite(y) || x <= 0.0 || y <= 0.0) {
        throw std::invalid_argument("Both semi-axes must be finite and positive");
    }
    a_ = x;
    b_ = y;
}

double Ellipse::metric() const {
    return std::numbers::pi * (a_ * b_);
}

bool Ellipse::isCircle() const {
    double eps_d = 1e-6;
    if (std::abs(a_ - b_) < eps_d) {
        return true;
    }
    return false;
}

void Ellipse::print(std::ostream &out) const {
    auto text = figureOutput(out);
    text << "Ellipse: a=" << a_ << " b=" << b_ << " center=(0,0) area=" << metric() << '\n';
    out << text.str();
}

void Ellipse::read(std::istream &in) {
    double x, y;
    in >> std::ws;
    if (in.peek() == 'E') {
        if (!readLabel(in, "Ellipse:") || !readLabel(in, "a=") || !(in >> x)
            || !readLabel(in, "b=") || !(in >> y) || !readSummary(in)) {
            return;
        }
    } else if (!(in >> x >> y)) {
        return;
    }
    *this = Ellipse(x, y);
}

bool Ellipse::containsPoint(Point point) const {
    double distance = std::hypot(point.x_ / a_, point.y_ / b_);
    double eps_d = 8 * std::numeric_limits<double>::epsilon();
    return distance <= 1.0 + eps_d;
}

Figure *Ellipse::clone() const {
    return new Ellipse(*this);
}
