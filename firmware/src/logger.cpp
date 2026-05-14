#include "logger.h"
#include <stdio.h>
#include <string.h>

static void logger_begin() { printf("Logger: init (stub)\n"); }
static void logger_log(const char *msg) { printf("LOG: %s\n", msg ? msg : ""); }

static Logger lg = {logger_begin, logger_log};

Logger *logger_get() { return &lg; }
#include "../include/logger.h"
#include <iostream>

namespace firmware { namespace logger {

void init() {}

void log_csv(const std::string &line) {
    // On ESP32 this would write to Serial; for native tests print to stdout
    std::cout << line << std::endl;
}

}} // namespace
