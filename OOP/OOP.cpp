#include <iostream>
using namespace std;

class Fraction
{
private:
    int _numerator;
    int _denominator;

public:
    Fraction(int num, int den)
    {
        _numerator = num;
        _denominator = den;
    }

    Fraction Multiply(const Fraction& other)
    {
        return Fraction(_numerator * other._numerator,
            _denominator * other._denominator);
    }

    Fraction Add(const Fraction& other)
    {
        int num = _numerator * other._denominator +
            other._numerator * _denominator;

        int den = _denominator * other._denominator;

        return Fraction(num, den);
    }

    Fraction Minus(const Fraction& other)
    {
        int num = _numerator * other._denominator -
            other._numerator * _denominator;

        int den = _denominator * other._denominator;

        return Fraction(num, den);
    }

    Fraction Divide(const Fraction& other)
    {
        return Fraction(_numerator * other._denominator,
            _denominator * other._numerator);
    }

    void Simplify()
    {
        int a = _numerator;
        int b = _denominator;

        while (b != 0)
        {
            int temp = b;
            b = a % b;
            a = temp;
        }

        _numerator /= a;
        _denominator /= a;
    }

    void Print()
    {
        cout << _numerator << "/" << _denominator << endl;
    }
};

class Point
{
private:
    int x;
    int y;

public:
    Point()
    {
        x = 0;
        y = 0;
    }

    Point(int x, int y)
    {
        this->x = x;
        this->y = y;
    }

    int getX() { return x; }
    int getY() { return y; }

    void setX(int x) { this->x = x; }
    void setY(int y) { this->y = y; }

    void print()
    {
        cout << "(" << x << ", " << y << ")" << endl;
    }
};

class Counter
{
private:
    int _min;
    int _max;
    int _currentValue;

public:
    Counter(int min, int max)
    {
        _min = min;
        _max = max;
        _currentValue = min;
    }

    void increment()
    {
        _currentValue++;
        if (_currentValue > _max)
            _currentValue = _min;
    }

    void decrement()
    {
        _currentValue--;
        if (_currentValue < _min)
            _currentValue = _max;
    }

    int getCurrent()
    {
        return _currentValue;
    }
};

int main()
{
    cout << "===== FRACTION =====" << endl;

    Fraction f1(4, 7);
    Fraction f2(2, 3);

    cout << "Multiply: ";
    f1.Multiply(f2).Print();

    cout << "Add: ";
    f1.Add(f2).Print();

    cout << "Minus: ";
    f1.Minus(f2).Print();

    cout << "Divide: ";
    f1.Divide(f2).Print();

    cout << "Simplify: ";
    Fraction f3(8, 4);
    f3.Simplify();
    f3.Print();

    cout << "\n===== POINT =====" << endl;

    Point p1;
    p1.setX(5);
    p1.setY(10);
    p1.print();

    Point p2(3, 7);
    p2.print();

    cout << "Getter X: " << p2.getX() << endl;
    cout << "Getter Y: " << p2.getY() << endl;

    cout << "\n===== COUNTER =====" << endl;

    Counter c(0, 5);

    c.increment();
    cout << c.getCurrent() << endl;

    c.increment();
    cout << c.getCurrent() << endl;

    c.increment();
    cout << c.getCurrent() << endl;

    c.increment();
    cout << c.getCurrent() << endl;

    c.increment();
    cout << c.getCurrent() << endl;

    c.increment();
    cout << c.getCurrent() << endl;

    c.decrement();
    cout << c.getCurrent() << endl;

    return 0;
}
