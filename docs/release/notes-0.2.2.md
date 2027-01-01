Widescreen, the GamePad's touch screen with the mouse, an Exit Game button, a camera that stays where you point it,
and two new mods. Android gets a screen orientation setting and a game folder picker.

## New

- **Widescreen (#4).** 21:9, 32:9 or the shape of your window, in **Display Settings → Aspect Ratio** on PC. Menus and
  the HUD stay undistorted in the middle. On Android, set `aspect_ratio` in `config.ini`.
- **GamePad touch with the mouse (#28, #32).** Show the GamePad screen with F3, then click or drag on it with the left
  button. The game now sees both a Pro Controller and a GamePad, so either choice in its Controller Settings works.
- **Exit Game (#20).** At the bottom of the in-game menu's **CFG** tab. It asks before it closes the game.
- **Camera Follow (#12, #22).** In **CFG → Camera Settings**. Off keeps the Modern Camera where you point it instead
  of drifting behind your hunter.
- **Tri bloom (#35).** **Bloom** in Graphics Settings can now be Off, Original or Tri. Tri is a softer glow that keeps
  the sky's colour. With the Tri look, the original bloom no longer gets a second glow on top.
- **Skip cutscene movies** with +.

## New mods

Both are off by default. Switch them in the main menu's **DLC → Mods** or the in-game menu's **CFG → Mods**.

| Mod | What it does |
|---|---|
| **Charm Table Fix** (#42) | Every talisman is rolled as if from a random charm table, with the game's own odds. Your save keeps its own table. |
| **No Defense Bonus** (#40) | Takes away the +50 defense that the western release gives every hunter. |

## Fixed

- **Old screen picture in the sky or on the save and exit screen (#25).** The game sometimes showed an earlier picture
  of the screen where a texture belonged.
- **Hammer golf swing above 30 FPS.** It can be done out of the spin again at any frame rate (#36).
- **Lance charge above 30 FPS.** It drained stamina twice as fast at 60 FPS (#36).
- **Settings pages** showed another page's labels until you moved over them (#38).
- **Windows:** starting without a console should no longer close the game.

## Android

- **Screen Orientation (#30, #33)** in Graphics Settings: Auto, Landscape or Flipped. The picture is no longer turned
  or squashed on screens that are mounted sideways (#38).
- **Going to the background and back** no longer freezes the picture (#38).
- **Choose folder (#23).** If Cha-Cha finds no game, you can pick the folder it is in. Android asks for "All files
  access", because the game reads its files directly. This has not been tried on a device yet: please report how it goes.
- **This APK is the first one built on Linux, and it has not been run on a device yet.** If it doesn't start for you,
  please open an issue with your `log.txt`.

## Texture packs

- Dumps now hold every mip level, and the levels in a pack are used, even where the game's own texture has none (#41).
- Full dumps now save transparency in the right format. Before, it looked like noise in an image editor.
- Files already in the dump folder are kept, so move an old `texture_dump` folder away and dump again.

## Upgrading

Replace the program files and keep your data folder (`%APPDATA%\Cha-Cha`, `~/.local/share/Cha-Cha`, or `data\` of a
portable install). Saves, settings and mods carry over. Online play is not in this release.

> [!WARNING]
> **Android: 0.2.2 can't install over 0.2.0 or 0.2.1.** It is signed with a new key, because the old one was lost. You
> have to uninstall the old version first, and **that deletes your saves, settings and game files**. Before you
> uninstall, connect the device to a computer and copy this folder to it:
> `Internal storage/Android/data/io.github.boyclinton.chacha/files`. Then install 0.2.2, start it once, and copy the
> folder back. Later versions will install over this one.

## Thanks

To Matt-Wood-23 (#36), Smokeyjam (#38) and SilversRay, whose Cha-Cha Plus (#27) the charm fix, widescreen, touch and
cutscene skip come from.

## Downloads

| | |
|---|---|
| **Windows** 10 / 11 x64 | `Cha-Cha-0.2.2-windows-x64.zip`: extract anywhere you can write to, run `Cha-Cha.exe` |
| **Linux** x86-64 (glibc 2.35+) | `Cha-Cha-0.2.2-x86_64.AppImage`: `chmod +x`, then run it. Or `Cha-Cha-0.2.2-linux-x86_64.tar.gz`: extract, run `./Cha-Cha` |
| **Android** 10+, arm64 (experimental) | `Cha-Cha-0.2.2-android-arm64.apk` |

You need your own dump of Monster Hunter 3 Ultimate (US) with update v32; see the
[README](https://github.com/BoyClinton/Cha-Cha#getting-started).
