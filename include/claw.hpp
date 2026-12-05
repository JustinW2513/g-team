#pragma once

#include <vector>

struct ClawPosition {
	double arm;
    double claw;
};

std::vector<ClawPosition> claw_positions = {
    {0, 0}, // intake
    {-375, -28}, // score
    {-375, -282}, // hold
    {-259, 0} // game loader
};

ClawPosition intake_fold_position = {-200, -169}; // intake fold position
double intake_claw_extend_position = -120; // intake claw extend position