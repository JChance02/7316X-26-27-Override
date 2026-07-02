#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"
#include "subsystems.hpp"



/* Winch movement functions */

inline ez::PID liftPID{0.45, 0, 0, 0, "Lift"}; /*PID for Lift Movement*/


inline void set_lift(int input) { /*Function for Lift Movement*/
   Lift.move(input);
}

void lift_task() {
  pros::delay(2000);  // Set EZ-Template calibrate before this function starts running
  while (true) {
    set_lift(LiftPID.compute((Lift.get_position() )));

    pros::delay(ez::util::DELAY_TIME);
  }
}
pros::Task Lift_Task(lift_task);  // Create the task, this will cause the function to start running

void lift_auto(double target){
    LiftPID.target_set(target);
    ez::exit_output exit= ez::RUNNING;
    while(LiftPID.exit_condition({Lift}, true)== ez::RUNNING){
        double output = LiftPID.compute((Lift.get_position()));
        set_lift(output);
    pros::delay(ez::util::DELAY_TIME);
    }
    set_lift(0);
}

void lift_wait() {
  while (LiftPID.exit_condition({Lift}, true) == ez::RUNNING) {
    pros::delay(ez::util::DELAY_TIME);
  }
}