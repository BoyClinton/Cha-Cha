// No Defense Bonus (a mod, off by default; issue #40): the western release gives every hunter 50 defense on top of the
// armour, which MH3G in Japan does not.
//
// FUN_028681C8 (r3 = uPlayer) works out the hunter's defense: the armour's sum (FUN_0286062C) comes back in r3,
// 0x02868200 is `addi r4, r3, 0x32`, and FUN_02867C0C applies skills, items and effects to r4 before the total goes to
// +0x6EA (u16, the status screens) and +0x6F0 (float, damage taken) of the hunter's work area. The hook right after the
// addi (config/hooks.txt) gives r4 the sum alone, as if the 50 had never been added. A switch shows the next time the
// game works the defense out. Status: wip - found in the recompiled code, not yet seen in the game.
#include "defense_bonus.h"

#include "functions.h"
#include "mods.h"

namespace mh3u::game {
namespace {

PPC_FUNC(after_bonus) {
    if (mod_enabled(Mod::NoDefenseBonus)) ctx.r[4] = ctx.r[3];
}

}  // namespace

void register_defense_bonus() { ppc::set_hook(0x02868200, &after_bonus); }

}  // namespace mh3u::game
