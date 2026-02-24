#include "subsystems/SerialService.h"
#include <iostream>
#include <wpi/json.h>

SerialService::SerialService(frc::SerialPort& port) : m_serialPort(port) {
  m_serialPort.SetTimeout(150_ms);
  m_serialPort.EnableTermination('\n');
}

std::string SerialService::ReadData() {
  char buffer[64];
  int count = m_serialPort.Read(buffer, sizeof(buffer) - 1);
  
  if (count > 0) {
    // Strip any non-ASCII bytes (keep only 0x20–0x7E, plus \n and \r)
    std::string result;
    result.reserve(count);
    for (int i = 0; i < count; i++) {
      unsigned char c = buffer[i];
      if (c == '\n' || c == '\r' || (c >= 0x20 && c <= 0x7E)) {
        result += c;
      }
    }
    return result;
  }
  return "";
}

void SerialService::SendData(const std::string& message) {
    // std::string clean = message.substr()
    const char* byteArray = message.c_str();
    // int len = byteArray->size();
    m_serialPort.Write(byteArray, message.size());
    m_serialPort.Flush();
    std::cout << message.c_str() << std::endl;
    std::cout << message.size() << std::endl;
    std::cout << message.find_first_of('{') << std::endl;
}

std::string SerialService::GetVariablesAsJson(double x, double y, double z) {
  wpi::json j;
  j["x"] = x;
  j["y"] = y;
  j["z"] = z;
  return j.dump();
}