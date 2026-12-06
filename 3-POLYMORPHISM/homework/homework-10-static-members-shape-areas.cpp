#include <iostream>

using namespace std;


/*
    Inheritance and Polymorphism with Static members
*/

/*
    Exercise: Implement static methods within the Circle and Rectangle classes 
    to calculate the areas of circles and rectangles, respectively. 
    Additionally, create a static method in the Shape class to compare the areas of two shapes.

    Tasks:

    1. Implement the CalculateArea static methods in the Circle and Rectangle classes to calculate the areas of circles and rectangles, respectively.
    2. Create a static method in the Shape class to compare the areas of two shapes. You'll need to access the CalculateArea static methods in the derived classes for this comparison.
    3. In the main function, prompt the user to enter the radius for a circle and the width and height for a rectangle.
    4. Calculate and display the areas of the circle and rectangle using the static methods.

    Implement comparisons of areas using the static method in the Shape class to determine if the areas are equal.
*/

class Shape {
public:
    static void CompareAreas(double radius, double width, double height);
};

class Circle : public Shape {
public:
    Circle(double radius) : radius(radius) {}

    static double CalculateArea(double radius) {
        return 3.14159265359 * radius * radius;
    }

private:
    double radius;
};

class Rectangle : public Shape {
public:
    Rectangle(double width, double height) : width(width), height(height) {}

    static double CalculateArea(double width, double height) {
        return width * height;
    }

private:
    double width;
    double height;



};

 void Shape::CompareAreas(double radius, double width, double height) {
    double circleArea = Circle::CalculateArea(radius);
    double rectangleArea = Rectangle::CalculateArea(width, height);

    if (circleArea > rectangleArea) {
        cout << "Circle has a larger area";
    }
    else if (rectangleArea > circleArea) {
        cout << "Rectangle has a larger area";
    }
    else {
        cout << "Areas are equal";
    }
}

int main() {
    double circleRadius, rectWidth, rectHeight;

    cout << "Enter the radius of a circle: ";
    cin >> circleRadius;

    cout << "Enter the width and height of a rectangle: ";
    cin >> rectWidth >> rectHeight;

    double circleArea = Circle::CalculateArea(circleRadius);
    double rectangleArea = Rectangle::CalculateArea(rectWidth, rectHeight);

    cout << "Circle area: " << circleArea << endl;
    cout << "Rectangle area: " << rectangleArea << endl;

    Shape::CompareAreas(circleRadius, rectWidth, rectHeight);

    return 0;
}