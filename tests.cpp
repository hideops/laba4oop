#include "figure.h"
#include <gtest/gtest.h>
#include <memory>
using namespace std;

TEST(Trapezoid, SimpleArea) {
    Trapezoid<int> t(0,0, 6,0, 5,4, 1,4);
    EXPECT_NEAR(t.area(), 16.0, 0.1);
}
TEST(Trapezoid, WeirdPoints) {
    Trapezoid<double> t(1.5,2.3, 8.7,1.1, 7.2,5.9, 2.8,6.1);
    EXPECT_NEAR(t.area(), 18.4, 0.2);
}

TEST(Trapezoid, NegativeCoords) {
    Trapezoid<int> t(-5,-3, 3,-3, 2,5, -4,5);
    EXPECT_NEAR(t.area(), 48.0, 0.1);
}

TEST(Trapezoid, Center) {
    Trapezoid<int> t(0,0, 10,0, 8,6, 2,6);
    auto c = t.center();
    EXPECT_NEAR(c.x, 5.0, 0.01);
    EXPECT_NEAR(c.y, 3.0, 0.01);
}
TEST(Rhombus, Basic) {
    Rhombus<double> r({0,0}, 5);
    EXPECT_NEAR(r.area(), 50.0, 0.1);
}

TEST(Rhombus, OffsetCenter) {
    Rhombus<double> r({3.5, -2.1}, 4);
    EXPECT_NEAR(r.area(), 32.0, 0.1);
    EXPECT_EQ(r.center().x, 3.5);
    EXPECT_EQ(r.center().y, -2.1);
}
TEST(Rhombus, Tiny) {
    Rhombus<double> r({0,0}, 0.1);
    EXPECT_NEAR(r.area(), 0.02, 0.001);
}

TEST(Pentagon, Regular) {
    Pentagon<double> p({0,0}, 3);
    EXPECT_NEAR(p.area(), 15.48, 0.1);
}

TEST(Pentagon, Shifted) {
    Pentagon<double> p({10, -5}, 2.5);
    EXPECT_NEAR(p.area(), 10.76, 0.1);
    EXPECT_EQ(p.center().x, 10);
    EXPECT_EQ(p.center().y, -5);
}

TEST(Array, PushAndSize) {
    Array<shared_ptr<Figure<double>>> a;
    a.push_back(make_shared<Trapezoid<double>>(0,0,4,0,3,3,1,3));
    a.push_back(make_shared<Rhombus<double>>({0,0}, 2));
    EXPECT_EQ(a.size(), 2);
}
TEST(Array, RemoveFirst) {
    Array<shared_ptr<Figure<int>>> a;
    a.push_back(make_shared<Trapezoid<int>>(0,0,4,0,3,3,1,3));
    a.push_back(make_shared<Rhombus<int>>({0,0}, 2));
    a.push_back(make_shared<Pentagon<int>>({0,0}, 1));
    a.remove(0);
    EXPECT_EQ(a.size(), 2);
    EXPECT_NEAR(a[0]->area(), 8.0, 0.1);  // ромб
}

TEST(Array, RemoveLast) {
    Array<shared_ptr<Figure<int>>> a;
    a.push_back(make_shared<Trapezoid<int>>(0,0,4,0,3,3,1,3));
    a.push_back(make_shared<Rhombus<int>>({0,0}, 2));
    a.remove(1);
    EXPECT_EQ(a.size(), 1);
    EXPECT_NEAR(a[0]->area(), 9.0, 0.1);
}

TEST(Array, RemoveMiddle) {
    Array<shared_ptr<Figure<int>>> a;
    a.push_back(make_shared<Trapezoid<int>>(0,0,4,0,3,3,1,3));
    a.push_back(make_shared<Rhombus<int>>({0,0}, 2));
    a.push_back(make_shared<Pentagon<int>>({0,0}, 1));
    a.remove(1);
    EXPECT_EQ(a.size(), 2);
    EXPECT_NEAR(a[0]->area(), 9.0, 0.1);
    EXPECT_NEAR(a[1]->area(), 3.44, 0.1);
}
TEST(Array, EmptyAfterRemoveAll) {
    Array<shared_ptr<Figure<int>>> a;
    a.push_back(make_shared<Rhombus<int>>({0,0}, 1));
    a.remove(0);
    EXPECT_EQ(a.size(), 0);
}
TEST(Mixed, TotalArea) {
    Array<shared_ptr<Figure<double>>> a;
    a.push_back(make_shared<Trapezoid<double>>(0,0,10,0,8,5,2,5));
    a.push_back(make_shared<Rhombus<double>>({0,0}, 4));
    a.push_back(make_shared<Pentagon<double>>({0,0}, 3));

    double sum = 0;
    for (int i = 0; i < a.size(); i++)
        sum += double(*a[i]);

    EXPECT_NEAR(sum, 35.0 + 32.0 + 15.48, 0.5);
}
TEST(Conversion, DoubleCast) {
    Trapezoid<int> t(0,0,4,0,3,3,1,3);
    double x = t;
    EXPECT_NEAR(x, 9.0, 0.1);
}