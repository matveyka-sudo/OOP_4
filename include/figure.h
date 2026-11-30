#pragma once
#include <iostream>
#include <sstream>

class Figure {
public:
    virtual ~Figure() = default;
    virtual double metric() const = 0;
    virtual void print(std::ostream& out) const = 0;
    virtual void read(std::istream& in) = 0;
    bool operator==(const Figure& other) const;
    operator double() const;
    virtual Figure* clone() const = 0;
protected:
    static bool readLabel(std::istream& in, const char* label);
    static bool readSummary(std::istream& in);
    static std::ostringstream figureOutput(const std::ostream& out);
};

std::ostream& operator<<(std::ostream&, const Figure&);
std::istream& operator>>(std::istream&, Figure&);
