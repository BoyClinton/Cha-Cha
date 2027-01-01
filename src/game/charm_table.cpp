// Charm Table Fix (a mod, off by default; issue #42): each talisman is rolled as if from a random charm table. From the
// Cha-Cha Plus plugin of the same name (PR #27), as one of Cha-Cha's own mods.
//
// The bug: the talisman generator FUN_0217F63C draws every number from the game's RNG slot 1, the u16 at sGame+0x42
// (sGame = *(0x101FDB9C)); FUN_0211971C steps a slot x -> (x || 1) * 176 mod 65363. 65363 = 163 * 401 is not prime,
// so the 65362 states fall into 17 separate cycles: twelve of 5400, two of 200 and three of 54 states. The save keeps
// the state and nothing reseeds it, so a save never leaves the cycle it started on: those are the 17 "charm tables",
// and the five short ones the "cursed" tables.
//
// Replaces: FUN_0217F63C (makeTalisman?). Mod off: the original, untouched. On: the original runs with slot 1 started
// from a state picked at random from all 65362, with the game's own odds; then the save's own state is put back and
// moved on by as many draws as were made. The save stays on its table, and with the mod off again it continues there.
// Status: wip - the arithmetic checked on its own, rolls in the game not yet.
#include "charm_table.h"

#include <cstdint>
#include <mutex>
#include <random>

#include "functions.h"
#include "guest_memory.h"
#include "mods.h"

namespace mh3u::game {
namespace {

constexpr uint32_t kSGame = 0x101FDB9C, kSlot1 = 0x42;
constexpr uint32_t kModulus = 65363, kMultiplier = 176;
constexpr int kMaxDraws = 64;  // the generator makes 3 to 8

uint16_t step(uint32_t x) { return static_cast<uint16_t>((x ? x : 1) * kMultiplier % kModulus); }

uint16_t random_state() {
    static std::mutex m;
    static std::mt19937 rng{std::random_device{}()};
    std::lock_guard g(m);
    return static_cast<uint16_t>(std::uniform_int_distribution<uint32_t>(1, kModulus - 1)(rng));
}

// The draws that lead from one state to another (1 if none do, which the game's own steps cannot give).
int draws_between(uint16_t from, uint16_t to) {
    for (int n = 0; n <= kMaxDraws; ++n, from = step(from))
        if (from == to) return n;
    return 1;
}

PPC_FUNC(make_talisman) {
    const uint32_t game = ppc::ld32(base, kSGame);
    if (!game || !mod_enabled(Mod::CharmTableFix)) {
        sub_0217F63C__orig(ctx, base);
        return;
    }
    const uint32_t slot = game + kSlot1;
    uint16_t own = ppc::ld16(base, slot);
    const uint16_t start = random_state();
    ppc::st16(base, slot, start);
    sub_0217F63C__orig(ctx, base);
    for (int n = draws_between(start, ppc::ld16(base, slot)); n > 0; --n) own = step(own);
    ppc::st16(base, slot, own);
}

}  // namespace

void register_charm_table() { ppc::set_override(0x0217F63C, &make_talisman); }

}  // namespace mh3u::game
