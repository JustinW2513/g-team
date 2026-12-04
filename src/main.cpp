#include "main.h"
#include "config.hpp"
#include "pros/misc.h"
#include "claw.hpp"

void initialize() {
	pros::lcd::initialize();
	chassis.calibrate();

	cascade.set_brake_mode(pros::v5::MotorBrake::hold);

	arm.set_brake_mode(pros::v5::MotorBrake::coast);
	arm.tare_position();
	claw.set_brake_mode(pros::v5::MotorBrake::coast);
	claw.tare_position();
	
	pros::Task screenTask([&]() {
		while (true) {
			// // print robot location to the brain screen
			// pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
			// pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
			// pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
			// // log position telemetry
			// lemlib::telemetrySink()->info("Chassis pose: {}", chassis.getPose());
			pros::lcd::print(0, "Arm pos: %f", arm.get_position());
			pros::lcd::print(1, "Claw pos: %f", claw.get_position());
			// delay to save resources
			pros::delay(50);
		}
	});
}

void disabled() {}

void competition_initialize() {}

void autonomous() {}

// button mapping (12 available buttons on the controller):
// R2: intake (puts the claw in the intake position)
// L2: outtake
// R1: raise cascade
// L1: lower cascade
// 3x? claw positions (intake, score, hold)
// ?: toggle lock
// ?: side toggle
// ?: goal align (hold to align with the nearest goal)
// ?: score
// ?: ?


void opcontrol() {
	int claw_position = 0;
	
	while (true) {

		// drivetrain
		int left = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y); // Y axis of the left joystick
        int right = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y); // Y axis of the right joystick
		chassis.tank(left, right); // tank drive

		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
			cascade.move(127);
		} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
			cascade.move(-50);
		} else {
			cascade.brake();
		}

		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
			claw_position = 0; // move the arm to intake position
		}
		
		ClawPosition pos = claw_positions[claw_position];
		claw.move_absolute(pos.claw, 100);
		arm.move_absolute(pos.arm, 100);

		if (std::abs(arm.get_position() - pos.arm) < 10 && std::abs(claw.get_position() - pos.claw) < 10) {
			// The arm is in position
			if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
				intake.move(127);
			} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
				intake.move(-127);
			} else {
				intake.move(0);
			}
		}

		pros::delay(20); // Run for 20 ms then update
	}
}