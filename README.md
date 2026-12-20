# zFoods_TCoM

A Union plugin for *The Chronicles of Myrtana: Archolos*. It tracks which
meals you have eaten for the HP bonus and which ones you have delivered to
Jil in Silbach.

Install Union, then copy `zFoods_TCoM.vdf` from
[Releases](https://github.com/fyryNy/zFoods_TCoM/releases) to `TCoM/Data/Plugins/`.

## Controls

| Key | Action |
| --- | --- |
| `[` (left bracket) | Open the tracker |
| Left/right arrow or strafe key | Change page |
| Escape or right mouse button | Close the tracker |

To change the shortcut, edit `System/Gothic.ini` while the game is closed.
For example, to open the tracker with **K**, use

```ini
[ZFOODS_TCOM]
MenuKey=KEY_K
```

You can also use key names such as `K` or `F10`. A missing or unrecognized
key falls back to `KEY_LBRACKET` (`[`).

In the inventory, **B** marks meals that still count toward your next HP bonus.
Quest copies and weak variants share the same bonus as the original dish.
**J** marks eligible dishes you have yet to deliver. Jil accepts only the
original items, and the marker disappears once you reach the delivery limit.

<p align="center">
<img alt="Food tracker menu" src="https://i.imgur.com/xnGGu0j.jpeg">
</p>

## Building

The plugin targets the 32-bit Gothic II Addon (G2A) engine. Use CMake 3.24
or newer, Ninja and MSVC. Initialize the Union and Gothic API submodules
with `git submodule update --init --recursive`.

On Windows, run these commands from an MSVC x86 developer prompt.

```sh
cmake --preset G2A-Release
cmake --build --preset G2A-Release
```

On Linux, set the MSVC/Wine path in `CMakeUserConfigPresets.json`, then run

```sh
cmake --preset G2A-Release-msvc-wine
cmake --build --preset G2A-Release-msvc-wine
```

The package is written to `out/build/<preset>/vdf/zFoods_TCoM.vdf`.

<details><summary>Changelog</summary>
<p>

#### 1.0
- Initial release

#### 1.1
- Small fixes
- Better text scaling for different resolutions ([1024x768](https://i.imgur.com/8xjEVWR.png), [1920x1080](https://i.imgur.com/xnGGu0j.jpeg), [3440x1440](https://i.imgur.com/MTiPrgz.jpeg))
- Added current counter for hp bonus from food

#### 2.0
- Migrated to the new Union plugin template.
- Updated the plugin for TCoM 2.0.

</p>
</details>
