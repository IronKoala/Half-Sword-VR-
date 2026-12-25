// OFXR-Bridge's in-headset menu from the controllers (Matthew 2026-12-25: "I don't want to press F10 while I'm in the middle
// of VR ... I hold down both bumpers for half a second. now don't confuse the bumpers and the triggers").
//
// Hold both BUMPERS (Steam Frame /input/bumper/click, the buttons above the triggers; never the triggers or grips) for
// ofxr_menu_hold_s to open or close it. OFXR's menu takes only the keyboard and mouse, and only while the game window has the
// desktop's keyboard, so the mod brings the game window to the front, gives OFXR its own F10, and while the menu is open works
// OFXR's pointer as a mouse would:
//   right stick = pointer, right A = click (held = drag a slider), left stick up/down = scroll, right B = close.
// The sticks and A/B/X/Y do not reach the game meanwhile (controllers_capture_buttons); triggers, grips and hands do.
#pragma once
#include "config.hpp"

namespace hsvr
{
    // Game thread, once a frame, whichever window is in front.
    void ofxr_menu_tick(const Config& cfg);
    // Any thread: the menu is opening, open or closing, or closed under half a second ago (its clicks are not the game's).
    bool ofxr_menu_busy();
} // namespace hsvr
