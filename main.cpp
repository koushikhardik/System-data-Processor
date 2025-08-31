#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class LogEntry {
public:
  std::string timestamp;
  std::string sensorId;
  double value;
};

int main() {
  std::ifstream inputFile("data.txt");
  if (!inputFile.is_open()) {
    std::cerr << "Error: Could not open data.txt" << std::endl;
    return 1;
  }

  std::vector<LogEntry> logs;
  std::string line;
  double totalValue = 0.0;

  while (std::getline(inputFile, line)) {
    std::stringstream ss(line);
    LogEntry entry;
    std::getline(ss, entry.timestamp, ',');
    std::getline(ss, entry.sensorId, ',');
    ss >> entry.value;
    logs.push_back(entry);
    totalValue += entry.value;
  }

  inputFile.close();

  double average = logs.empty() ? 0.0 : totalValue / logs.size();

  std::cout << "--- System Data Report ---" << std::endl;
  std::cout << "Total readings processed: " << logs.size() << std::endl;
  std::cout << "Average sensor value: " << average << std::endl;
  std::cout << "------------------------" << std::endl;

  return 0;
}
