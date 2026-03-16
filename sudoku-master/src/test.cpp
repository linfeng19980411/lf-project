#include <iostream>
#include <string>
using namespace std;

class Shape {
public:
    virtual double area() = 0;
    virtual double perimeter() = 0;
    virtual display() const {
        cout << "Shape" << endl;
    }

    virtual ~Shape() {
        cout << "Destructor called" << endl;
    }
};

class Circle : public Shape {
private:
    double radius;
public:
    Circle(double r) : radius(r) {}

    double area() override {
        return 3.14 * radius * radius;
    }

    double perimeter() override {
        return 2 * 3.14 * radius;
    }

    void display() const override {
        cout << "Circle with radius: " << radius << endl;
        cout << "Area: " << area() << endl;
        cout << "Perimeter: " << perimeter() << endl;
    }

    ~Circle() {
        cout << "Circle destructor called" << endl;
    }
};