# Movement Speed (Holyland mod)

Faster walking and running, each with its own speed.

A mod for [Holyland](https://github.com/Voicedrew11/holyland), the PC port of King's Field: The Ancient City. It needs
Holyland 0.4.0 or newer on Windows.

## Install

1. Download the zip from [Releases](../../releases/latest).
2. Unzip it into Holyland's `mods` folder, so that you have `mods/kf4-move-speed/mod.json`.
3. It runs its own code, so it starts off: turn it on in the player menu (F1), **Mods**, and start Holyland again.

## Settings

- **Enabled**: on or off.
- **Walk Speed**: 1x (original), 1.25x, 1.5x (default), 1.75x, 2x, 2.5x, 3x.
- **Run Speed**: the same choices, on top of running's own 1.6x.
- **Also in Water**: off by default, so wading, swimming and slow ground keep their original speed.

Changes to the settings take effect at once.

## How it works

`kf4-move-speed/src/plugin.c` hooks `Player_Move` and, for that call only, scales the game's movement tables
(`player_top_speed`, `player_speed_gain`, `player_speed_loss`), then puts them back. Speeding up and stopping scale with
the speed. Being overweight, ailments and hard landings still slow you down.

## Building

On Windows, in Git Bash, with a Holyland release unpacked (it has the compiler and the game's headers):

```sh
./build.sh "/c/path/to/holyland"
```

This also runs `test/test.c`, which checks the hooks against a stand-in for the game. GitHub Actions does the same on
every push, and a tag such as `v1.0.0` publishes the zip.

Made with the help of Claude.
