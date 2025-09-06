/* Create a RationalNumber(fractions) class like the one in Exercise 9.6.
Provide the following capabilities:
a. Create the class as a template class
b. Create a constructor that prevents a 0 denominator in a fraction, reduces or simplifies
fractions that are not in reduced form and avoids negative denominators.
c. Overload the addition, subtraction, multiplication and division operators for this class.
d. Overload the relational and equality operators for this class. */

#include <iostream>
#include <numeric>  // for std::gcd

using namespace std;

template <typename T>
class RationalNumber {
private:
    T num, den; // numerator, denominator

    // Euclidean algorithm for gcd
    T gcd_custom(T a, T b) {
        while (b != 0) {
            T temp = b;
            b = a % b;
            a = temp;
        }
        return (a < 0) ? -a : a; // always positive
    }

    void simplify() {
        T g = gcd_custom(num, den);
        num /= g;
        den /= g;
        if (den < 0) { // keep denominator positive
            num = -num;
            den = -den;
        }
    }

public:
    // Constructor
    RationalNumber(T n = 0, T d = 1) {
        if (d == 0) {
            cout << "Denominator cannot be zero, setting to 1.\n";
            d = 1;
        }
        num = n;
        den = d;
        simplify();
    }

    // Arithmetic operators
    RationalNumber operator+(const RationalNumber& other) const {
        return RationalNumber(num * other.den + other.num * den, den * other.den);
    }
    RationalNumber operator-(const RationalNumber& other) const {
        return RationalNumber(num * other.den - other.num * den, den * other.den);
    }
    RationalNumber operator*(const RationalNumber& other) const {
        return RationalNumber(num * other.num, den * other.den);
    }
    RationalNumber operator/(const RationalNumber& other) const {
        return RationalNumber(num * other.den, den * other.num);
    }

    // Comparison operators
    bool operator==(const RationalNumber& other) const {
        return num == other.num && den == other.den;
    }
    bool operator!=(const RationalNumber& other) const {
        return !(*this == other);
    }
    bool operator<(const RationalNumber& other) const {
        return num * other.den < other.num * den;
    }
    bool operator>(const RationalNumber& other) const {
        return other < *this;
    }

    // Output operator
    friend ostream& operator<<(ostream& os, const RationalNumber& r) {
        os << r.num << "/" << r.den;
        return os;
    }
};

int main() {
    RationalNumber<int> r1(3, 4), r2(5, 7);

    cout << "r1 = " << r1 << "\n";
    cout << "r2 = " << r2 << "\n";

    cout << "r1 + r2 = " << (r1 + r2) << "\n";
    cout << "r1 - r2 = " << (r1 - r2) << "\n";
    cout << "r1 * r2 = " << (r1 * r2) << "\n";
    cout << "r1 / r2 = " << (r1 / r2) << "\n";

    cout << "r1 == r2? " << (r1 == r2 ? "true" : "false") << "\n";
    cout << "r1 != r2? " << (r1 != r2 ? "true" : "false") << "\n";

    RationalNumber<int> r3(6, 8); // should reduce to 3/4
    cout << "r3 = " << r3 << "\n";
    cout << "r1 == r3? " << (r1 == r3 ? "true" : "false") << "\n";

    return 0;
}
