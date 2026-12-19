// C++ object-oriented programming practice: classes, inheritance, virtual functions,
// operator overloading and smart pointers.
// Build and run:  g++ -std=c++17 -Wall -o oop main.cpp && ./oop
#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// Operator overloading: a small 2D vector type.
struct Vec2 {
    double x{0}, y{0};
    Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(double k) const { return {x * k, y * k}; }
    bool operator==(const Vec2& o) const { return x == o.x && y == o.y; }
    double length() const { return std::sqrt(x * x + y * y); }
};

std::ostream& operator<<(std::ostream& out, const Vec2& v) {
    return out << "(" << v.x << ", " << v.y << ")";
}

// Abstract base class with a virtual interface.
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual std::string name() const = 0;
};

class Circle : public Shape {
    double r_;
public:
    explicit Circle(double r) : r_(r) {}
    double area() const override { return M_PI * r_ * r_; }
    std::string name() const override { return "Circle"; }
};

class Rectangle : public Shape {
protected:
    double w_, h_;
public:
    Rectangle(double w, double h) : w_(w), h_(h) {}
    double area() const override { return w_ * h_; }
    std::string name() const override { return "Rectangle"; }
};

class Square : public Rectangle {
public:
    explicit Square(double s) : Rectangle(s, s) {}
    std::string name() const override { return "Square"; }
};

// Marks class: the idea from a university lab exercise, using operator+ to total marks.
class Marks {
    int value_;
public:
    explicit Marks(int v) : value_(v) {}
    int value() const { return value_; }
    Marks operator+(const Marks& o) const { return Marks(value_ + o.value_); }
};

int main() {
    Vec2 a{3, 4}, b{1, 2};
    std::cout << "a + b = " << (a + b) << ", |a| = " << a.length() << ", a * 2 = " << (a * 2) << "\n";

    // Polymorphism through smart pointers: no manual delete needed (RAII).
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(2.0));
    shapes.push_back(std::make_unique<Rectangle>(3.0, 4.0));
    shapes.push_back(std::make_unique<Square>(5.0));
    for (const auto& s : shapes) {
        std::cout << s->name() << " area = " << s->area() << "\n";
    }

    Marks total = Marks(8) + Marks(9) + Marks(25);
    std::cout << "Total marks = " << total.value() << "\n";
    return 0;
}
