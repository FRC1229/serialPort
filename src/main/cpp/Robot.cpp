// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#include "Robot.h"
#include <iostream>
#include <frc2/command/CommandScheduler.h>
#include <wpi/string.h>
#include <string>
#include <frc/SerialPort.h>
#include <fmt/format.h>
#include <frc/DriverStation.h>
#include <frc/Timer.h>
#include "subsystems/SerialService.h"
#include <vector>


Robot::Robot()
    : m_serial(
          9600,
          frc::SerialPort::kMXP,
          8,
          frc::SerialPort::kParity_None,
          frc::SerialPort::kStopBits_One),
          m_serialService(m_serial)  // ← pass the real port in
{}
/**
 * This function is called every 20 ms, no matter the mode. Use
 * this for items like diagnostics that you want to run during disabled,
 * autonomous, teleoperated and test.
 *
 * <p> This runs after the mode specific periodic functions, but before
 * LiveWindow and SmartDashboard integrated updating.
 */
void Robot::RobotPeriodic() {
  frc2::CommandScheduler::GetInstance().Run();
  
  ctr++;

  if (ctr >= 10) {

    double x = 10.5, y = 20.0, z = -5.2;
    std::string jstr = "\n" + m_serialService.GetVariablesAsJson(x, y, z) + "\n";
    // std::vector<uint8_t> byteArray(jstr.begin(), jstr.end());
    m_serialService.SendData(jstr);
  }


  // Creates a string to hold current robot state information, including
  // alliance, enabled state, operation mode, and match time. The message
  // is sent in format "AEM###" where A is the alliance color, (R)ed or
  // (B)lue, E is the enabled state, (E)nabled or (D)isabled, M is the
  // operation mode, (A)utonomous or (T)eleop, and ### is the zero-padded
  // time remaining in the match.
  //
  // For example, "RET043" would indicate that the robot is on the red
  // alliance, enabled in teleop mode, with 43 seconds left in the match.

  // std::string allianceString = "U";
  // auto alliance = frc::DriverStation::GetAlliance();
  // if (alliance.has_value()) {
  //   allianceString = alliance == frc::DriverStation::Alliance::kRed ? "R" : "B";
  // }

  // auto string =
  //     fmt::format("{}{}{}{:03}", allianceString,
  //                 frc::DriverStation::IsEnabled() ? "E" : "D",
  //                 frc::DriverStation::IsAutonomous() ? "A" : "T",
  //                 static_cast<int>(frc::Timer::GetMatchTime().value()));

  // arduino.WriteBulk(reinterpret_cast<uint8_t*>(string.data()), string.size());

 

}


/**
 * This function is called once each time the robot enters Disabled mode. You
 * can use it to reset any subsystem information you want to clear when the
 * robot is disabled.
 */
void Robot::DisabledInit() {}

void Robot::DisabledPeriodic() {}

/**
 * This autonomous runs the autonomous command selected by your {@link
 * RobotContainer} class.
 */
void Robot::AutonomousInit() {
  // m_autonomousCommand = m_container.GetAutonomousCommand();

  // if (m_autonomousCommand) {
  //   frc2::CommandScheduler::GetInstance().Schedule(m_autonomousCommand.value());
  // }
}

void Robot::AutonomousPeriodic() {}

void Robot::TeleopInit() {
  // This makes sure that the autonomous stops running when
  // teleop starts running. If you want the autonomous to
  // continue until interrupted by another command, remove
  // // this line or comment it out.
  // if (m_autonomousCommand) {
  //   m_autonomousCommand->Cancel();
  // }
}

/**
 * This function is called periodically during operator control.
 */
void Robot::TeleopPeriodic() { 



}

/**
 * This function is called periodically during test mode.
 */
void Robot::TestPeriodic() {}

/**
 * This function is called once when the robot is first started up.
 */
void Robot::SimulationInit() {}

/**
 * This function is called periodically whilst in simulation.
 */
void Robot::SimulationPeriodic() {}

#ifndef RUNNING_FRC_TESTS
int main() {
  return frc::StartRobot<Robot>();
}
#endif
