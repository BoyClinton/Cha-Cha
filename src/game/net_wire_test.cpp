// The checks on what the network backend accepts (net_wire.h). Needs no game.
#include "net_wire.h"

#include <cstdio>

using namespace mh3u::game::net;

namespace {
int failures = 0;
void check(bool ok, const char* what) {
    if (!ok) ++failures;
    std::printf("%s: %s\n", ok ? "ok" : "FAIL", what);
}
MemberWire member(uint32_t index, uint16_t node, bool host = false) { return {index, node, static_cast<uint16_t>(5000 + node), 1, host, {}}; }
}  // namespace

int main() {
    const JoinRep good{1, 2, {member(0, 10, true), member(1, 20)}};
    check(valid_join_reply(good, 20, 10), "a host and this copy");
    JoinRep r = good;
    r.count = kMaxMembers + 1;
    check(!valid_join_reply(r, 20, 10), "more members than the message holds");
    r.count = 0xFFFFFFFF;
    check(!valid_join_reply(r, 20, 10), "the largest count");
    r = good, r.count = 0;
    check(!valid_join_reply(r, 20, 10), "no members");
    r = good, r.members[1].index = kMaxMembers;
    check(!valid_join_reply(r, 20, 10), "an index outside the game's array");
    r = good, r.members[1].index = 0;
    check(!valid_join_reply(r, 20, 10), "two members at one index");
    r = good, r.your_index = 3;
    check(!valid_join_reply(r, 20, 10), "this copy's index is another's");
    check(!valid_join_reply(good, 30, 10), "this copy is not in it");
    check(!valid_join_reply(good, 20, 11), "not the host that was asked");
    r = good, r.members[1].is_host = 1;
    check(!valid_join_reply(r, 20, 10), "two hosts");

    std::vector<MemberWire> members = {member(0, 10, true), member(1, 20)};
    check(member_fits(members, member(2, 30)), "a third member");
    check(!member_fits(members, member(1, 30)), "a taken index");
    check(!member_fits(members, member(2, 20)), "a taken node");
    check(!member_fits(members, member(4, 30)), "an index out of range");
    members.push_back(member(2, 30)), members.push_back(member(3, 40));
    check(!member_fits(members, member(3, 50)), "a full session");

    check(member_from(members, 20, {1, 5020}) == &members[1], "a member from its own address");
    check(!member_from(members, 20, {1, 5021}), "a member's node from another port");
    check(!member_from(members, 20, {2, 5020}), "a member's node from another address");
    check(!member_from(members, 99, {1, 5099}), "a node that is no member");
    std::printf("%d failure(s)\n", failures);
    return failures ? 1 : 0;
}
