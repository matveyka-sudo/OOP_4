#include <sector.h>
#include <numbers>
#include <cmath>
#include <limits>
#include <stdexcept>

Sector::Sector() {
    radius_ = 0.0;
    angle_ = 0.0;
}

Sector::Sector(double r, double a) : radius_{r}, angle_{a} {
    if (!std::isfinite(r) || !std::isfinite(a) || r < 0.0 || a < 0.0 || a > 2 * std::numbers::pi) {
        throw std::invalid_argument("Radius must be finite and non-negative; angle must be in [0, 2*pi]");
    }
}

double Sector::metric() const {
    return (angle_ * radius_ / 2) * radius_;
}

void Sector::print(std::ostream &out) const {
    auto text = figureOutput(out);
    text << "Sector: r=" << radius_ << " angle=" << angle_ << " center=(0,0) area=" << metric() << '\n';
    out << text.str();
}

void Sector::read(std::istream &in) {
    double x, y;
    in >> std::ws;
    if (in.peek() == 'S') {
        if (!readLabel(in, "Sector:") || !readLabel(in, "r=") || !(in >> x)
            || !readLabel(in, "angle=") || !(in >> y) || !readSummary(in)) {
            return;
        }
    } else if (!(in >> x >> y)) {
        return;
    }
    *this = Sector(x, y);
}

bool Sector::isSemicircle() const {
    double eps_d = 1e-6;
    if (std::abs(angle_ - std::numbers::pi) < eps_d) {
        return true;
    }
    return false;
}


bool Sector::containsPoint(Point point) const {
    if (point.x_ == 0.0 && point.y_ == 0.0) {
        return true;
    }
    if (radius_ == 0.0) {
        return false;
    }

    double distance = std::hypot(point.x_ / radius_, point.y_ / radius_);
    double eps_d = 8 * std::numeric_limits<double>::epsilon();
    if (!(distance <= 1.0 + eps_d)) {
        return false;
    }

    if (angle_ == 0.0) {
        return point.y_ == 0.0 && point.x_ >= 0.0;
    }

    double angle = std::atan2(point.y_, point.x_);
    if (point.y_ < 0.0) {
        angle += 2 * std::numbers::pi;
    }
    return angle <= angle_ + eps_d * angle_;
}

Figure *Sector::clone() const {
    return new Sector(*this);
}
