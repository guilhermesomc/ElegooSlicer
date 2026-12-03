#include "ElegooNetworkHelper.hpp"
#include "slic3r/Utils/Elegoo/ElegooUtils.hpp"
#include "libslic3r_version.h"
#include "slic3r/GUI/GUI_App.hpp"
#include <boost/log/trivial.hpp>

namespace Slic3r {

namespace {

std::string getTestEnvUrl(const nlohmann::json& testEnvJson, const char* key, const std::string& fallback)
{
    if (!testEnvJson.is_object()) {
        return fallback;
    }
    auto it = testEnvJson.find(key);
    if (it == testEnvJson.end() || !it->is_string()) {
        return fallback;
    }
    const std::string value = it->get<std::string>();
    return value.empty() ? fallback : value;
}

std::string buildUrl(const std::string& base,
                     const std::string& language,
                     const std::string& region,
                     const std::string& deviceId)
{
    std::string parameters;
    if(!language.empty()) {
        parameters += "language=" + language;
    }
    if(!region.empty()) {
        if(!parameters.empty()) {
            parameters += "&";
        }
        parameters += "region=" + region;
    }
    std::string theme = GUI::wxGetApp().dark_mode() ? "dark" : "light";
    if(!theme.empty()) {
        if(!parameters.empty()) {
            parameters += "&";
        }
        parameters += "theme=" + theme;
    }
    if(!deviceId.empty()) {
        if(!parameters.empty()) {
            parameters += "&";
        }
        parameters += "deviceId=" + deviceId;
    }

    return base + (parameters.empty() ? "" : "?" + parameters);
}

} // namespace

std::string ElegooNetworkHelper::getOnlineModelsUrl()
{
    return {};
}

std::string ElegooNetworkHelper::getLoginUrl() {
    return {};
}

std::string ElegooNetworkHelper::getProfileUpdateUrl() {
    return {};
}

std::string ElegooNetworkHelper::getAppUpdateUrl() {
    return {};
}

std::string ElegooNetworkHelper::getPluginUpdateUrl() {
    return {};
}

std::string ElegooNetworkHelper::getIotUrl() {
    return {};
}

std::string ElegooNetworkHelper::getTelemetryUrl()
{
    return {};
}

std::string ElegooNetworkHelper::getUserAgent() {
    std::string userAgent = "";
    std::string theme = GUI::wxGetApp().dark_mode() ? "dark" : "light";
    std::string version = std::string(SLIC3R_VERSION);
    
    #ifdef __WIN32__
        userAgent = "ElegooSlicer/" + version + " (" + theme + ") Mozilla/5.0 (Windows NT 10.0; Win64; x64)";
    #elif defined(__WXMAC__)
        userAgent = "ElegooSlicer/" + version + " (" + theme + ") Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7)";
    #elif defined(__linux__)
        userAgent = "ElegooSlicer/" + version + " (" + theme + ") Mozilla/5.0 (X11; Linux x86_64)";
    #else
        userAgent = "ElegooSlicer/" + version + " (" + theme + ") Mozilla/5.0 (compatible; ElegooSlicer)";
    #endif 
    BOOST_LOG_TRIVIAL(info) << __FUNCTION__ << ": " << userAgent;
    return userAgent;
}

} // namespace Slic3r
