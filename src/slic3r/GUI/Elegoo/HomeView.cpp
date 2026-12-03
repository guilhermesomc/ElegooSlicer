#include "HomeView.hpp"
#include "slic3r/GUI/GUI_App.hpp"
#include "libslic3r/AppConfig.hpp"
#include <wx/button.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
namespace Slic3r { namespace GUI {
HomeView::HomeView(wxWindow* parent, wxWindowID id, const wxString&)
    : wxPanel(parent, id)
{
    auto* layout = new wxBoxSizer(wxVERTICAL);
    auto* heading = new wxStaticText(this, wxID_ANY, "Local Slicer LAN");
    heading->SetFont(GetFont().Larger().Larger().Bold());
    layout->Add(heading, 0, wxLEFT | wxRIGHT | wxTOP, FromDIP(28));
    layout->Add(new wxStaticText(this, wxID_ANY,
        "Prepare models, edit printer and filament settings, and print over your local network."),
        0, wxALL, FromDIP(28));
    auto* buttons = new wxBoxSizer(wxHORIZONTAL);
    auto* create = new wxButton(this, wxID_ANY, "New project");
    auto* open = new wxButton(this, wxID_ANY, "Open project or model");
    buttons->Add(create, 0, wxRIGHT, FromDIP(12));
    buttons->Add(open, 0);
    layout->Add(buttons, 0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(28));
    create->Bind(wxEVT_BUTTON, [](wxCommandEvent&) {
        wxGetApp().CallAfter([] { wxGetApp().request_open_project("<new>"); });
    });
    open->Bind(wxEVT_BUTTON, [](wxCommandEvent&) {
        wxGetApp().CallAfter([] { wxGetApp().request_open_project({}); });
    });
    layout->Add(new wxStaticText(this, wxID_ANY, "Recent projects"),
                0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(28));
    m_recent = new wxListBox(this, wxID_ANY);
    layout->Add(m_recent, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(28));
    m_recent->Bind(wxEVT_LISTBOX_DCLICK, [this](wxCommandEvent&) {
        const int index = m_recent->GetSelection();
        if (index != wxNOT_FOUND && static_cast<std::size_t>(index) < m_paths.size()) {
            const auto path = m_paths[static_cast<std::size_t>(index)];
            wxGetApp().CallAfter([path] { wxGetApp().request_open_project(path); });
        }
    });
    SetSizer(layout);
    sendRecentList(0);
}
void HomeView::sendRecentList(int)
{
    if (!m_recent) return;
    m_paths.clear();
    m_recent->Clear();
    if (wxGetApp().app_config) m_paths = wxGetApp().app_config->get_recent_projects();
    for (const auto& path : m_paths) m_recent->Append(wxString::FromUTF8(path.c_str()));
}
void HomeView::msw_rescale() { Layout(); }
void HomeView::updateMode() { sendRecentList(0); }
void HomeView::switchToPage(const wxString&) { sendRecentList(0); }
void HomeView::refreshUserInfo() {}
void HomeView::onRegionChanged() {}
void HomeView::onThemeChanged() { Refresh(); }
void HomeView::initializeNavigationWebView() { sendRecentList(0); }
bool HomeView::Show(bool show)
{
    if (show) sendRecentList(0);
    return wxPanel::Show(show);
}
} }
