#pragma once
#include <iostream>
#include <memory>
#include <cmath>
#include <vector>
#include <concepts>

template<class T>
concept Scalar = std::is_arithmetic_v<T>;

template<Scalar T>
struct Point {
    T x, y;
    Point(T a = 0, T b = 0) : x(a), y(b) {}
};

template<Scalar T>
std::ostream& operator<<(std::ostream& os, Point<T> p) {
    return os << "(" << p.x << "," << p.y << ")";
}
template<Scalar T>
class Figure {
public:
    virtual ~Figure() = default;
    virtual double area() const = 0;
    virtual Point<T> center() const = 0;
    virtual void print() const = 0;
    virtual operator double() const { return area(); }
};

template<Scalar T>
class Trapezoid : public Figure<T> {
    Point<T> a, b, c, d;
public:
    Trapezoid(Point<T> p1, Point<T> p2, Point<T> p3, Point<T> p4)
        : a(p1), b(p2), c(p3), d(p4) {}

    double area() const override {
        return 0.5 * std::abs(
            a.x*(b.y - d.y) + b.x*(c.y - a.y) + 
            c.x*(d.y - b.y) + d.x*(a.y - c.y)
        );
    }

    Point<T> center() const override {
        return Point<T>((a.x + b.x + c.x + d.x) / 4, (a.y + b.y + c.y + d.y) / 4);
    }

    void print() const override {
        std::cout << "Trapezoid: " << a << " " << b << " " << c << " " << d << "\n";
    }
};
template<Scalar T>
class Rhombus : public Figure<T> {
    Point<T> center;
    double r;
public:
    Rhombus(Point<T> c, double radius) : center(c), r(radius) {}

    double area() const override {
        return 2 * r * r;
    }

    Point<T> center() const override { return center; }

    void print() const override {
        std::cout << "Rhombus: center " << center << ", side " << r << "\n";
    }
};
template<Scalar T>
class Pentagon : public Figure<T> {
    Point<T> center;
    double r;
public:
    Pentagon(Point<T> c, double radius) : center(c), r(radius) {}

    double area() const override {
        return 2.5 * r * r * std::sin(1.256637); // 72°
    }

    Point<T> center() const override { return center; }

    void print() const override {
        std::cout << "Pentagon: center " << center << ", radius " << r << "\n";
    }
};


template<Scalar T>
std::ostream& operator<<(std::ostream& os, const Figure<T>& f) {
    f.print();
    return os;
}
template<class T>
class Array {
    std::vector<T> v;
public:
    void push_back(T x) { v.push_back(x); }
    void remove(int i) { if (i >= 0 && i < v.size()) v.erase(v.begin() + i); }
    int size() const { return v.size(); }
    T& operator[](int i) { return v[i]; }
    const T& operator[](int i) const { return v[i]; }
};