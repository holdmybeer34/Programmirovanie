#include "complex.hpp"
#include <iostream>
#include <cmath>

Complex::Complex(double real, double image){
    real_ = real;
    image_ = image;
}

Complex::Complex(const Complex& other){
    real_ = other.real_;
    image_ = other.image_;
}

Complex::~Complex(){};

Complex Complex::operator+(const Complex& other){
    return Complex(real_ + other.real_, image_ + other.image_);
}

Complex Complex::operator-(const Complex& other){
    return Complex(real_ - other.real_, image_ - other.image_);
}

Complex Complex::operator*(const Complex& other){
    return Complex(
        real_ * other.real_ - image_ * other.image_,
        real_ * other.image_ + image_ * other.real_
    );
}

Complex Complex::operator/(const Complex& other){
    double znam = other.real_ * other.real_ + other.image_ * other.image_;
    return Complex(
        (real_ * other.real_ + image_ * other.image_) / znam,
        (image_ * other.real_ - real_ * other.image_) / znam
    );
}

Complex& Complex::operator=(const Complex& other){
    if(&other != this){
        real_ = other.real_;
        image_ = other.image_;
    }
    return *this;
}

Complex& Complex::operator+=(const Complex& other){
    real_ += other.real_;
    image_ += other.image_;

    return *this;
}

Complex& Complex::operator-=(const Complex& other){
    real_ -= other.real_;
    image_ -= other.image_;

    return *this;
}

Complex& Complex::operator++(){
    real_ += 1.0;

    return *this;
}

Complex Complex::operator++(int){
    Complex temp(*this);
    real_ += 1.0;

    return temp;
}

Complex& Complex::operator--(){
    real_ -= 1.0;

    return *this;
}

Complex Complex::operator--(int){
    Complex temp(*this);
    real_ -= 1.0;

    return temp;
}

bool Complex::operator>(const Complex& other) const {
    double mod1 = std::sqrt(real_ * real_ + image_ * image_);
    double mod2 = std::sqrt(other.real_ * other.real_ + other.image_ * other.image_);
    return mod1 > mod2;
}

bool Complex::operator<(const Complex& other) const {
    double mod1 = std::sqrt(real_ * real_ + image_ * image_);
    double mod2 = std::sqrt(other.real_ * other.real_ + other.image_ * other.image_);
    return mod1 < mod2;
}

bool Complex::operator==(const Complex& other) const {
    return (real_ == other.real_ && image_ == other.image_);
}

bool Complex::operator!=(const Complex& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Complex& complex) {
    if (complex.image_ != 0) {
        os << complex.real_ << (complex.image_ > 0 ? "+" : "") << complex.image_ << "i";
    } else {
        os << complex.real_;
    }

    return os;
}

std::istream& operator>>(std::istream& is, Complex& complex) {
    is >> complex.real_ >> complex.image_;
    return is;
}

void Complex::show() const {
    std::cout << *this << std::endl;
}