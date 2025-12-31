#pragma once
#include<utility>
#include<cmath>

class Vector2 final
{
    public:
    Vector2()=default;
    Vector2(double x,double y):x(x),y(y){}

    Vector2(const Vector2&)=default;
    Vector2(Vector2&&)=default;

    ~Vector2()=default;

    Vector2& operator=(const Vector2&)=default;
    Vector2& operator=(Vector2&&)=default;

    Vector2 operator+(const Vector2& rVector2) const
    {
        return {x+rVector2.x,y+rVector2.y};
    }

    Vector2 operator-(const Vector2& rVector2) const
    {
        return {x-rVector2.x,y-rVector2.y};
    }

    Vector2& operator+=(const Vector2& rVector2)
    {
      x += rVector2.x;
      y += rVector2.y;
      return *this;
    }

    Vector2& operator-=(const Vector2& rVector2)
    {
      x -= rVector2.x;
      y -= rVector2.y;
      return *this;
    }

    double operator*(const Vector2& rVector2) const
    {
        return (x*rVector2.x)+(y*rVector2.y);
    }

    Vector2 operator*(double scalar) const
    {
       return {x*scalar,y*scalar};
    }

    Vector2 operator/(double scalar) const
    {
      return {x / scalar, y / scalar};
    }

    [[nodiscard]] double length() const
    {
        return std::sqrt((x*x)+(y*y));
    }

    // 访问器
    [[nodiscard]] double getX() const { return x; }
    [[nodiscard]] double getY() const { return y; }

    // 修改器
    void setX(double newX) { x = newX; }
    void setY(double newY) { y = newY; }

    // 静态常量
    static Vector2 zero() { return {0.0, 0.0}; }
    static Vector2 one() { return {1.0, 1.0}; }
    static Vector2 up() { return {0.0, 1.0}; }
    static Vector2 down() { return {0.0, -1.0}; }
    static Vector2 left() { return {-1.0, 0.0}; }
    static Vector2 right() { return {1.0, 0.0}; }

  private:
    double x,y;
};



class Vector3 final
{
public:
  Vector3() = default;
  Vector3(double x, double y,double z) : x(x), y(y),z(z) {}

  Vector3(const Vector3&) = default;
  Vector3(Vector3&&) = default;

  ~Vector3() = default;

  Vector3& operator=(const Vector3&) = default;
  Vector3& operator=(Vector3&&) = default;

  Vector3 operator+(const Vector3& rVector3) const
  {
    return {x + rVector3.x, y + rVector3.y,z+rVector3.z};
  }

  Vector3 operator-(const Vector3& rVector3) const
  {
    return {x - rVector3.x, y - rVector3.y, z - rVector3.z};
  }

  Vector3& operator+=(const Vector3& rVector3)
  {
    x += rVector3.x;
    y += rVector3.y;
    z += rVector3.z;
    return *this;
  }

  Vector3& operator-=(const Vector3& rVector3)
  {
    x -= rVector3.x;
    y -= rVector3.y;
    z -= rVector3.z;
    return *this;
  }

  double operator*(const Vector3& rVector3) const
  {
    return (x * rVector3.x) + (y * rVector3.y)+(z*rVector3.z);
  }

  Vector3 operator*(double scalar) const { return {x * scalar, y * scalar,z*scalar}; }
  
  [[nodiscard]] Vector3 cross(const Vector3& rVector3) const
  {
    return{(y*rVector3.z)-(z*rVector3.y),
          (z*rVector3.x)-(x*rVector3.z),
          (x*rVector3.y)-(y*rVector3.x)
          };
  }


  Vector3 operator/(double scalar) const { return {x / scalar, y / scalar,z/scalar}; }

  [[nodiscard]] double length() const { return std::sqrt((x * x) + (y * y)+(z*z)); }

  // 访问器
  [[nodiscard]] double getX() const { return x; }
  [[nodiscard]] double getY() const { return y; }

  // 修改器
  void setX(double newX) { x = newX; }
  void setY(double newY) { y = newY; }
  void setZ(double newZ) { z = newZ; }

  // 静态常量
  static Vector3 zero() { return {0.0, 0.0, 0.0}; }
  static Vector3 one() { return {1.0, 1.0, 1.0}; }
  static Vector3 up() { return {0.0, 1.0, 0.0}; }
  static Vector3 down() { return {0.0, -1.0, 0.0}; }
  static Vector3 left() { return {-1.0, 0.0, 0.0}; }
  static Vector3 right() { return {1.0, 0.0, 0.0}; }
  static Vector3 forward() { return {0.0, 0.0, 1.0}; }
  static Vector3 back() { return {0.0, 0.0, -1.0}; }

private:
  double x=0.0F;
  double y=0.0F;
  double z=0.0F;
};
