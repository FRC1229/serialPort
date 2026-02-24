#pragma once

#include <optional>
#include <frc/TimedRobot.h>
#include <frc2/command/CommandPtr.h>
#include "frc/SerialPort.h"
#include <subsystems/SerialService.h>
#include "RobotContainer.h"

class Robot : public frc::TimedRobot {
 public:
  Robot();
  void RobotPeriodic() override;
  void DisabledInit() override;
  void DisabledPeriodic() override;
  void AutonomousInit() override;
  void AutonomousPeriodic() override;
  void TeleopInit() override;
  void TeleopPeriodic() override;
  void TestPeriodic() override;
  void SimulationInit() override;
  void SimulationPeriodic() override;

  int ctr = 0;

 private:
  std::optional<frc2::CommandPtr> m_autonomousCommand;
  frc::SerialPort m_serial;      // constructed first (order matters!)
  SerialService m_serialService; // constructed second, receives m_serial
  RobotContainer m_container;
};