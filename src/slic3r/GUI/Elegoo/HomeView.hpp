#pragma once
#include <wx/panel.h>
#include <wx/listbox.h>
#include <string>
#include <vector>
namespace Slic3r { namespace GUI {
class HomeView : public wxPanel {
public:
    HomeView(wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = "Home");
    ~HomeView() override = default;
    void sendRecentList(int images);
    void msw_rescale();
    void updateMode();
    void switchToPage(const wxString& pageName);
    void refreshUserInfo();
    void onRegionChanged();
    void onThemeChanged();
    bool Show(bool show = true) override;
    void initializeNavigationWebView();
private:
    wxListBox* m_recent = nullptr;
    std::vector<std::string> m_paths;
};
} }
