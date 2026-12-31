# Online play: security

**Online play is not part of Cha-Cha yet.** The code here is a draft, off unless `config.ini` has `online=1`. It must
not be merged or released until every item under [Before it can be merged](#before-it-can-be-merged) is done. Until
then, only use it between copies on one PC.

The code comes from Cha-Cha Plus (PR #27, SilversRay): two to four copies find each other over UDP and hunt together,
through Neko's destination list (Host a Hunt, Join a Hunt, Leave Online).

## Why it needs care

Without online play, nothing outside your PC can send Cha-Cha anything. With it, anyone who can reach the port can, and
the bytes end up in a native program and in the game's own code from 2013, which trusted Nintendo's network. A mistake
in reading them can crash the game or, at worst, let someone else run code on your PC. So everything that arrives has to
be treated as hostile until checked.

## What was wrong in PR #27

| Concern | State in this draft |
|---|---|
| **Member lists were not checked.** The number of members and their places came from the network and were used as they were, which wrote and read past the end of fixed-size memory. Confirmed with AddressSanitizer. | Fixed: `src/game/net_wire.h` checks every list and member before it is used; `net_wire_test` covers it |
| **No check of who sent what.** Any sender could add or remove hunters, start quests, answer a join in the host's place, or redirect a hunter's traffic. | Better: membership and quest messages count only from the host, game data only from members, each from the address it joined with. Addresses can still be forged on a local network |
| **No limit on what is kept.** A flood of packets filled memory. | Fixed: every queue has a limit and drops the rest |
| **On whenever the game ran**, waiting for the menu choice. | Fixed: nothing is registered without `online=1` |
| **No authentication or encryption.** There is no session key, so packets can be read, forged and replayed by others on the same network. | **Open** |
| **Game packets go straight to the game's own parsers.** Those were not written for hostile input and have not been checked. | **Open** |
| **Quest numbers from the host are not checked** against the quests the game has. | **Open** |
| **No rate limit** on joins and searches, and a host cannot refuse or remove anyone. | **Open** |
| **LAN mode listens on every network interface**, public Wi-Fi included, without a warning. | **Open** |

### Left out: the game's Network Mode through a NEX server

PR #27 and PR #26 also connect the game to a self-hosted NEX server. That part is not in this draft:

- the socket code is ported from Cemu (MPL-2.0), while Cha-Cha's README says it contains no emulator code, and the
  notices were not updated. It has to be written anew, or the licence and the README have to say so;
- the account password is kept as plain text in `config.ini`, which people share in bug reports;
- the server, and everyone on it, can send data to the same unchecked game parsers.

## Before it can be merged

1. **Session keys.** The host makes a random key and shows it as a short code to share; every packet is authenticated
   and encrypted with a key derived from it, using an established library, with a counter against replays. Node numbers
   come from a secure random source instead of the clock.
2. **Game packets checked.** List the packet kinds the game's parsers take, check sizes and fields before handing one
   over, and drop unknown kinds.
3. **Quest numbers checked** against the quests the game has.
4. **Rate limits**, and the host accepts each hunter who asks to join and can remove one.
5. **A clear choice.** Off by default, with a setting that says what it opens. LAN mode listens on the chosen network
   only and warns when the network is public.
6. **Fuzzing.** The packet reader and the checks run under AddressSanitizer with random and recorded packets.
7. **Real tests:** two PCs, Windows and Linux, three and four hunters, a host leaving mid-quest, a finished hunt.
8. **A second review** of the whole network path once the above is in.

A NEX route would come later, in its own pull request, under the same rules.

## Code

`src/game/net_wire.h` (messages and checks), `src/game/net_wire_test.cpp`, `src/game/net_backend.cpp` (the backend), the
online rows in `src/game/menu_mouse.cpp`. Settings, in `config.ini` only: `online`, `online_lan`, `online_host`.
How the game's network layer works is written up in PR #27's `docs/online.md`.
