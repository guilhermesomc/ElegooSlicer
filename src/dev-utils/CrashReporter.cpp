#include "CrashReporter.h"
// Sentry/Crashpad are neither initialized nor linked by the LAN draft.
bool CrashReporter::init(const std::string&) { return false; }
void CrashReporter::close() {}
void CrashReporter::triggerTestCrash() {}
