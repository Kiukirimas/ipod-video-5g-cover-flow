# Cover Flow for the iPod Video 5G (Apple firmware 1.3 and 1.2.1)

[Leer en español](README.es.md)

A patch that adds Cover Flow and Classic-style split menus to Apple's own firmware on the 5th generation iPod Video. It is not Rockbox: your music library, iTunes sync and Apple's menus stay.

![Demo recorded in an emulator with made-up covers](docs/demo.gif)

*Recorded in an emulator, with made-up albums.*

## What it adds

- **Cover Flow** in the Music menu. Pick an album to see its songs, or press Play to start it.
- **Split menus**: the list on the left, a slowly moving album cover on the right.
- When nothing is playing, covers from your library appear at random with a fade.
- Menu and cover slide together as one block.

## Before you install

**This can leave your iPod unable to start until you restore it. Use it at your own risk and back up your music first.**

- Only for the **5th generation (2005) iPod Video**, with firmware 1.3 or 1.2.1. Not for the 5.5G or the Classic.
- Both versions have run on **one real iPod**: 1.2.1 for a few days, 1.3 only just installed. Everything else was tested in an emulator.
- That iPod has flash storage and about 1,000 songs. It has not been tested on a hard drive.
- In a simulation with 32 MB of RAM, free memory was comfortable up to about 5,000 songs. At 15,000 (tested on 1.2.1), Cover Flow did not open.

It also changes these things:

- Hungarian is removed; its space holds the new code.
- The iPod no longer jumps to Now Playing by itself after a few seconds.
- The music buffer is limited to 8 MB, which may affect battery life on hard drive models.

## Install (Windows)

1. Get Apple's original `iPod_13.1.3.ipsw` or `iPod_13.1.2.1.ipsw`. They are not included here. Both patches add the same features.
2. Download [`aplicar-parche.html`](aplicar-parche.html) (open it here and use **Download raw file**), open it in your browser and choose the `.ipsw`. It works offline and checks the result.
3. Save the `.bin` it creates.
4. Open that file in [iPodWizard 1.3](https://archive.org/details/iPodWizard) and use **Write to iPod**. Version 1.2 did not work in our test. The link is the copy we used. It is a third-party upload to the Internet Archive, so scan it before running it.
5. Eject the iPod and let it restart.

The `.bps` files are the same patches for BPS tools. Apply them to the file inside the `.ipsw`: `Firmware-13.6.3` for 1.3, `Firmware-13.6.2.1` for 1.2.1.

**To go back**, write the original firmware the same way. If the iPod does not start, hold Menu + Select until it restarts, then hold Select + Play for disk mode.

| File | SHA-1 |
|---|---|
| Original 1.3 (`Firmware-13.6.3`) | `9b0e96ddec5c3832f548d65fbf1a1b026cce565f` |
| Patched 1.3 | `fe6177ea97f890258d679f30bf37c0a2fdc4f4d4` |
| Original 1.2.1 (`Firmware-13.6.2.1`) | `905fc4fc09379de068d9c4d0053589ee3ff1733b` |
| Patched 1.2.1 | `6388ede1735d3b02832c35dbc77d2fb3598810ba` |

## Build from source

You need Python 3, clang, lld and llvm (tested with version 18 on Ubuntu).

```
python3 src/construir.py iPod_13.1.3.ipsw iPod5G-1.3-cover-flow.bin
python3 src/construir.py iPod_13.1.2.1.ipsw iPod5G-1.2.1-cover-flow.bin
python3 src/parche.py \
  iPod_13.1.3.ipsw iPod5G-1.3-cover-flow.bin ipod5g-1.3-cover-flow.bps \
  iPod_13.1.2.1.ipsw iPod5G-1.2.1-cover-flow.bin ipod5g-1.2.1-cover-flow.bps \
  aplicar-parche.html
```

The last command takes a few minutes. Comments in the code are in Spanish.

## Credits

- **[iPodFirm / iPod5.5Firm](https://github.com/TheFauxDreamer/iPod5.5Firm) by TheFauxDreamer.** The Cover Flow here is derived from its `cover-flow` patch for firmware 1.3: artwork reading, cover geometry and column textures.
- **[ipod-emulator](https://github.com/siggifly/ipod-emulator) by siggifly**, used for testing.
- **[iPodWizard](https://sourceforge.net/projects/ipodwizard/)** by TheWizard and Kingstone, used to install it.
- Idea, design and testing on a real iPod: the owner of this repository. The code was written with Claude, Anthropic's AI.

## License

GPL-2.0-or-later, see [LICENSE](LICENSE). It covers this project's code, not Apple's firmware, which is not distributed here. This project is not affiliated with Apple. iPod and Cover Flow are Apple's names.
