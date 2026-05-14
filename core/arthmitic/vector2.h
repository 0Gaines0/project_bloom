#pragma once

#include <cstddef>
#include <functional>
const int SQUARED = 2;
class Vector2 
{
	public:
		float x;
		float y;


		Vector2(const float xVal, const float yVal);
		Vector2();
		~Vector2();

		bool operator == (Vector2 const& obj);
		bool operator != (Vector2 const& obj);
		Vector2 operator + (Vector2 const& obj);
		Vector2 operator - (Vector2 const& obj);
		Vector2 operator * (const float val);
		Vector2 operator / (const float val);

		bool operator==(const Vector2& obj) const;
		bool operator!=(const Vector2& obj) const;

		Vector2 operator+(const Vector2& obj) const;
		Vector2 operator-(const Vector2& obj) const;
		Vector2 operator*(float val) const;
		Vector2 operator/(float val) const;

float dist(const Vector2& obj) const;

		void operator += (const Vector2& obj);
		void operator -= (const Vector2& obj);
		void operator *= (const float val);
		void operator /= (const float val);

		void normalize();
		Vector2 normalized() const;
		float length() const;

		float dist(const Vector2& obj);


};

struct Vector2Hash
{
	std::size_t operator()(const Vector2& v) const
	{
		int x = static_cast<int>(v.x);
		int y = static_cast<int>(v.y);

		return std::hash<int>{}(x) ^ (std::hash<int>{}(y) << 1);
	}
};
