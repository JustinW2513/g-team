#pragma once

#include <vector>

struct ClawPosition {
	double arm;
    double claw;
};

// Claw positions:
// 0: intake
// 1: score
// 2: hold
std::vector<ClawPosition> claw_positions = {
    {0, 0}, // intake
    {-317, 213}, // score
    {-314, 5}, // hold
    {-210, 5} // game loader
};