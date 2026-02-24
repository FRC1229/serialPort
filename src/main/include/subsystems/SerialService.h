#pragma once

#include <frc/SerialPort.h>
#include <string>

class SerialService {
 public:
  // Takes the already-configured SerialPort from Robot
  explicit SerialService(frc::SerialPort& port);

  std::string ReadData();
  void SendData(const std::string& message);  // fixed: pass by const ref
  std::string GetVariablesAsJson(double x, double y, double z);

 private:
  frc::SerialPort& m_serialPort;  // reference, not owner
};