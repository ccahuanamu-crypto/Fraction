#include "Fraction.h"

#include <iostream>
#include <numeric>
#include <stdexcept>

Fraction::Fraction(int numerator, int denominator)
  : numerator(numerator), denominator(denominator) {
  if(denominator == 0)
    throw std::invalid_argument("denominator cannot be zero");

  normalize();
}

Fraction::Fraction(int numerator)
  : Fraction(numerator, 1) {
}

int Fraction::num() const {
  return numerator;
}

int Fraction::den() const {
  return denominator;
}

void Fraction::normalize(){
  if (this->denominator < 0){
    this->denominator = this->denominator * (-1);
    this->numerator = this->numerator * (-1);
  }
  int gcd = std::gcd(this->denominator, this->numerator)

  this->numerator = this->numerator / gcd;
  this->denominator = this->denominator / gcd;
}

Fraction& Fraction::operator+=(const Fraction& other){
  (void)other;
  this->numerator = (this->numerator * other->numerator) + (this->denominator * other->denominator);
  this->denominator = this->denominator * other->denominator;

  return *this;
}

Fraction& Fraction::operator-=(const Fraction& other){
  (void)other;
  this->numerator = (this->numerator * other->numerator) - (this->denominator * other->denominator);
  this->denominator = this->denominator * other->denominator;
  return *this;
}

Fraction operator+(Fraction a, const Fraction& b){
  (void)b;
  a += b;
  return a;
}

Fraction operator-(Fraction a, const Fraction& b){
  (void)b;
  a -= b;
  return a;
}

Fraction operator*(const Fraction& a, const Fraction& b){
  (void)a;
  (void)b;

  return Fraction(a.num() * b.num(), a.dem() * b.den();
}

Fraction operator/(const Fraction& a, const Fraction& b){
  (void)a;
  (void)b;
  if (a.den() == 0 || b.den() == 0)
    throw std::invalid_argument("cannot divide by 0");

  return Fraction(a.num() * b.den(), a.den() * b.num());
}

bool operator==(const Fraction& a, const Fraction& b){
  (void)a;
  (void)b;
  return !(a - b).num();
}

bool operator!=(const Fraction& a, const Fraction& b){
  (void)a;
  (void)b;
  return !(a == b);
}

bool operator<(const Fraction& a, const Fraction& b){
  (void)a;
  (void)b;
  return (a.num() * b.dem()) < (b.num() * a.den());
}

bool operator<=(const Fraction& a, const Fraction& b){
  (void)a;
  (void)b;
  return (a < b) || (a == b);
}

bool operator>(const Fraction& a, const Fraction& b){
  (void)a;
  (void)b;
  return !((a < b) || (a == b));
}

bool operator>=(const Fraction& a, const Fraction& b){
  (void)a;
  (void)b;
  return (a > b) || (a == b);
}

std::ostream& operator<<(std::ostream& os, const Fraction& f){
  (void)f;
  os << f.num() << "/" << f.den();

  return os;
}

std::istream& operator>>(std::istream& is, Fraction& f){
  (void)f;

  int num, den;
  char c;

  if (is >> num >> c >> den){
    if (c == "/" && den != 0){
      f = Fraction(num, den);
    }
    else 
      is.setstate(std::ios::failbit);
  }
  else
    is.setstate(std::ios::failbit);
  return is;
}
