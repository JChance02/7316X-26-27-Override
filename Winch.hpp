#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"
#include "subsystems.hpp"

/* Winch movement functions */

inline ez::PID winchPID{0.45, 0, 0, 0, "Winch"}; /*PID for Winch Movement*/


inline void set_winch(int input) { /*Function for Winch Movement*/
  L_winch.move(input);
  R_winch.move(input);
}

void winch_task() {
  pros::delay(2000);  // Set EZ-Template calibrate before this function starts running
  while (true) {
    set_winch(winchPID.compute((L_winch.get_position() + R_winch.get_position()) / 2));

    pros::delay(ez::util::DELAY_TIME);
  }
}
pros::Task Winch_Task(winch_task);  // Create the task, this will cause the function to start running

void winch_auto(double target){
    winchPID.target_set(target);
    ez::exit_output exit= ez::RUNNING;
    while(winchPID.exit_condition({L_winch, R_winch}, true)== ez::RUNNING){
        double output = winchPID.compute((L_winch.get_position()+R_winch.get_position())/2);
        set_winch(output);
    pros::delay(ez::util::DELAY_TIME);
    }
    set_winch(0);
}

void winch_wait() {
  while (winchPID.exit_condition({L_winch, R_winch}, true) == ez::RUNNING) {
    pros::delay(ez::util::DELAY_TIME);
  }
}