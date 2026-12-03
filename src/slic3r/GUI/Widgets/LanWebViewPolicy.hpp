#pragma once
#ifdef _WIN32
#include <Windows.h>
#include <WebView2.h>
#include <wrl.h>
#include <string>
#include <functional>
#include "slic3r/Utils/LocalNetworkPolicy.hpp"
namespace Slic3r { namespace GUI { namespace LanWebViewPolicy {
inline bool allowed(LPCWSTR uri)
{
    if (!uri) return false;
    const int size = WideCharToMultiByte(CP_UTF8, 0, uri, -1, nullptr, 0, nullptr, nullptr);
    if (size <= 0) return false;
    std::string utf8(static_cast<std::size_t>(size), '\0');
    WideCharToMultiByte(CP_UTF8, 0, uri, -1, &utf8[0], size, nullptr, nullptr);
    utf8.resize(static_cast<std::size_t>(size - 1));
    return LocalNetworkPolicy::is_local_web_url(utf8);
}
// Install before navigating away from about:blank. This covers frames, workers,
// HTTP subresources and WebSocket requests independently of the slicer's curl.
inline bool install(ICoreWebView2* view, std::function<void(bool)> on_ready = {})
{
    using Microsoft::WRL::ComPtr;
    using Microsoft::WRL::Callback;
    if (!view) return false;
    ComPtr<ICoreWebView2_2> view2;
    ComPtr<ICoreWebView2_22> view22;
    ComPtr<ICoreWebView2Environment> environment;
    if (FAILED(view->QueryInterface(IID_PPV_ARGS(view2.GetAddressOf()))) ||
        FAILED(view->QueryInterface(IID_PPV_ARGS(view22.GetAddressOf()))) ||
        FAILED(view2->get_Environment(environment.GetAddressOf()))) return false;
    EventRegistrationToken token{};
    const auto request_handler = Callback<ICoreWebView2WebResourceRequestedEventHandler>(
        [environment](ICoreWebView2*, ICoreWebView2WebResourceRequestedEventArgs* args) -> HRESULT {
            ComPtr<ICoreWebView2WebResourceRequest> request;
            LPWSTR uri = nullptr;
            bool permit = false;
            if (SUCCEEDED(args->get_Request(request.GetAddressOf())) &&
                SUCCEEDED(request->get_Uri(&uri))) permit = allowed(uri);
            CoTaskMemFree(uri);
            if (permit) return S_OK;
            ComPtr<ICoreWebView2WebResourceResponse> response;
            const HRESULT result = environment->CreateWebResourceResponse(nullptr, 403,
                L"Blocked by Local Slicer LAN", L"Content-Type: text/plain\r\nCache-Control: no-store",
                response.GetAddressOf());
            return FAILED(result) ? result : args->put_Response(response.Get());
        });
    if (FAILED(view->add_WebResourceRequested(request_handler.Get(), &token)) ||
        FAILED(view22->AddWebResourceRequestedFilterWithRequestSourceKinds(L"*",
            COREWEBVIEW2_WEB_RESOURCE_CONTEXT_ALL,
            COREWEBVIEW2_WEB_RESOURCE_REQUEST_SOURCE_KINDS_ALL))) return false;
    const auto navigation = Callback<ICoreWebView2NavigationStartingEventHandler>(
        [](ICoreWebView2*, ICoreWebView2NavigationStartingEventArgs* args) -> HRESULT {
            LPWSTR uri = nullptr;
            const bool permit = SUCCEEDED(args->get_Uri(&uri)) && allowed(uri);
            CoTaskMemFree(uri);
            return permit ? S_OK : args->put_Cancel(TRUE);
        });
    if (FAILED(view->add_NavigationStarting(navigation.Get(), &token))) return false;
    const auto new_window = Callback<ICoreWebView2NewWindowRequestedEventHandler>(
        [](ICoreWebView2*, ICoreWebView2NewWindowRequestedEventArgs* args) -> HRESULT {
            return args->put_Handled(TRUE);
        });
    if (FAILED(view->add_NewWindowRequested(new_window.Get(), &token))) return false;
    // LAN camera transport uses local WebSocket/HTTP. Disable cloud RTC and its
    // STUN/TURN path, which does not pass through HTTP resource interception.
    const auto completed = Callback<ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler>(
        [on_ready](HRESULT result, LPCWSTR) -> HRESULT {
            if (on_ready) on_ready(SUCCEEDED(result));
            return S_OK;
        });
    return SUCCEEDED(view->AddScriptToExecuteOnDocumentCreated(LR"JS(
        (() => {
            const local = value => {
                try {
                    const u = new URL(value, location.href);
                    if (!['http:', 'https:', 'ws:', 'wss:'].includes(u.protocol)) return false;
                    if (u.username || u.password) return false;
                    if (u.hostname === '[::1]') return true;
                    const parts = u.hostname.split('.');
                    if (parts.length !== 4 || parts.some(p => !/^\d{1,3}$/.test(p) || +p > 255)) return false;
                    const [a,b] = parts.map(Number);
                    return a === 10 || a === 127 || (a === 172 && b >= 16 && b <= 31) || (a === 192 && b === 168);
                } catch { return false; }
            };
            const Socket = window.WebSocket;
            if (Socket) Object.defineProperty(window, 'WebSocket', {
                value: class extends Socket {
                    constructor(url, ...args) {
                        if (!local(url)) throw new DOMException('Only LAN WebSocket destinations are allowed', 'SecurityError');
                        super(url, ...args);
                    }
                }, writable: false, configurable: false
            });
            for (const key of ['RTCPeerConnection', 'webkitRTCPeerConnection']) {
                const Base = window[key];
                if (typeof Base !== 'function') continue;
                const Disabled = class extends Base {
                    constructor() { throw new DOMException('Cloud RTC is disabled in Local Slicer LAN', 'SecurityError'); }
                };
                Object.defineProperty(window, key, {value: Disabled, writable: false, configurable: false});
            }
        })();
    )JS", completed.Get()));
}
} } }
#endif
