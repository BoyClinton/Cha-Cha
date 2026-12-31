#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace mh3u::game {
// Cha-Cha's own answers in place of the Snow network backend (docs/online-security.md). Registered only with
// online=1 in config.ini; it opens no socket before the player asks for a session. fp_imports = the nn_fp import names.
void register_net_backend(uint8_t* base, const std::vector<std::string>& fp_imports);
// Call after the GX2 imports are registered: runs the Host / Join sequence once a frame.
void register_net_backend_tick();

// Takes effect at the next Host or Join. lan: use the network, not only this PC. host_address: an IPv4 address a Join also asks ("" = none).
void net_configure(bool lan, const std::string& host_address);

enum class NetRequest { Host, Join, Leave };
void net_request(NetRequest request);  // from any thread; takes effect on the next frame
void net_set_toast(void (*toast)(const std::string&));  // a short message over the game
std::string net_status();              // one line for the settings page
bool net_can_request(NetRequest request);
}  // namespace mh3u::game
