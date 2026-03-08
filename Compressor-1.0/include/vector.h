#pragma once
#include <math.h>
#include <Arduino.h>

class Vector{
public:
  inline Vector operator+(const Vector& a) const{
    return Vector(x + a.x, y + a.y, z + a.z);
  }

  inline Vector operator-(const Vector& a) const{
    return Vector(x - a.x, y - a.y, z - a.z);
  }
  inline Vector operator/(const double& a) const{
    return Vector(x/a, y/a, z/a);
  }

  inline Vector operator*(const int a) const{
    return Vector(x*a, y*a, z*a);
  }

  inline bool operator==(const Vector& a) const{
    return (x == a.x) && (y == a.y) && (z == a.z);
  }
  inline bool operator!=(const Vector& a) const{
    return (x != a.x) || (y != a.y) || (z != a.z);
  }

  inline double module() const {
    return sqrt(x*x + y*y + z*z);
  }

  inline void trim(double threshold = 0.001){
      if (abs(x) < threshold) {
        x = 0;
      } 
      if (abs(y) < threshold){
        y = 0;
      }
      if (abs(z) < threshold){
        z = 0;
      }
  }


  void print(const String& name) const{
    Serial.printf("%s: %f %f %f \n", name.c_str(), x, y, z);
  }

  Vector mmToInches() {
    return (*this)/25.4;

  }


  static Vector v_abs(const Vector& v) {
    return Vector(abs(v.x), abs(v.y), abs(v.z));
  }

  void zero(){
    x = 0; y = 0; z = 0;
  }


  Vector(double x, double y, double z) : 
    x(x),
    y(y),
    z(z)
  {}

  Vector()
  {}

  double x = 0;
  double y = 0;
  double z = 0;

};