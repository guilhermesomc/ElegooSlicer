#define NOMINMAX
#include "slic3r/GUI/Widgets/LanWebViewPolicy.hpp"
static_assert(sizeof(EventRegistrationToken) > 0);
bool compile_policy(ICoreWebView2* view) { return Slic3r::GUI::LanWebViewPolicy::install(view); }
