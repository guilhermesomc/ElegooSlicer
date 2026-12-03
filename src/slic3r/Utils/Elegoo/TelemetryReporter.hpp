#pragma once
#include <string>
#include <nlohmann/json.hpp>
#include "slic3r/Utils/Singleton.hpp"
namespace Slic3r {
class TelemetryReporter : public Singleton<TelemetryReporter> {
    friend class Singleton<TelemetryReporter>;
public:
    TelemetryReporter(const TelemetryReporter&) = delete;
    TelemetryReporter& operator=(const TelemetryReporter&) = delete;
    void init();
    void stop();
    void updateGraphicsContext();
    void reportEvent(const std::string&, const nlohmann::json& = nlohmann::json(),
                     const std::string& = "");
private:
    TelemetryReporter() = default;
    ~TelemetryReporter() = default;
};
} // namespace Slic3r
