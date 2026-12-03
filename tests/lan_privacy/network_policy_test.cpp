#include "LocalNetworkPolicy.hpp"
#include <iostream>
#include <string>
#include <vector>

int main()
{
    using namespace Slic3r::LocalNetworkPolicy;
    const std::vector<std::string> allowed = {
        "http://192.168.1.25", "https://192.168.0.1:443/path?x=1",
        "http://10.0.0.1/upload", "http://10.255.255.254:8080/",
        "http://172.16.0.1", "http://172.31.255.254",
        "http://127.0.0.1:18080/", "http://[::1]:18080/",
        "https://192.168.1.25/a%20b.gcode", "http://127.0.0.1:65535/"
    };
    const std::vector<std::string> blocked = {
        "https://api.elegoo.com", "https://nexprint.com", "https://sentry.io",
        "http://8.8.8.8", "http://172.15.255.255", "http://172.32.0.1",
        "http://192.169.0.1", "http://169.254.169.254/latest/meta-data/",
        "http://100.64.0.1", "http://0.0.0.0", "http://255.255.255.255",
        "http://192.168.1.2.evil.example", "http://192.168.1.2@evil.example",
        "http://evil.example@192.168.1.2", "http://2130706433/",
        "http://127.1/", "http://0x7f000001/", "http://0177.0.0.1/",
        "http://192.168.001.2/", "http://192.168.1.256/", "http://192.168.1/",
        "http://192.168.1.1./", "http://192.168.1.1:0/", "http://192.168.1.1:/",
        "http://192.168.1.1:65536/", "http://192.168.1.1:80:90/",
        "http://192.168.1.1:bad/", "http://192.168.1.1:999999999999999999/",
        "http://%31%32%37.0.0.1/", "http://192.168.1.1\\@evil.example/",
        "http://192.168.1.1/\r\nHost:evil.example", "http://192.168.1.1 /",
        "http://[::ffff:8.8.8.8]/", "http://[::1%25eth0]/", "http://[::1]evil/",
        "http://[::1]:/", "http://[::1", "http://::1/", "http://localhost/",
        "http://printer.local/", "file:///C:/test", "ftp://192.168.1.2/",
        "https://", "http:///192.168.1.2", "//192.168.1.1/", ""
    };
    int failures = 0;
    for (const auto& url : allowed) if (!is_local_http_url(url)) {
        std::cerr << "Rejected expected local URL: " << url << '\n'; ++failures;
    }
    for (const auto& url : blocked) if (is_local_http_url(url)) {
        std::cerr << "Allowed forbidden URL: " << url << '\n'; ++failures;
    }
    // Exhaust both boundaries of RFC1918's 172.16/12 allocation.
    for (unsigned second = 0; second < 256; ++second) {
        const auto host = "172." + std::to_string(second) + ".1.1";
        if (is_local_host(host) != (second >= 16 && second <= 31)) ++failures;
    }
    const std::vector<std::string> web_allowed = {
        "file:///C:/test/index.html", "file://C:/test/index.html?lang=pt",
        "about:blank", "memory:test", "data:text/html,hi", "blob:local",
        "ws://192.168.1.1:3030/websocket", "wss://127.0.0.1:8443/path"
    };
    const std::vector<std::string> web_blocked = {
        "file://server/share/index.html", "file:////server/share/index.html",
        "https://www.nexprint.com", "ws://matrix.elegoo.com:3030", "wss://8.8.8.8:443",
        "file:///C:\\server\\path", "file://localhost/share"
    };
    for (const auto& url : web_allowed) if (!is_local_web_url(url)) ++failures;
    for (const auto& url : web_blocked) if (is_local_web_url(url)) ++failures;
    if (normalize_local_web_url("C:/resources/web/index.html") != "file:///C:/resources/web/index.html") ++failures;
    if (normalize_local_web_url("https://example.com") != "https://example.com") ++failures;
    if (is_local_web_url(normalize_local_web_url("//server/share/index.html"))) ++failures;
    std::cout << "URL cases: " << allowed.size() + blocked.size()
              << "; web URL cases: " << web_allowed.size() + web_blocked.size()
              << "; Windows path cases: 3; IPv4 boundary cases: 256; failures: " << failures << '\n';
    return failures ? 1 : 0;
}
