#include "../include/logger.h"
#include <iostream>

namespace firmware { namespace logger {

void init() {}

void log_csv(const std::string &line) {
    // On ESP32 this would write to Serial; for native tests print to stdout
    std::cout << line << std::endl;
}

}} // namespace
