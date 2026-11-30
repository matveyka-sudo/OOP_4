#include "figure.h"
#include <cmath>
#include <iomanip>
#include <limits>
#include <string>

std::ostream& operator<<(std::ostream& out, const Figure& figure) {
    figure.print(out);
    return out;
}

std::istream& operator>>(std::istream& in,Figure& figure) {
    figure.read(in);
    return in;
}

bool Figure::operator==(const Figure &other) const {
    double eps_d = 1e-6;
    if (std::abs(this->metric() - other.metric()) < eps_d) {
        return true;
    }
    return false;
}

Figure::operator double() const {
    return this->metric();
}

bool Figure::readLabel(std::istream& in, const char* label) {
    in >> std::ws;
    for (std::size_t i = 0; label[i] != '\0'; ++i) {
        char c;
        if (!in.get(c) || c != label[i]) {
            in.setstate(std::ios::failbit);
            return false;
        }
    }
    return true;
}

bool Figure::readSummary(std::istream& in) {
    std::string area;
    return readLabel(in, "center=(0,0)") && readLabel(in, "area=") && static_cast<bool>(in >> area);
}

std::ostringstream Figure::figureOutput(const std::ostream& out) {
    std::ostringstream text;
    text.imbue(out.getloc());
    text << std::setprecision(std::numeric_limits<double>::max_digits10);
    return text;
}
