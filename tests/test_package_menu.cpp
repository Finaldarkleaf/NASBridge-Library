// SPDX-License-Identifier: GPL-3.0-or-later
// Host UI adapter; methods under test are extracted unchanged from library.cpp.
#include "../app/screens/package_menu.hpp"
#include <cassert>
#include <cstdio>
#include <set>
using namespace hui::concepts;
struct Color { static int rgb(unsigned, float) { return 0; } };
struct Rect { float x, y, w, h; };
namespace gfx { struct DrawList { void rounded_rect(Rect, int, int) {} }; }
namespace ui {
struct Theme { int primary=0, text_muted=0; };
struct Look { float focus=0; };
enum class ButtonKind { primary, secondary };
struct Painter {
    inline static std::vector<std::string> text;
    Painter(gfx::DrawList &, int, const Theme &, unsigned) {}
    void heading(const std::string &s, float, float, int) { text.push_back(s); }
    void body(const std::string &s, float, float, int, int) { text.push_back(s); }
    void button(Rect r, const std::string &s, int, Look) { assert(r.y+r.h<860); text.push_back(s); }
    void button(Rect r, const std::string &s, ButtonKind, Look l) { button(r,s,0,l); }
};
inline std::string fit_label(Painter &,const std::string &s,int,int) { return s; }
}
namespace audio { enum class Cue { back, focus }; }
namespace app { struct Feedback { void play(audio::Cue) {} }; }
enum class Direction { none, up, down, left, right };
enum class Action { back, confirm };
struct InputFrame {
    Direction nav=Direction::none; bool confirm=false, back=false;
    bool is_pressed(Action a) const { return a==Action::back ? back : confirm; }
};
struct Source {
    std::string entry, category, title_id, content_id, version;
    std::uint64_t size=100; bool size_known=true;
};
struct Game { Source source; std::string parent_entry, title, version; double size_gb=1; };
enum class DlcState { installed, missing, unknown };
inline const char *dlc_state_label(DlcState) { return "Unknown"; }
struct Snapshot { bool checking=false; DlcState state(const std::string &) const { return DlcState::unknown; } };
struct Watcher { void watch(std::vector<std::string>) {} void refresh() {} Snapshot latest() const { return {}; } };
struct Queue { int find(const std::string &) const { return -1; } };
class Menu {
public:
    struct Context { int fonts=0; } context_;
    std::vector<Game> games_;
    std::vector<std::string> package_rows_;
    std::vector<bool> package_selected_;
    std::vector<std::vector<std::string>> package_copies_;
    bool package_view_dlc_=true, packages_open_=false;
    int package_copy_location_=0, package_focus_=0, page_game_=0, queued_mode=-1;
    std::string package_message_;
    bool package_preview_open_=false;
    int package_preview_scroll_=0;
    int package_preview_focus_=0, package_preview_mode_=0, package_preview_unknown_=0;
    std::vector<int> package_preview_indices_;
    std::uint64_t package_preview_bytes_=0;
    Watcher dlc_status_; Snapshot dlc_snapshot_; Queue queue_;
    int index_of(const std::string &entry) const {
        for (std::size_t i=0;i<games_.size();++i) if(games_[i].source.entry==entry) return static_cast<int>(i);
        return -1;
    }
    ui::Theme acrylic() const { return {}; }
    std::string gigabytes(double n) const { return std::to_string(n); }
    void queue_packages(int n, bool = false) { queued_mode=n; }
    #include "package_menu_implementation.inc"
};
int main() {
    Menu m;
    const std::string cid="EP0000-PPSA01234_00-DLC1000000000000";
    m.games_={{{"base","gd","PPSA01234",cid,"1"},"","Avatar","1",1},
      {{"a","ac","PPSA01234",cid,"1"},"base","Avatar - Pack (add-on)","1",1},
      {{"b","ac","PPSA01234",cid,"1"},"base","Avatar - Pack (add-on)","1",1},
      {{"u","gp","PPSA01234",cid,"2"},"base","Avatar (update)","2",1},
      {{"v","gp","PPSA01234",cid,"3"},"base","Avatar (update)","3",1}};
    app::Feedback feedback;
    m.open_packages(m.games_[0]);
    assert(m.package_rows_.size()==3);
    assert(m.package_selected_==std::vector<bool>({false,false,false}));
    assert(m.package_copies_.back().size()==2);
    m.package_focus_=5; m.update_packages({Direction::none,true,false},feedback);
    assert(m.package_selected_[2] && !m.package_selected_[0]);
    m.update_packages({Direction::right,false,false},feedback);
    assert(!m.package_view_dlc_ && m.package_selected_[2]);
    m.package_focus_=7; m.update_packages({Direction::none,true,false},feedback);
    m.package_focus_=8; m.update_packages({Direction::none,true,false},feedback);
    assert(!m.package_selected_[0] && m.package_selected_[1] && m.package_selected_[2]);
    gfx::DrawList draw; m.draw_packages(draw,0);
    bool summary=false;
    for(const auto &line:ui::Painter::text) if(line.find("Selected: 2 packages")!=std::string::npos) summary=true;
    assert(summary);
    m.package_focus_=6; m.update_packages({Direction::none,true,false},feedback);
    assert(m.package_selected_==std::vector<bool>({false,false,false}));
    m.update_packages({Direction::right,false,false},feedback);
    m.package_focus_=7; m.update_packages({Direction::right,false,false},feedback);
    assert(m.package_copy_location_==1);
    ui::Painter::text.clear(); m.draw_packages(draw,0);
    bool location=false;
    for(const auto &line:ui::Painter::text) if(line.find("Location 2/2: b")!=std::string::npos) location=true;
    assert(location);
    m.package_focus_=2; m.update_packages({Direction::none,true,false},feedback); assert(m.queued_mode==2);
    m.package_preview_open_=true; m.package_preview_indices_={1,2}; m.package_preview_bytes_=200;
    ui::Painter::text.clear(); m.draw_packages(draw,0);
    assert(ui::Painter::text.front()=="Review installation");
    bool detail=false;
    for(const auto &line:ui::Painter::text) if(line.find("DLC: Pack")!=std::string::npos) detail=true;
    assert(detail);
    m.package_preview_indices_={1}; ui::Painter::text.clear(); m.draw_packages(draw,0);
    bool singular=false;
    for(const auto &line:ui::Painter::text) if(line.find("1 package - ")!=std::string::npos) singular=true;
    assert(singular);
    m.package_preview_indices_={1,2,3,4,1,2,3};
    m.update_packages({Direction::right,false,false},feedback);
    assert(m.package_preview_scroll_==2);
    ui::Painter::text.clear(); m.draw_packages(draw,0);
    m.update_packages({Direction::left,false,false},feedback);
    assert(m.package_preview_scroll_==0);
    m.queued_mode=-1; m.update_packages({Direction::none,true,false},feedback);
    assert(!m.package_preview_open_ && m.queued_mode==-1); // default Cancel
    m.package_preview_open_=true; m.package_preview_mode_=1;
    m.update_packages({Direction::down,false,false},feedback);
    m.update_packages({Direction::none,true,false},feedback);
    assert(m.queued_mode==1 && !m.package_preview_open_);
    m.package_preview_open_=true;
    m.update_packages({Direction::none,false,true},feedback);
    assert(!m.package_preview_open_ && m.packages_open_);
    m.dlc_snapshot_.checking=true; ui::Painter::text.clear(); m.draw_packages(draw,0);
    bool checking=false;
    for(const auto &line:ui::Painter::text) {
        if(line.find("[Checking...]")!=std::string::npos) checking=true;
        assert(line.find("[Unknown]")==std::string::npos);
    }
    assert(checking);
    m.update_packages({Direction::none,false,true},feedback); assert(!m.packages_open_);
    m.games_.resize(1); m.open_packages(m.games_[0]); m.draw_packages(draw,0);
    assert(m.visible_package_rows().empty());
    puts("21 production menu interaction checks passed");
}
