# Pokémon HeartGold Reloaded
## About
A modernized ROM hack of *Pokémon HeartGold* built on [hg-engine](https://github.com/BluRosie/hg-engine), featuring a complete Gen 1–9 Pokédex, Paldea starters, revamped wild encounters and trainer teams across Johto and Kanto, modern battle mechanics and quality-of-life upgrades, integrated custom Wi-Fi Club (WFC) multiplayer support, and native compatibility with [PokeFlower](https://github.com/gamecorner-033/Pokeflower-hgreloaded).

### Disclaimer
 This repository and its assets are a [community endeavor](CREDITS.md).  By its nature, using it and subsequently profiting off of it is profiting on the backs of all of our work, all of which is intended to be used to further hobbies and for everyone to have fun.  You have my blessing to use code and assets from this repository as you please as long as there is *no money involved*, including optional donations through whichever platform to play your hack.  The creations that stem from this repository must be freely accessible and not hidden at all behind any paywall, including those that prompt the player to pay optionally (Ko-Fi's style comes to mind here).  The [Credits](CREDITS.md) should also be replicated in your hack's repository and/or the post to your hack--we all sit on the shoulders of giants here.

## Table of Contents
- [Features](#features)
- [Pokémon Roster (Gen 1-9)](#pokémon-roster-gen-1-9)
- [Custom Gameplay and Content](#custom-gameplay-and-content)
- [Online Multiplayer and PokeFlower](#online-multiplayer-and-pokeflower)
- [Setup Instructions (Linux with apt)](#setup-instructions-linux-with-apt)
- [Setup Instructions (macOS)](#setup-instructions-macos)
- [Setup Instructions (Windows on WSL)](#setup-instructions-windows-on-wsl)
- [Setup Instructions (Windows on MSYS2)](#setup-instructions-windows-on-msys2)
- [Further Setup Instructions](#further-setup-instructions-all-platforms-continued-from-individual-sections)
- [Setup Instructions (Docker)](#setup-instructions-docker)
- [Build Instructions](#build-instructions-all-platforms-continued-from-further-setup-instructions)
- [Credits](#credits)

## Features
* **Full National Pokédex Expansion (Gen 1–9):** All **1,025** National Dex species (`#0001 Bulbasaur` through `#1025 Pecharunt`), **1,364** total species and form entries, with the National Dex unlocked from the start (`ALWAYS_HAVE_NATIONAL_DEX`).
* **Moves, Abilities, and Items through Gen 9:** **922** moves (up through Gen 9 DLC / *Malignant Chain*), **310** abilities (up through Gen 9 DLC / *Poison Puppeteer*), the **Fairy** type, **Hidden Abilities**, and expanded item pockets stocked with Mega Stones, Primal Orbs, Nature Mints, Ability Capsule/Patch, Bottle Caps, Linking Cord, and modern evolution items.
* **Mega Evolutions and Primal Reversions:** **48 Mega Evolutions** and **2 Primal Reversions** (Primal Groudon & Primal Kyogre), including Mega-evolving aces on revamped boss teams.
* **Modern Battle and Overworld Mechanics:**
  * Gen 9 Snow mechanics (*Snow Warning* summons Snow) and Gen 9 *Protean* behavior
  * Gen 8 scaled Experience formula, **Capture Experience**, and **Critical Captures**
  * **Wild Double Battles** (10% chance in tall grass)
  * **Single-use held items restored** at the end of battle
  * **No overworld poison damage**
* **Quality-of-Life Upgrades:**
  * **30 PC Boxes** and expanded bag pockets
  * **Infinite / Reusable TMs** and **Forgettable HMs**
  * **Built-in EV/IV Summary Viewer** (press `L`, `R`, or `Select` on the Pokémon summary screen)
  * **Reusable Repel prompt** when a Repel wears off
  * **Boosted Shiny Odds:** `1/256` (`256 / 65536`)
  * **Modernized Evolutions:** Friendship evolution threshold lowered to `160` (from `220`), plus accessible evolutions for alternate/modern forms (e.g., Shiny Stone for Alolan Raichu & Alolan Exeggutor, Linking Cord for Gourgeist, level-up evolutions for Crobat & Annihilape)

*For deeper engine architecture details, see [CONFIG.md](CONFIG.md) and the upstream [hg-engine wiki](https://github.com/BluRosie/hg-engine/wiki).*

## Pokémon Roster (Gen 1-9)
* **Complete Engine Roster:** All **1,025** National Dex species (`#0001 Bulbasaur` – `#1025 Pecharunt`) across Gens 1–9 are implemented alongside **48 Mega Evolutions**, **2 Primal Reversions**, **18 Alolan forms**, **20 Galarian forms**, **16 Hisuian forms**, and **4 Paldean forms** (Paldean Wooper plus Combat, Blaze, and Aqua Breed Paldean Tauros) — **1,364** total entries in [`armips/data/mondata.s`](armips/data/mondata.s).
* **Starters:** **Sprigatito**, **Fuecoco**, and **Quaxly** (Gen 9 Paldea starters, configured in [`armips/data/starters.s`](armips/data/starters.s)).
* **Expanded Wild Encounters:** **305** unique species and forms are placed across Johto and Kanto encounter tables in [`armips/data/encounters.s`](armips/data/encounters.s), bringing Pokémon from **all 9 generations** into the wild alongside rebalanced Gen 1–4 spawns.

<details>
<summary>Wild Gen 5–9 Pokémon currently placed in encounter tables</summary>

* **Gen 5 (29):** Audino, Axew, Bouffalant, Cottonee, Deino, Foongus, Golett, Herdier, Joltik, Karrablast, Klink, Lillipup, Litwick, Minccino, Pansage, Pansear, Patrat, Pidove, Purrloin, Rufflet, Scraggy, Solosis, Tepig, Tympole, Vullaby, Watchog, Woobat, Yamask, Zorua
* **Gen 6 (11 + Pumpkaboo/Gourgeist sizes):** Dedenne, Fletchling, Fletchinder, Goomy, Gourgeist (Standard/Small/Super), Hawlucha, Helioptile, Honedge, Litleo, Phantump, Pumpkaboo
* **Gen 7 (15 + Own Tempo Rockruff & Sensu Oricorio):** Blacephalon, Bounsweet, Cutiefly, Dewpider, Fomantis, Marshadow, Mimikyu, Morelull, Pikipek, Rockruff (including Own Tempo), Rowlet, Salandit, Vikavolt, Wimpod, Yungoos, Sensu Oricorio
* **Gen 8 (11):** Applin, Arrokuda, Dreepy, Impidimp, Nickit, Rookidee, Sinistea, Sizzlipede, Skwovet, Wooloo, Zarude
* **Gen 9 (8 + Three-Segment Dudunsparce & Paldean Tauros):** Capsakid, Fuecoco, Poltchageist, Smoliv, Spidops, Tandemaus, Tarountula, Toedscool, Three-Segment Dudunsparce, and Paldean Tauros (Combat, Blaze, and Aqua Breeds)

</details>

## Custom Gameplay and Content
* **Revamped Trainers and Boss Battles:** Overhauled Gym Leaders, Elite Four, Rival, and route trainers in [`armips/data/trainers/trainers.s`](armips/data/trainers/trainers.s) using **349** unique species across Gens 1–9, Mega-evolving boss aces, competitive held items, and custom trainers (including *Game Dev Brookes* and *James*).
* **Overhauled Poké Marts and Economy:** Custom Poké Mart inventories ([`armips/asm/custom/mart_items.s`](armips/asm/custom/mart_items.s), covering **292** distinct items across shops including Mega Stones, Nature Mints, Ability Capsule, Ability Patch, Bottle Caps, Beast Balls, and evolution items) paired with rebalanced item pricing in [`data/itemdata/itemdata.c`](data/itemdata/itemdata.c).
* **Custom Balance Tweaks and Sprites:** Adjusted select Pokémon types, wild held items, learnsets, moves, and custom sprites (such as Water/Normal Krabby & Kingler and updated Delphox sprites).

## Online Multiplayer and PokeFlower
* **Custom Wi-Fi Club (WFC) Integration:** Integrated directly into the `make` build via [`scripts/patch_scripts.py`](scripts/patch_scripts.py), [`armips/asm/custom/wfc_custom_server.s`](armips/asm/custom/wfc_custom_server.s), and [`src/wfc_autofriend.c`](src/wfc_autofriend.c) for automated NoSSL / custom WFC server patching and Wi-Fi Club auto-friend registration. The ROM contains **no hardcoded server IP** — players simply point **Primary DNS** to a hosted WFC server's IPv4 (and **Secondary DNS** to `1.1.1.1` or `8.8.8.8`).
* **Public WFC Server Hosting (Zero Home-IP Exposure):** Deploy the dedicated Docker/VPS-ready [HgReloaded-WFC-Server](https://github.com/gamecorner-033/HgReloaded-WFC-Server) on any cloud VPS (Oracle Cloud Always Free, Hetzner, DigitalOcean, Vultr, etc.) to host internet-wide Wi-Fi Club matchmaking without exposing your home IP address.
* **Native [PokeFlower](https://github.com/gamecorner-033/Pokeflower-hgreloaded) Support:** Every ROM build embeds a rebuild-proof `"HGRL"` signature in [`bytereplacement`](bytereplacement) (`arm9 02000C88`), so Android and Windows builds of [PokeFlower](https://github.com/gamecorner-033/Pokeflower-hgreloaded/releases) automatically detect future `make` rebuilds with full 1,025-species Dex data, dynamic `OV 129` icon palettes, `OV 130` Fairy type chart, per-species `/a/0/3/3` learnsets, live companion HUD, and Save Editor support.

## Setup Instructions (Linux with apt)
1. In a Terminal window, run the following commands:
    * ```sudo apt-get install libpng-dev build-essential cmake python3-pip git automake autoconf gcc-arm-none-eabi```
    * ```pip3 install ndspy```
2. On distros where `mono` is not preinstalled (Ubuntu-based ones come to mind), install it with `sudo apt-get install mono-devel`
3. Continue to [Further Setup Instructions](#further-setup-instructions-all-platforms-continued-from-individual-sections)

## Setup Instructions (macOS)
1. If you don't have it already, install `brew` by running the following in Terminal: ```/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"```
2. In a Terminal window, run the following commands:
    * ```xcode-select --install```
    * ```brew install python3 libpng automake autoconf cmake zlib pkg-config```
    * ```brew install --cask gcc-arm-embedded```
    * ```python3 -m pip install ndspy```
    * ```export PKG_CONFIG_PATH=$(brew --prefix zlib)/lib/pkgconfig```
3. Download and install Mono using the download and instructions [**here**](https://www.mono-project.com/docs/getting-started/install/mac/).
4. Continue to [Further Setup Instructions](#further-setup-instructions-all-platforms-continued-from-individual-sections)

## Setup Instructions (Windows on WSL)
1. Open the Windows Command Prompt as Administrator (look up "Command Prompt" on your Start Menu, Right Click -> Run as Administrator). Once you have done that, execute the following command: ```dism.exe /online /enable-feature /featurename:Microsoft-Windows-Subsystem-Linux /all```
    * Once this process finishes, you will have to restart your PC by entering "Y"
    * If Windows is not cooperating and has issues logging in when your PC reboots, do not worry! You likely just need to enable virtualization in your BIOS. For instructions on that, look [**here**](https://bce.berkeley.edu/enabling-virtualization-in-your-pc-bios.html).
2. Go to the Microsoft Store and search "Ubuntu". Go to any one of the version's pages in the store and click the blue "Get" button.  It shouldn't matter which you choose.
    * Once Ubuntu finishes installing, launch it from its page in the Microsoft Store so it can finish setting itself up.
    * Once Ubuntu finishes setting itself up, it will ask you to enter a username (in lowercase letters only) and password. After doing so, you can close Ubuntu.
3. Open the "Run" window by pressing the `Windows key` and `R` at the same time, then type in `wsl` and press Enter. This is how you should open WSL from now on.
    * Note that you can also delete the folder path at the top of the File Explorer and just type in `wsl` to open WSL at the file explorer.
4. In WSL, type in ```sudo apt update```, and after it finishes processing, type in ```sudo apt upgrade```. This will take quite a while, so find something else to do in the meantime. These two commands together will update all of the packages that came pre-installed with Ubuntu.
    * At some point during the process, you'll be asked to confirm whether you want WSL to restart automatically during package updates. We'll select "Yes" and press Enter. The process will then proceed.
5. In WSL, run the following commands:
    * ```sudo apt-get install build-essential git libpng-dev gdebi-core python3 python3-pip cmake automake autoconf mono-devel gcc-arm-none-eabi```
        * You will be asked to confirm the installation, so press "y" followed by Enter to do so.
    * ```pip3 install ndspy```
6. Once the last process has finished, continue to [Further Setup Instructions](#further-setup-instructions-all-platforms-continued-from-individual-sections)

## Setup Instructions (Windows on MSYS2)
1. Install MSYS2 from [the website](https://www.msys2.org/#installation).
2. Open up the base MSYS2 with the light purple background.
3. Execute the commands:
    * ```pacman -Syu```
    * ```pacman -S gcc base-devel cmake python git automake autoconf mingw-w64-x86_64-mono mingw-w64-x86_64-arm-none-eabi-gcc p7zip zlib-devel```
    * ```export PATH=$PATH:/mingw64/bin```
    * ```echo export PATH='$'PATH:/mingw64/bin >> ~/.bashrc```
    * ```python3 -m ensurepip --upgrade```
    * ```python3 -m pip install ndspy```
4. Download [libpng](https://sourceforge.net/projects/libpng/files/latest/download) and install it.  Decompress it to a folder, and then open MSYS2 in that source folder and run:
    * ```./configure --prefix=/usr```
    * ```make check```
    * ```make install```
5. Once that process has finished, continue to [Further Setup Instructions](#further-setup-instructions-all-platforms-continued-from-individual-sections)

## Further Setup Instructions (All Platforms) (Continued from Individual Sections)
1. In Terminal/WSL, run the following commands:
    * ```mkdir -p ~/git && cd ~/git```
    * ```git clone --recursive https://github.com/gamecorner-033/Heartgold-Reloaded.git```
2. Continue to [Build Instructions](#build-instructions-all-platforms-continued-from-further-setup-instructions)

## Setup Instructions (Docker)
If you are using Docker, there is no need for complicated setup or anything.  You just have to clone the git repository:
* ```mkdir -p ~/git && cd ~/git```
* ```git clone --recursive https://github.com/gamecorner-033/Heartgold-Reloaded.git```
* ```cd Heartgold-Reloaded```

Docker handles all of the setup for you with relative replicability across platforms.  This abstracts a bit of it away from the user and is slightly slower, but such is the price of simplicity.

To set up for the first time, all that needs to be run is:
```docker build . -t hg-engine```

To build, you can then run a simple shell script to build the `test.nds`:
```./docker-makerom.cmd```

This script is written in such a way that it works on every platform (including from `cmd` on Windows).

There is no need to continue to [Build Instructions](#build-instructions-all-platforms-continued-from-further-setup-instructions) for anything.  Docker handles it all for you.

You will still have to `make clean` and `make clean_code` manually when changing code or other things that won't build for some reason.  But this makes setup really convenient.

## Build Instructions (All Platforms) (Continued from Further Setup Instructions)

1. Get your base Pokémon HeartGold ROM, rename it to **rom.nds**, and place it in `~/git/Heartgold-Reloaded`.
    * \[Windows\] You can easily find where this is on MSYS2 or WSL by running the command `explorer.exe .` from the WSL terminal.  This will open the File Explorer to the folder where `Heartgold-Reloaded` is located.
        * For WSL this will likely be in the Linux drive that has newly been appended to the bottom of your files.  From there, it will likely be at `Linux\Ubuntu\home\[USERNAME]\git\Heartgold-Reloaded`.
        * For MSYS2 this will likely be in the `C:\msys64\home\[USERNAME]\git\Heartgold-Reloaded` directory.
2. In Terminal/WSL, type `make`.  It will start with building all the tools necessary, then move to the code, then the rest of the files in the folders.
    * `make` is initially very slow.  It can be sped up by specifying a certain amount of threads through the `-j#` flag, where # is a number.  The ideal amount of threads is typically the number that is given from `nproc`--so a `make` command with `nproc` giving `8` is `make -j8`.
    * If you are a macOS user who is on arm64 (an Apple M Processor), you may have issues running this command due to `libpng` linker issues caused by an expected architecture mismatch. You can get around this issue by going to `Applications/Utilities/`, right clicking on Terminal, Clicking "Get Info", and clicking the "Open using Rosetta" checkbox so it becomes blue. Close Terminal if you had it open, then open it again and run the following:
        * ```cd ~/git/Heartgold-Reloaded```
        * ```make tools/nitrogfx```
        * ```make tools/ENCODE_IMG```
    * Make sure to undo your changes to Terminal after you are done so it will run as a native arm64 application again (uncheck the checkbox from before).
3. After the process completes, a new file will appear in the `Heartgold-Reloaded` folder named **test.nds**.
    * HeartGold Reloaded builds include the custom Paldea starters, expanded wild encounters, overhauled Poké Marts, revamped trainers, modern engine QoL flags, and WFC patches automatically.
    * You can customize game data further in [`armips/data`](armips/data), Poké Marts in [`armips/asm/custom/mart_items.s`](armips/asm/custom/mart_items.s), and engine feature flags in [`include/config.h`](include/config.h) and [`armips/include/config.s`](armips/include/config.s).

# Credits
* [CREDITS.md](CREDITS.md)
* [**BluRosie and contributors (hg-engine)**](https://github.com/BluRosie/hg-engine)
* **Drayano & sauceyaTTa** (Poké Mart script template)
* [**Bubble (Base Mega Code)**][TEMPLATE]
* [**Skeli (FR template)**][CFRU]
* [**PokeDiamond decompilation projects (nitrogfx, msgenc)**][diamond]
* [**Mikelan98, Nomura (ARM9 Expansion Subroutine)**][ARM9]
* Rafael Vuijk (ndstool)

[MONEXPAND]: https://github.com/BluRosie/hgss-monexpansion
[CFRU]: https://github.com/Skeli789/Complete-Fire-Red-Upgrade
[G5T]: https://github.com/CodenamePU/Gen5Tools
[ARM9]: https://pokehacking.com/tutorials/ramexpansion/
[diamond]: https://github.com/pret/pokediamond
[TEMPLATE]: https://github.com/Bubble791/Pokemon-Heart-Gold-Engine
[LUNOS]: https://www.pokecommunity.com/showthread.php?t=432351
