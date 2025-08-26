#pragma once
#include <cassert>
#include <cmath>
#include <numbers>

struct Vector3 {
	double x, y, z;
	friend std::ostream& operator<<(std::ostream& out, const Vector3& vec) {
		out << '(' << vec.x << ',' << vec.y << ',' << vec.z << ')';
		return out;
	}
};


class Curve {
public:
	virtual Vector3 getPoint(double t) const = 0;
	virtual Vector3 getDerivative(double t) const = 0;
};


class Circle : public Curve {
public:
	Circle(double r) {
		assert(r>0,"Radius of a circle should be greater than 0");
		radius = r;
	}

	virtual Vector3 getPoint(double t)  const override {
		return { radius * cos(t), radius*sin(t),0};
	}

	virtual Vector3 getDerivative(double t) const override {
		return { -radius * sin(t),radius * cos(t),0 };
	}

	double getRadius() const {
		return radius;
	}

private:
	double radius;
};

class Ellipse : public Curve {
public:
	Ellipse(double rx, double ry) {
		assert(rx > 0 && ry>0, "Radii of a ellipse should be greater than 0");
		radiusX = rx;
		radiusY = ry;
	}

	virtual Vector3 getPoint(double t) const override {
		return { radiusX * cos(t), radiusY * sin(t),0 };
	}

	virtual Vector3 getDerivative(double t) const override {
		return { -radiusX * sin(t),radiusY * cos(t),0 };
	}

	double getRadiusX() const {
		return radiusX;
	}
	double getRadiusY() const {
		return radiusY;
	}
private:
	double radiusY;
	double radiusX;
};

class Helix : public Curve {
public:
	Helix(double r, double st) {
		assert(r > 0, "Radius of a helix should be greater than 0");
		radius = r;
		step = st;
	}

	virtual Vector3 getPoint(double t) const override {
		return { radius * cos(t), radius * sin(t),t/(std::numbers::pi * 2)*step};
	}

	virtual Vector3 getDerivative(double t) const override {
		return { -radius * sin(t),radius * cos(t),step/(std::numbers::pi*2)};
	}


	double getRadius() const {
		return radius;
	}
	double getStep() const {
		return step;
	}
private:
	double radius;
	double step;
};