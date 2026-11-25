#pragma once

class Colour
{
public:
	union {
		float c[4];
		struct { float r, g, b, a; };
	};

	Colour() {
		this->r = 0;
		this->g = 0;
		this->b = 0;
		this->a = 0;
	}
	Colour(float r, float g, float b, float a) {
		this->r = r;
		this->g = g;
		this->b = b;
		this->a = a;
	}
	Colour(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
		this->r = r;
		this->g = g;
		this->b = b;
		this->a = a;
	}

	Colour operator+(const Colour& colour) const {
		return Colour(r + colour.r, g + colour.g, b + colour.b, a + colour.a);
	}
	Colour operator*(const Colour& colour) const {
		return Colour(r * colour.r, g * colour.g, b * colour.b, a * colour.a);
	}
	Colour operator*(const float scaler) const {
		return Colour(r * scaler, g * scaler, b * scaler, a * scaler);
	}
	Colour operator/(const float scaler) const {
		return Colour(r / scaler, g / scaler, b / scaler, a / scaler);
	}
};

