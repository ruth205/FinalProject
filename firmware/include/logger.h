#pragma once
#include <string>

namespace firmware {
namespace logger {

void init();
void log_csv(const std::string &line);

} // namespace logger
} // namespace firmware
