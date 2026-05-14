#include "vector2.h"
#include <cmath>

Vector2::Vector2(){}

Vector2::Vector2(const float xVal, const float yVal)
{
	this->x = xVal;
	this->y = yVal;
}

Vector2::~Vector2()
{

}

bool Vector2::operator == (const Vector2& obj)
{
	return this->x == obj.x && this->y == obj.y;
}

bool Vector2::operator != (const Vector2& obj)
{
	return this->x != obj.x || this->y != obj.y;
}

Vector2 Vector2::operator + (const Vector2& obj)
{
	float newX = this->x + obj.x;
	float newY = this->y + obj.y;
	return Vector2(newX,newY);
}

Vector2 Vector2::operator - (const Vector2& obj)
{
	float newX = this->x - obj.x;
	float newY = this->y - obj.y;
	return Vector2(newX, newY);
}

Vector2 Vector2::operator*(const float val)
{
	return Vector2(this->x * val, this->y * val);
}

Vector2 Vector2::operator / (const float val)
{
	return Vector2(this->x / val, this->y / val);
}


void Vector2::operator += (const Vector2& obj)
{
	this->x += obj.x;
	this->y += obj.y;
}

void Vector2::operator -= (const Vector2& obj)
{
	this->x -= obj.x;
	this->y -= obj.y;
}

void Vector2::operator *= (const float val)
{
	this->x *= val;
	this->y *= val;
}

void Vector2::operator /= (const float val)
{
	this->x /= val;
	this->y /= val;
}

float Vector2::length() const
{
	float xSquared = std::pow(this->x, SQUARED);
	float ySquared = std::pow(this->y, SQUARED);

	return std::sqrt(xSquared + ySquared);
}

void Vector2::normalize()
{
	this->x = this->x / this->length();
	this->y = this->y / this->length();
}

Vector2 Vector2::normalized() const
{
    float len = this->length();
    return (len > 0.f) ? Vector2(this->x / len, this->y / len) : Vector2(0.f, 0.f);
}


float Vector2::dist(const Vector2& obj)
{
	float xResult = std::pow(this->x - obj.x, SQUARED);
	float yResult = std::pow(this->y - obj.y, SQUARED);
	return std::sqrt(xResult + yResult);
}

bool Vector2::operator==(const Vector2& obj) const
{
	return this->x == obj.x && this->y == obj.y;
}

bool Vector2::operator!=(const Vector2& obj) const
{
	return !(*this == obj);
}

Vector2 Vector2::operator+(const Vector2& obj) const
{
	return Vector2(this->x + obj.x, this->y + obj.y);
}

Vector2 Vector2::operator-(const Vector2& obj) const
{
	return Vector2(this->x - obj.x, this->y - obj.y);
}

Vector2 Vector2::operator*(float val) const
{
	return Vector2(this->x * val, this->y * val);
}

Vector2 Vector2::operator/(float val) const
{
	return Vector2(this->x / val, this->y / val);
}

float Vector2::dist(const Vector2& obj) const
{
	float xResult = std::pow(this->x - obj.x, SQUARED);
	float yResult = std::pow(this->y - obj.y, SQUARED);
	return std::sqrt(xResult + yResult);
}
