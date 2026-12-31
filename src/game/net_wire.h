// What Cha-Cha's network backend (net_backend.cpp) puts on the wire, and the checks on what comes back. Everything read
// from the network goes through these before it reaches a session's member list or the game. No game code and no
// sockets here, so net_wire_test covers them without the game.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace mh3u::game::net {

// One datagram: Header, then the type's payload. Both ends are this program on little-endian machines.
constexpr uint32_t kMagic = 0x314E4343;  // "CCN1"
constexpr uint16_t kFirstPort = 47800;
constexpr int kPortCount = 8;
constexpr size_t kMaxPacket = 0x4E2;                       // what P2p's receive buffer holds (0x02E76C04)
constexpr size_t kCreateOptionSize = 0x90, kSearchOptionSize = 0x204;  // Session slots 14, 15
constexpr int kMaxMembers = 4;                              // the game's member array

// What one copy keeps of what others sent before the game takes it; more is dropped.
constexpr size_t kMaxFound = 100, kMaxJoinQueue = 16, kMaxEventQueue = 32, kMaxDataQueue = 512;

enum MessageType : uint8_t { kSearchReq = 1, kSearchRep, kJoinReq, kJoinRep, kMemberAdd, kMemberLeave, kData, kQuestPosted, kQuestDepart };

struct Header {
    uint32_t magic;
    uint8_t type;
    uint8_t pad;
    uint16_t node;  // the sender
};

struct Peer {
    uint32_t ip = 0;  // network order
    uint16_t port = 0;
    bool operator==(const Peer&) const = default;
};

struct MemberWire {
    uint32_t index;
    uint16_t node, port;
    uint32_t ip;  // network order, as the host sees the member
    uint8_t is_host, pad[3];
};

struct SearchRep {
    uint32_t capacity, members;
    uint8_t create_option[kCreateOptionSize], search_option[kSearchOptionSize];
};
struct JoinRep {
    uint32_t your_index, count;
    MemberWire members[kMaxMembers];
};

// The member with this node, when the datagram came from that member's own address; null otherwise.
inline const MemberWire* member_from(const std::vector<MemberWire>& members, uint16_t node, const Peer& sender) {
    for (const MemberWire& m : members)
        if (m.node == node) return Peer{m.ip, m.port} == sender ? &m : nullptr;
    return nullptr;
}

// Whether m can join these members: a place left, its index inside the game's array, index and node not taken.
inline bool member_fits(const std::vector<MemberWire>& members, const MemberWire& m) {
    if (members.size() >= static_cast<size_t>(kMaxMembers) || m.index >= static_cast<uint32_t>(kMaxMembers) || m.node == 0) return false;
    for (const MemberWire& o : members)
        if (o.index == m.index || o.node == m.node) return false;
    return true;
}

// Whether a host's answer describes a session this copy can be in: 2 to 4 members that fit together, exactly one host
// (the node asked), and this copy at your_index.
inline bool valid_join_reply(const JoinRep& r, uint16_t me, uint16_t host) {
    if (r.count < 2 || r.count > static_cast<uint32_t>(kMaxMembers)) return false;
    std::vector<MemberWire> members;
    bool self = false;
    for (uint32_t i = 0; i < r.count; ++i) {
        const MemberWire& m = r.members[i];
        if (!member_fits(members, m) || (m.is_host != 0) != (m.node == host)) return false;
        self = self || (m.node == me && m.index == r.your_index);
        members.push_back(m);
    }
    bool has_host = false;
    for (const MemberWire& m : members) has_host = has_host || m.node == host;
    return self && has_host;
}

}  // namespace mh3u::game::net
