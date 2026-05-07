#pragma once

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

		void operator += (const Vector2& obj);
		void operator -= (const Vector2& obj);
		void operator *= (const float val);
		void operator /= (const float val);

		void normalize();
		Vector2 normalized() const;
		float length() const;

		float dist(const Vector2& obj);


};
