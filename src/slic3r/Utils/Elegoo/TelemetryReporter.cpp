#include "TelemetryReporter.hpp"
// Compatibility interface only. This build collects and persists no events.
namespace Slic3r {
void TelemetryReporter::init() {}
void TelemetryReporter::stop() {}
void TelemetryReporter::updateGraphicsContext() {}
void TelemetryReporter::reportEvent(const std::string&, const nlohmann::json&,
                                    const std::string&) {}
} // namespace Slic3r
