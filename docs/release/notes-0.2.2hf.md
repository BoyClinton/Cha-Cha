Sorry about this one. We were too eager to get 0.2.2 out and missed that some of its sound played twice. This hotfix
puts that right. Everything else is the same as in
[0.2.2](https://github.com/BoyClinton/Cha-Cha/releases/tag/v0.2.2).

## Fixed

- **Double audio in movies and the title music.** The game sends its sound to both the TV and the GamePad speaker, and
  Cha-Cha played both copies. Now only the TV's sound is heard. Movies were far too loud because of this, so they are
  quieter now.

If a sound is missing after this update, please open an issue and say where in the game it was.

## Upgrading

Replace the program files and keep your data folder (`%APPDATA%\Cha-Cha`, `~/.local/share/Cha-Cha`, or `data\` of a
portable install). Saves, settings and mods carry over. On Android, this installs over 0.2.2.

> [!WARNING]
> **Android: this version can't install over 0.2.0 or 0.2.1.** Like 0.2.2, it is signed with a new key, because the old one was lost. You
> have to uninstall the old version first, and **that deletes your saves, settings and game files**. Before you
> uninstall, connect the device to a computer and copy this folder to it:
> `Internal storage/Android/data/io.github.boyclinton.chacha/files`. Then install this version, start it once, and copy the
> folder back. Later versions will install over this one.

## Downloads

| | |
|---|---|
| **Windows** 10 / 11 x64 | `Cha-Cha-0.2.2hf-windows-x64.zip`: extract anywhere you can write to, run `Cha-Cha.exe` |
| **Linux** x86-64 (glibc 2.35+) | `Cha-Cha-0.2.2hf-x86_64.AppImage`: `chmod +x`, then run it. Or `Cha-Cha-0.2.2hf-linux-x86_64.tar.gz`: extract, run `./Cha-Cha` |
| **Android** 10+, arm64 (experimental) | `Cha-Cha-0.2.2hf-android-arm64.apk` |

You need your own dump of Monster Hunter 3 Ultimate (US) with update v32; see the
[README](https://github.com/BoyClinton/Cha-Cha#getting-started).
