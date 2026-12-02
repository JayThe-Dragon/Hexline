#pragma once

#include <string>

class Vertex
{
public:
  // Construction
  Vertex(double x, double y, double z) : x_(x), y_(y), z_(z) {}

  // Getters
  double getX() const {return x_;}
  double getY() const {return y_;}
  double getZ() const {return z_;}

  // Setters
  void setX(double val) {x_ = val;}
  void setY(double val) {y_ = val;}
  void setZ(double val) {z_ = val;}
private:
  double x_;
  double y_;
  double z_;
};

class Null
{
public:
  // Construction
    Null(bool garbage) : garbage_(garbage) {}

    bool isGarbage() const {return garbage_;}


private:
    bool garbage_;

};

std::string to_string(Null null);
std::string to_string(Vertex vertex);
std::string truncDbl(double value);