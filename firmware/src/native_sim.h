#pragma once

namespace native_sim {

// Run the native simulator for `seconds` seconds, blocking the caller.
// `verbosity` controls log output:
// 0 = silent, 1 = periodic CSV logs, >1 = verbose internal activity.
void run_for_seconds(int seconds, int verbosity = 1);

} // namespace native_sim
