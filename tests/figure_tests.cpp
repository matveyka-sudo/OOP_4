#include <circle.h>
#include <ellipse.h>
#include <figure_array.h>
#include <sector.h>
#include <gtest/gtest.h>
#include <cmath>
#include <limits>
#include <memory>
#include <numbers>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

TEST(Figures, CircleAreaAndRadius) {
    Circle circle(2.0);
    EXPECT_NEAR(circle.metric(), 4 * std::numbers::pi, 1e-6);
    EXPECT_DOUBLE_EQ(circle.radius(), 2.0);
}

TEST(Figures, EllipseAreaAndIsCircle) {
    Ellipse ellipse(2.0, 3.0);
    EXPECT_NEAR(ellipse.metric(), 6 * std::numbers::pi, 1e-6);
    EXPECT_FALSE(ellipse.isCircle());
    EXPECT_TRUE(Ellipse(2.0, 2.0 + 5e-7).isCircle());
}

TEST(Figures, SectorAreaAndIsSemicircle) {
    Sector sector(2.0, std::numbers::pi);
    EXPECT_NEAR(sector.metric(), 2 * std::numbers::pi, 1e-6);
    EXPECT_TRUE(sector.isSemicircle());
    EXPECT_FALSE(Sector(2.0, 1.0).isSemicircle());
}

TEST(Figures, CircleContainsPoint) {
    Circle circle(5.0);
    EXPECT_TRUE(circle.containsPoint({0.0, 1.0}));
    EXPECT_TRUE(circle.containsPoint({3.0, 4.0}));
    EXPECT_FALSE(circle.containsPoint({3.0, 4.1}));
    EXPECT_TRUE(Circle().containsPoint({0.0, 0.0}));
    EXPECT_FALSE(Circle().containsPoint({1e-200, 0.0}));
    EXPECT_FALSE(Circle(1e200).containsPoint({1.1e200, 0.0}));
}

TEST(Figures, EllipseContainsPoint) {
    Ellipse ellipse(2.0, 1.0);
    EXPECT_TRUE(ellipse.containsPoint({1.0, 0.5}));
    EXPECT_TRUE(ellipse.containsPoint({2.0, 0.0}));
    EXPECT_TRUE(ellipse.containsPoint({1.2, 0.8}));
    EXPECT_FALSE(ellipse.containsPoint({1.2, 0.9}));
    EXPECT_TRUE(Ellipse(1e-200, 1.0).containsPoint({1e-200, 0.0}));
}

TEST(Figures, SectorContainsPoint) {
    double angle = std::numbers::pi / 6;
    Sector sector(2.0, angle);
    EXPECT_TRUE(sector.containsPoint({0.0, 0.0}));
    EXPECT_TRUE(sector.containsPoint({2.0, 0.0}));
    EXPECT_TRUE(sector.containsPoint({2 * std::cos(angle), 2 * std::sin(angle)}));
    EXPECT_FALSE(sector.containsPoint({1.0, -0.01}));
    EXPECT_FALSE(sector.containsPoint({1.0, 1.0}));
    EXPECT_FALSE(sector.containsPoint({2.1, 0.0}));
    EXPECT_TRUE(Sector(2.0, 2 * std::numbers::pi).containsPoint({0.0, -2.0}));
    EXPECT_TRUE(Sector(2.0, 0.0).containsPoint({1.0, 0.0}));
    EXPECT_FALSE(Sector(2.0, 0.0).containsPoint({1.0, 0.1}));
}

TEST(Figures, DynamicCast) {
    Ellipse ellipse(2.0, 2.0);
    const Figure* figure = &ellipse;
    const auto* item = dynamic_cast<const Ellipse*>(figure);
    ASSERT_NE(item, nullptr);
    EXPECT_TRUE(item->isCircle());
    EXPECT_EQ(dynamic_cast<const Circle*>(figure), nullptr);
}

TEST(Figures, MetricEqualityAndConversion) {
    Circle circle(2.0);
    Ellipse ellipse(2.0, 2.0 + 1e-8);
    Sector sector(2.0, std::numbers::pi);
    EXPECT_TRUE(circle == ellipse);
    EXPECT_FALSE(circle == sector);
    EXPECT_DOUBLE_EQ(static_cast<double>(sector), sector.metric());
}

TEST(Figures, InvalidSizesAndAngles) {
    double inf = std::numeric_limits<double>::infinity();
    double nan = std::numeric_limits<double>::quiet_NaN();
    EXPECT_THROW(Circle(-1.0), std::invalid_argument);
    EXPECT_THROW(Circle{nan}, std::invalid_argument);
    EXPECT_THROW(Circle{inf}, std::invalid_argument);
    EXPECT_THROW(Ellipse(0.0, 2.0), std::invalid_argument);
    EXPECT_THROW(Ellipse(2.0, -1.0), std::invalid_argument);
    EXPECT_THROW(Ellipse(2.0, inf), std::invalid_argument);
    EXPECT_THROW(Sector(-1.0, 0.0), std::invalid_argument);
    EXPECT_THROW(Sector(1.0, -0.01), std::invalid_argument);
    EXPECT_THROW(Sector(1.0, 7.0), std::invalid_argument);
    EXPECT_THROW(Sector(1.0, nan), std::invalid_argument);
    EXPECT_DOUBLE_EQ(Circle(0.0).metric(), 0.0);
    EXPECT_DOUBLE_EQ(Sector(0.0, std::numbers::pi).metric(), 0.0);
}

TEST(Streams, ReadNumericParameters) {
    Circle circle;
    Ellipse ellipse;
    Sector sector;
    std::istringstream in("2 3 4 2 1.5");
    in >> circle >> ellipse >> sector;
    ASSERT_TRUE(in);
    EXPECT_NEAR(circle.metric(), 4 * std::numbers::pi, 1e-6);
    EXPECT_NEAR(ellipse.metric(), 12 * std::numbers::pi, 1e-6);
    EXPECT_NEAR(sector.metric(), 3.0, 1e-6);
}

TEST(Streams, WriteNamesAndFields) {
    std::ostringstream out;
    out << Circle(2.0) << Ellipse(3.0, 4.0) << Sector(2.0, 1.5);
    EXPECT_NE(out.str().find("Circle: r=2 center=(0,0) area="), std::string::npos);
    EXPECT_NE(out.str().find("Ellipse: a=3 b=4 center=(0,0) area="), std::string::npos);
    EXPECT_NE(out.str().find("Sector: r=2 angle=1.5 center=(0,0) area=3"), std::string::npos);
}

TEST(Streams, ReadBackFormattedOutput) {
    Circle first(1.2345678901234567);
    Ellipse second(1.2345678901234567, 2.0);
    Sector third(2.0, std::numbers::pi);
    std::stringstream stream;
    stream << first << second << third;

    Circle circle;
    Ellipse ellipse;
    Sector sector;
    stream >> circle >> ellipse >> sector;
    ASSERT_TRUE(stream);
    EXPECT_EQ(circle.radius(), first.radius());
    EXPECT_EQ(ellipse.metric(), second.metric());
    EXPECT_EQ(sector.metric(), third.metric());
}

TEST(Streams, FailedInputKeepsOldValues) {
    Circle circle(2.0);
    Ellipse ellipse(2.0, 3.0);
    Sector sector(2.0, 1.0);
    std::istringstream negative("-1");
    std::istringstream incomplete("1");
    std::istringstream invalid("2 7");
    std::istringstream wrongLabel("Sector: r=1 wrong=1");
    EXPECT_THROW(negative >> circle, std::invalid_argument);
    EXPECT_TRUE((incomplete >> ellipse).fail());
    EXPECT_THROW(invalid >> sector, std::invalid_argument);
    EXPECT_TRUE((wrongLabel >> sector).fail());
    EXPECT_DOUBLE_EQ(circle.radius(), 2.0);
    EXPECT_NEAR(ellipse.metric(), 6 * std::numbers::pi, 1e-6);
    EXPECT_DOUBLE_EQ(sector.metric(), 2.0);
}

TEST(FigureArray, EmptyAndInvalidIndexes) {
    const Figure_Array figures;
    EXPECT_TRUE(figures.empty());
    EXPECT_EQ(figures.size(), 0u);
    EXPECT_DOUBLE_EQ(figures.totalMetric(), 0.0);
    EXPECT_THROW(figures[0], std::out_of_range);
    Figure_Array other;
    EXPECT_THROW(other[0], std::out_of_range);
    EXPECT_THROW(other.remove(0), std::out_of_range);
}

TEST(FigureArray, GrowsAndSumsMetrics) {
    Figure_Array figures;
    figures.add(new Circle(2.0));
    figures.add(new Ellipse(2.0, 3.0));
    figures.add(new Sector(2.0, std::numbers::pi));
    EXPECT_EQ(figures.size(), 3u);
    EXPECT_NEAR(figures.totalMetric(), 12 * std::numbers::pi, 1e-6);
    const Figure_Array& constFigures = figures;
    EXPECT_NE(dynamic_cast<const Ellipse*>(&constFigures[1]), nullptr);
}

TEST(FigureArray, RejectsNullAndDuplicatePointers) {
    Figure_Array figures;
    EXPECT_THROW(figures.add(nullptr), std::invalid_argument);
    auto circle = std::make_unique<Circle>(2.0);
    figures.add(circle.get());
    Figure* item = circle.release();
    EXPECT_THROW(figures.add(item), std::invalid_argument);
    EXPECT_EQ(figures.size(), 1u);
}

TEST(FigureArray, RemoveShiftsElements) {
    Figure_Array figures;
    figures.add(new Circle(1.0));
    figures.add(new Ellipse(2.0, 3.0));
    figures.add(new Sector(2.0, std::numbers::pi));
    figures.remove(1);
    ASSERT_EQ(figures.size(), 2u);
    EXPECT_NE(dynamic_cast<Sector*>(&figures[1]), nullptr);
    EXPECT_NEAR(figures.totalMetric(), 3 * std::numbers::pi, 1e-6);
    figures.remove(1);
    figures.remove(0);
    EXPECT_TRUE(figures.empty());
}

TEST(FigureArray, CopiesFiguresIndependently) {
    Figure_Array figures;
    figures.add(new Circle(2.0));
    Figure_Array copy(figures);
    EXPECT_NE(&copy[0], &figures[0]);
    std::istringstream in("3");
    in >> copy[0];
    EXPECT_NEAR(figures[0].metric(), 4 * std::numbers::pi, 1e-6);
    EXPECT_NEAR(copy[0].metric(), 9 * std::numbers::pi, 1e-6);

    Figure_Array assigned;
    assigned.add(new Sector(3.0, 1.0));
    assigned = figures;
    EXPECT_NE(&assigned[0], &figures[0]);
    EXPECT_DOUBLE_EQ(assigned[0].metric(), figures[0].metric());
}

TEST(FigureArray, MovesAndCanReuseSource) {
    Figure_Array figures;
    figures.add(new Circle(2.0));
    Figure* item = &figures[0];
    Figure_Array moved(std::move(figures));
    ASSERT_TRUE(figures.empty());
    EXPECT_EQ(&moved[0], item);
    figures.add(new Ellipse(2.0, 3.0));
    figures = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(&figures[0], item);
}

TEST(FigureArray, SelfAssignmentPreservesElements) {
    Figure_Array figures;
    figures.add(new Circle(2.0));
    Figure* item = &figures[0];
    Figure_Array& other = figures;
    figures = other;
    EXPECT_EQ(&figures[0], item);
    figures = std::move(other);
    EXPECT_EQ(&figures[0], item);
}

class TrackedCircle : public Circle {
public:
    TrackedCircle(int& alive, bool throwOnClone) : Circle(1.0), alive_(alive), throwOnClone_(throwOnClone) {
        ++alive_;
    }

    ~TrackedCircle() override {
        --alive_;
    }

    Figure* clone() const override {
        if (throwOnClone_) {
            throw std::runtime_error("Clone failed");
        }
        return new TrackedCircle(alive_, false);
    }

private:
    int& alive_;
    bool throwOnClone_;
};

TEST(FigureArray, DestroysObjectsOnRemoveAndAtEndOfScope) {
    int alive = 0;
    {
        Figure_Array figures;
        figures.add(new TrackedCircle(alive, false));
        figures.add(new TrackedCircle(alive, false));
        EXPECT_EQ(alive, 2);
        figures.remove(0);
        EXPECT_EQ(alive, 1);
    }
    EXPECT_EQ(alive, 0);
}

TEST(FigureArray, FailedCloneCleansUpAndKeepsDestination) {
    int alive = 0;
    Figure_Array figures;
    figures.add(new TrackedCircle(alive, false));
    figures.add(new TrackedCircle(alive, true));
    Figure_Array destination;
    destination.add(new Circle(2.0));
    Figure* item = &destination[0];
    EXPECT_THROW(Figure_Array{figures}, std::runtime_error);
    EXPECT_EQ(alive, 2);
    EXPECT_THROW(destination = figures, std::runtime_error);
    EXPECT_EQ(alive, 2);
    EXPECT_EQ(&destination[0], item);
}
