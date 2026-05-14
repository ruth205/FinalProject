#pragma once
#include "config.h"

typedef struct {
    void (*begin)();
    void (*log)(const char *msg);
} Logger;

#ifdef __cplusplus
extern "C" {
#endif

Logger *logger_get();

#ifdef __cplusplus
}
#endif
#pragma once
#include <string>

namespace firmware {
namespace logger {

void init();
void log_csv(const std::string &line);

} // namespace logger
} // namespace firmware
