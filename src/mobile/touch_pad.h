#pragma once
// The on-screen GameCube controller (touch_pad.cpp). Internal to src/mobile.
#include <dolphin/types.h>

#include <imgui.h>
#include <imgui_internal.h>

union SDL_Event;
struct PADStatus;

namespace mobile::touch {

// Host thread.
bool handleEvent(const SDL_Event& ev);  // true: a finger on a control (consumed)
void draw();                            // inside the ImGui frame, over everything else
void releaseAll();                      // app backgrounded, layout changed under a finger
bool visible();                         // drawn and feeding the game (no physical controller, not switched off)
const char* physicalController();       // name of a connected controller, or nullptr

// Menu scrolling by touch (menu.cpp): if the current drag started inside `region`, the distance the
// finger moved since the last call (or, after a flick, this frame's glide); `start` is where it
// began. False: nothing to scroll there.
bool scrollFor(const ImRect& region, ImVec2& delta, ImVec2& start);

// Layout editor (the "Edit controls" row in F1 > iPhone): move / resize the controls.
bool editing();
void setEditing(bool on);
void clearSavedLayout();  // drop the editor's saved overrides (build-3 migration: the old
                          // default layout is gone, so overrides made against it are dropped)

// Guest thread (PADRead).
void applyPad(PADStatus* status);
bool feeding();  // the game reads the touch controller on port 1 right now

}  // namespace mobile::touch
