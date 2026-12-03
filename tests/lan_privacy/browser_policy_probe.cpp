#define NOMINMAX
#include <Windows.h>
#include <WebView2.h>
#include <WebView2EnvironmentOptions.h>
#include <wrl.h>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include "slic3r/GUI/Widgets/LanWebViewPolicy.hpp"
using Microsoft::WRL::Callback;
using Microsoft::WRL::ComPtr;
ComPtr<ICoreWebView2Controller> controller;
ComPtr<ICoreWebView2> browser;
int result_code = 1;
unsigned local_requests = 0, public_requests = 0;
std::wstring fixture_url;
LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam)
{
    if (message == WM_TIMER) { std::cerr << "WebView probe timeout\n"; PostQuitMessage(1); return 0; }
    return DefWindowProc(hwnd, message, wparam, lparam);
}
const wchar_t* fixture = LR"HTML(<!doctype html><script>
(async () => {
    try {
        let sockets = false, rtc = false, remote = false, localSocket = false;
        try { new WebSocket('ws://203.0.113.10/probe'); } catch(e) { sockets = e.name === 'SecurityError'; }
        try { new RTCPeerConnection(); } catch(e) { rtc = e.name === 'SecurityError'; }
        try { const socket = new WebSocket('ws://127.0.0.1:18080/probe'); localSocket = true; socket.close(); } catch(e) {}
        try { const r = await fetch('https://203.0.113.10/probe'); remote = r.status === 403; } catch(e) { remote = true; }
        const body = await (await fetch('http://127.0.0.1:18080/probe')).text();
        chrome.webview.postMessage(sockets && rtc && remote && localSocket && body === 'LOCAL_OK' ? 'PASS' : 'FAIL: policy mismatch');
    } catch(e) { chrome.webview.postMessage('FAIL: ' + e.message); }
})();</script>)HTML";
int wmain(int argc, wchar_t** argv)
{
    if (argc != 2) return 2;
    const std::wstring profile = argv[1];
    std::filesystem::create_directories(profile);
    const auto fixture_path = std::filesystem::absolute(std::filesystem::path(profile)/"probe-fixture.html");
    std::ofstream fixture_file(fixture_path, std::ios::binary);
    for (const wchar_t c : std::wstring(fixture)) fixture_file.put(static_cast<char>(c));
    fixture_file.close();
    fixture_url = L"file:///" + fixture_path.generic_wstring();
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 3;
    WNDCLASSW cls{}; cls.lpfnWndProc = WindowProc;
    cls.hInstance = GetModuleHandle(nullptr); cls.lpszClassName = L"LocalSlicerPrivacyProbe";
    RegisterClassW(&cls);
    HWND window = CreateWindowW(cls.lpszClassName,L"Local network policy probe",WS_OVERLAPPEDWINDOW,
        0,0,640,480,nullptr,nullptr,cls.hInstance,nullptr);
    SetTimer(window, 1, 60000, nullptr);
    auto options = Microsoft::WRL::Make<CoreWebView2EnvironmentOptions>();
    options->put_AdditionalBrowserArguments(L"--disable-background-networking --disable-component-update --no-proxy-server");
    const auto created = Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
        [window](HRESULT error, ICoreWebView2Environment* environment) -> HRESULT {
            if (FAILED(error) || !environment) { PostQuitMessage(4); return S_OK; }
            return environment->CreateCoreWebView2Controller(window,
                Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
                    [env = ComPtr<ICoreWebView2Environment>(environment)](HRESULT failure, ICoreWebView2Controller* value) -> HRESULT {
                        if (FAILED(failure) || !value) { PostQuitMessage(5); return S_OK; }
                        controller = value; controller->get_CoreWebView2(browser.GetAddressOf());
                        RECT rectangle{0,0,640,480}; controller->put_Bounds(rectangle);
                        EventRegistrationToken token{};
                        // Synthesize the allowed response. This tests browser interception
                        // without depending on host firewall, proxy or loopback permissions.
                        browser->add_WebResourceRequested(Callback<ICoreWebView2WebResourceRequestedEventHandler>(
                            [env](ICoreWebView2*, ICoreWebView2WebResourceRequestedEventArgs* args) -> HRESULT {
                                ComPtr<ICoreWebView2WebResourceRequest> request; LPWSTR uri = nullptr;
                                args->get_Request(request.GetAddressOf()); request->get_Uri(&uri);
                                const std::wstring url(uri); CoTaskMemFree(uri);
                                if (url == L"https://203.0.113.10/probe") ++public_requests;
                                if (url != L"http://127.0.0.1:18080/probe") return S_OK;
                                ++local_requests;
                                ComPtr<IStream> stream; CreateStreamOnHGlobal(nullptr, TRUE, stream.GetAddressOf());
                                const char body[] = "LOCAL_OK"; ULONG written = 0;
                                stream->Write(body, sizeof(body)-1, &written);
                                LARGE_INTEGER zero{}; stream->Seek(zero, STREAM_SEEK_SET, nullptr);
                                ComPtr<ICoreWebView2WebResourceResponse> response;
                                env->CreateWebResourceResponse(stream.Get(),200,L"OK",
                                    L"Content-Type: text/plain\r\nAccess-Control-Allow-Origin: *\r\nAccess-Control-Allow-Private-Network: true",response.GetAddressOf());
                                return args->put_Response(response.Get());
                            }).Get(), &token);
                        browser->add_WebMessageReceived(Callback<ICoreWebView2WebMessageReceivedEventHandler>(
                            [](ICoreWebView2*, ICoreWebView2WebMessageReceivedEventArgs* args) -> HRESULT {
                                LPWSTR message = nullptr;
                                if (SUCCEEDED(args->TryGetWebMessageAsString(&message))) {
                                    result_code = std::wstring(message) == L"PASS" && local_requests == 1 && public_requests == 1 ? 0 : 6;
                                    std::wcout << L"WebView privacy probe: " << message << L"; local=" << local_requests << L"; blocked=" << public_requests << L"\n";
                                    CoTaskMemFree(message); PostQuitMessage(result_code);
                                }
                                return S_OK;
                            }).Get(), &token);
                        const bool accepted = Slic3r::GUI::LanWebViewPolicy::install(browser.Get(),[](bool ready) {
                            if (!ready) { PostQuitMessage(7); return; }
                            browser->Navigate(fixture_url.c_str());
                        });
                        if (!accepted) PostQuitMessage(8);
                        return S_OK;
                    }).Get());
        });
    const HRESULT start = CreateCoreWebView2EnvironmentWithOptions(nullptr, profile.c_str(), options.Get(), created.Get());
    if (FAILED(start)) return 9;
    MSG message{};
    while (GetMessage(&message, nullptr, 0, 0) > 0) { TranslateMessage(&message); DispatchMessage(&message); }
    if (message.wParam != 0 && result_code != 0) result_code = static_cast<int>(message.wParam);
    if (controller) controller->Close();
    browser.Reset(); controller.Reset(); DestroyWindow(window); CoUninitialize();
    return result_code;
}
