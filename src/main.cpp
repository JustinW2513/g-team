#include "main.h"
#include "config.hpp"
#include "pros/misc.h"
#include "claw.hpp"

void initialize() {
	pros::lcd::initialize();
	chassis.calibrate();
	chassis.setPose(0, 0, 0);

	cascade.set_brake_mode(pros::v5::MotorBrake::hold);
	cascade.tare_position();

	arm.set_brake_mode(pros::v5::MotorBrake::coast);
	arm.tare_position();
	claw.set_brake_mode(pros::v5::MotorBrake::coast);
	claw.tare_position();
	
	pros::Task screenTask([&]() {
		while (true) {
			// // print robot location to the brain screen
			pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
			pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
			pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
			pros::lcd::print(5, "Theta imu: %f", imu.get_heading()); // heading
			pros::lcd::print(3, "left: %f", vertical1.getDistanceTraveled());
			pros::lcd::print(4, "right: %f", vertical2.getDistanceTraveled());
			// // log position telemetry
			// lemlib::telemetrySink()->info("Chassis poåse: {}", chassis.getPose());
			// pros::lcd::print(0, "Arm pos: %f", arm.get_position());
			// pros::lcd::print(1, "Claw pos: %f", claw.get_position());

			// delay to save resources
			pros::delay(50);
		}
	});
}

void disabled() {}

void competition_initialize() {}

void autonomous() {
	chassis.setPose(0, 0, 0);
	// for (int i = 0; i < 2; i++) {
	// 	chassis.tank(-127, -127);
	// 	pros::delay(250);
	// 	chassis.tank(127, 127);
	// 	pros::delay(500);
	// 	chassis.tank(-50, -50);
	// 	pros::delay(150);
	// 	chassis.tank(0, 0);
	// 	pros::delay(750);
	// }
	chassis.tank(-50, -50);
	pros::delay(500);
	chassis.tank(0, 0);
	chassis.turnToPoint(30, -10, 5000, {.forwards = false}, true);
	pros::delay(1000);
	chassis.cancelAllMotions();
	chassis.moveToPoint(30, -10, 5000, {.forwards = false}, true);
}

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
		} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1) && cascade.get_position() > 0) {
			cascade.move(-50);
		} else {
			cascade.brake();
		}

		if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)) {
			toggleLock.toggle();
		}

		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)) {
			claw_position = 0; // move the arm to intake position
		}
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_A)) {
			claw_position = 3; // move the arm to match load position
		}
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_RIGHT)) {
			claw_position = 2; // move the arm to hold position
		}
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_Y)) {
			claw_position = 1; // move the arm to score position
		}

		
		ClawPosition pos = claw_positions[claw_position];
		if (claw_position == 0) {
			// Intake is special because it can get stuck
			if (arm.get_position() < intake_fold_position.arm && std::abs(claw.get_position() - intake_fold_position.claw) > 10) {
				claw.move_absolute(intake_fold_position.claw, 100);
				arm.move_absolute(intake_fold_position.arm, 100);
			} else {
				arm.move_absolute(pos.arm, 100);
				if (arm.get_position() > intake_claw_extend_position) {
					claw.move_absolute(pos.claw, 100);
				}
			}
		} else if (claw_position == 2) {
			// Hold is very special because it's special iykyk
			claw.move_absolute(pos.claw, 100);
			if (std::abs(claw.get_position() - pos.claw) < 10) {
				arm.move_absolute(pos.arm, 100);
			}
		} else {
			claw.move_absolute(pos.claw, 100);
			arm.move_absolute(pos.arm, 100);
		}
		
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
			intake.move(127);
		} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
			intake.move(-127);
		} else {
			intake.move(0);
		}


		pros::delay(20); // Run for 20 ms then update
	}
}