#include <iostream>
#include <cmath>
#include <string>
#include <clocale>

using namespace std;

const double MY_PI = 3.141592653589793;

class GeometricalPoint {
protected:
    double coord_x;
    double coord_y;
    string object_name;

public:
    GeometricalPoint(double x_val = 0.0, double y_val = 0.0, string name_str = "Точка")
        : coord_x(x_val), coord_y(y_val), object_name(name_str) {
    }

    virtual ~GeometricalPoint() {}

    virtual void print() const {
        cout << object_name << " -> Координати: (" << coord_x << ", " << coord_y << ")" << endl;
    }
};

class GeometricalCircle : public GeometricalPoint {
protected:
    double circle_radius;

public:
    GeometricalCircle(double x_val, double y_val, double r_val, string name_str = "Коло")
        : GeometricalPoint(x_val, y_val, name_str), circle_radius(r_val) {
        if (circle_radius < 0) circle_radius = 0;
    }

    virtual ~GeometricalCircle() {}

    double getArea() const {
        return MY_PI * circle_radius * circle_radius;
    }

    void print() const override {
        GeometricalPoint::print();
        cout << "  Радiус: " << circle_radius << ", Площа: " << getArea() << endl;
    }
};

class GeometricalRing : public GeometricalCircle {
private:
    double inner_radius;

public:
    GeometricalRing(double x_val, double y_val, double outer_r, double inner_r, string name_str = "Кiльце")
        : GeometricalCircle(x_val, y_val, outer_r, name_str), inner_radius(inner_r) {
        if (inner_radius < 0) inner_radius = 0;
        if (inner_radius > circle_radius) {
            swap(inner_radius, circle_radius);
        }
    }

    virtual ~GeometricalRing() {}

    double getArea() const {
        double outer_area = MY_PI * circle_radius * circle_radius;
        double inner_area = MY_PI * inner_radius * inner_radius;
        return outer_area - inner_area;
    }

    void print() const override {
        GeometricalPoint::print();
        cout << "  Зовнiшнiй радiус: " << circle_radius
            << ", Внутрiшнiй радiус: " << inner_radius
            << ", Площа кiльця: " << getArea() << endl;
    }
};

class GeometricalEllipse : public GeometricalPoint {
private:
    double semi_major_axis;
    double semi_minor_axis;

public:
    GeometricalEllipse(double x_val, double y_val, double a_val, double b_val, string name_str = "Елiпс")
        : GeometricalPoint(x_val, y_val, name_str), semi_major_axis(a_val), semi_minor_axis(b_val) {
        if (semi_major_axis < 0) semi_major_axis = 0;
        if (semi_minor_axis < 0) semi_minor_axis = 0;
    }

    virtual ~GeometricalEllipse() {}

    double getArea() const {
        return MY_PI * semi_major_axis * semi_minor_axis;
    }

    void print() const override {
        GeometricalPoint::print();
        cout << "  Велика пiввiсь (a): " << semi_major_axis
            << ", Мала пiввiсь (b): " << semi_minor_axis
            << ", Площа елiпса: " << getArea() << endl;
    }
};

int main() {
    setlocale(LC_ALL, "Ukrainian");

    cout << "=== ДЕМОНСТРАЦIЯ РОБОТИ КЛАСIВ ===" << endl << endl;

    GeometricalPoint testPointObject(10.0, 20.0, "Маркер сховища");
    testPointObject.print();
    cout << endl;

    GeometricalCircle testCircleObject(0.0, 0.0, 15.5, "Радiус виявлення ворога");
    testCircleObject.print();
    cout << endl;

    GeometricalRing testRingObject(5.0, 5.0, 25.0, 10.0, "Безпечна зона (Кiльцева)");
    testRingObject.print();
    cout << endl;

    GeometricalEllipse testEllipseObject(100.0, -50.0, 30.0, 15.0, "Аномальна зона на картi");
    testEllipseObject.print();
    cout << endl;

    return 0;
}