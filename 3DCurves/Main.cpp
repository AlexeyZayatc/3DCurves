#include <iostream>
#include <random>
#include <vector>
#include <memory>
#include <numbers>
#include <algorithm>
#include <execution>

#include "Curves.hpp"


int main() {
	constexpr std::size_t vectorSize = 50;

	std::vector<std::shared_ptr<Curve>> curves;
	curves.reserve(vectorSize);
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<double> distrib(0,15);
	std::uniform_int_distribution curvePick(0,2);
	for (std::size_t i = 0; i < vectorSize; i++) {
		switch (curvePick(gen)) {
		case 0:
			curves.emplace_back(std::make_shared<Circle>(distrib(gen)));
			break;
		case 1:
			curves.emplace_back(std::make_shared<Ellipse>(distrib(gen),distrib(gen)));
			break;
		case 2:
			curves.emplace_back(std::make_shared<Helix>(distrib(gen),distrib(gen)));
			break;
		}
	}


	for (const auto& curve : curves) {
		std::cout << curve->getPoint(std::numbers::pi /4.0) << ' ' << curve->getDerivative(std::numbers::pi/4.0) << "\n";
	}

	std::vector<std::shared_ptr<Circle>> circles;
	circles.reserve(vectorSize);
	for (const auto& curve : curves) {
		if (auto pointer = std::dynamic_pointer_cast<Circle, Curve>(curve)) {
			circles.push_back(pointer);
		}
	}

	std::sort(std::execution::par, circles.begin(), circles.end(),[](const std::shared_ptr<Circle>& lhs, const std::shared_ptr<Circle>& rhs){
		return lhs->getRadius() < rhs->getRadius();
		});

	double totalRadiiSum = std::transform_reduce(std::execution::par,
		circles.begin(), 
		circles.end(), 
		0.0,
		std::plus<double>{},
		[](const std::shared_ptr<Circle>& circle) {
		return circle->getRadius();
		});


	std::cout << "Total radii sum: " << totalRadiiSum << "\n";
	return 0;
}