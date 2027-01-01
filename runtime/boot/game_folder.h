// Android: the player chooses the folder with their game dump (issue #23).
#pragma once
#ifdef __ANDROID__

#include <filesystem>

namespace mh3u::boot {

// Shows the system's folder picker (ChaChaActivity.java), asking for file access first if needed, and waits for the
// player. Empty when nothing usable was chosen. Main thread, before the window is made.
std::filesystem::path choose_game_folder();

}  // namespace mh3u::boot

#endif
