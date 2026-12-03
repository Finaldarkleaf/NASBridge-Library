# NASBridge Plus for PS5

A native PS5 homebrew app to browse and install games from your NAS.

NASBridge Plus is a modified fork based on PSBrew's NASBridge 0.8.0-beta.20.
Original authorship and third-party credits are retained. See [CHANGELOG.md](CHANGELOG.md)
for the Plus changes, tested behavior and known limitations.

![Library](docs/screenshots/nasbridge.png)

![Download queue](docs/screenshots/downloadqueue.png)

![Game page](docs/screenshots/gamescreen.png)

![Settings](docs/screenshots/settings.png)

## What it does

- **Browses your NAS over WebDAV or SMB**. Your games show up as a library with 
  their names, covers and
  sizes, read from each game's `sce_sys` folder. Game folders are found up to
  four folders down, and `.exfat` and `.ffpfsc` images and `.pkg` packages
  are read without downloading them.
- **Copies games to the PS5.** Queue as many as you like. The queue can be
  reordered, paused and resumed, and it picks up where it left off if
  NASBridge or the PS5 restarts. Free space is checked before each game.
- **Also supports external drives plugged into the PS5 as a destination.**
  Games go in the drive's `homebrew` folder, where ShadowMountPlus finds them.
  Games on a drive show as installed while it's plugged in and disappear when
  it's unplugged. If the drive is unplugged mid-copy, the queue pauses and
  carries on by itself when it's plugged back in.
- **Copies quickly.** Big files are fetched over several connections at once.
  Folders of thousands of small files go through a helper payload that
  fetches many at a time.
- **Adds copied games to the home screen.** It asks ShadowMountPlus to pick
  each game up as soon as it's copied.
- **Deletes games from the PS5.** The game is removed from the home screen and
  its files deleted, with progress shown. The copy on your NAS isn't touched.
- **Keeps the PS5 awake** while a copy or a delete runs (optional).
- **Settings:** NAS connection (with a folder browser and a connection test),
  connections per big file, small files at once, sounds, and debug info.

## Requirements

- A jailbroken PS5 with an **ELF loader on port 9021** (etaHEN, elfldr or
  similar). NASBridge uses it while it runs, to start its copy and delete
  helpers.
- ShadowMountPlus which puts games in `/data/homebrew` on the home screen.
  - For the full experience (copied games appear while NASBridge is open, and
    games can be deleted while it's open), use version 1.7beta6-fix2 or newer.
  - With older versions, copied games appear only once you close NASBridge, and
    a game you've just copied can only be deleted after restarting the PS5.
- A NAS (or any computer) sharing your games over **WebDAV** or **SMB**.
  - WebDAV: on a Synology, that's the WebDAV Server package (port 5005). On
    Unraid, that's likely a WebDAV docker container.
  - SMB is built into most NAS systems: turn it on, and give a user read 
    access to the games share. In NASBridge, enter the NAS's IP address, 
    that username and password, then pick your games folder with the folder 
    button; its first part is the share (`/Games/PS5`). SMB 2 or newer is needed.
  - Sign in with a username and password: guest access doesn't work. On
    Unraid, a share set to Public (guest) is refused. Set the games share to
    Private, add a user for NASBridge under Users, and give it Read-only
    access to the share.
- Only to build it yourself: a Mac or Linux machine with Docker (Docker
  Desktop or OrbStack) and `make`.

Tested on a PS5 on firmware 13.60.

## Install

1. Make sure you have ShadowMountPlus 1.7beta6-fix2 or newer, from its
   [releases](https://github.com/drakmor/ShadowMountPlus/releases).
2. Download `NASBridge-Plus-<version>.elf` from your fork's
   **Releases** page, or the artifact from a successful **Actions** build.
3. Send it to the ELF loader the same way, with any payload sender, such as
   [ps5upload](https://github.com/phantomptr/ps5upload). From a Mac or Linux
   terminal, this works too:
   ```sh
   nc -w 5 192.168.1.123 9021 < NASBridge-Plus-0.8.1.elf   # your PS5's IP address
   ```
4. A notification says when it's installed. NASBridge then appears on the home
   screen within a few seconds.

**To update**, close NASBridge, then send the new version's ELF the same way.
It replaces the app and refreshes the home screen's icon, backgrounds and
music, and your settings are kept. It refuses while NASBridge is open.

**To remove it**, delete the `/data/homebrew/LAPY62737` folder (for example
over FTP), then delete NASBridge's tile from the home screen. Do it in that
order: ShadowMountPlus adds back any tile whose folder is still there.

### Upgrading from 0.3.0

NASBridge 0.4.0 and later has a new title ID (`LAPY62737`), so it installs as
a new app instead of replacing 0.3.0, and it needs ShadowMountPlus
1.7beta6-fix2 or newer.

1. Update ShadowMountPlus to 1.7beta6-fix2 or newer, from its
   [releases](https://github.com/drakmor/ShadowMountPlus/releases).
2. Remove NASBridge 0.3.0: delete the `/data/homebrew/PPSA62737` folder (using for example PS5Upload), 
   then delete the old NASBridge tile from the home screen.
3. Install the latest version as above, then set up your NAS connection again
   (settings are kept per title ID, so it starts fresh).

### Installing from source

```sh
make install PS5_HOST=192.168.1.123
```

This builds NASBridge and installs it straight to the PS5. The first build
sets up the toolchain container, which takes a while. Run it again to update,
and use `make uninstall PS5_HOST=192.168.1.123` to fully remove it.

## Using it

1. Open NASBridge from the home screen.
2. Press **Options** to open Settings, enter your NAS's address, user name
   and password, and choose the folder your games are in. **Test
   connection** checks it all and counts the games it finds.
3. Pick a game and choose **Download to PS5**. The queue panel shows progress,
   speed and time left.
4. When a copy finishes, the game appears on the home screen.

Your NAS's games folder can hold:

| Layout | Example |
| --- | --- |
| A game folder | `Games/Astro Bot/sce_sys/...` |
| A game folder nested inside others (up to 4 levels) | `Games/Astro Bot/dump/PPSA01234-app/sce_sys/...` |
| An `.exfat` image, on its own or in a folder | `Games/Astro Bot.exfat` |
| A compressed `.ffpfsc` image (holding an `.exfat`, `.ffpkg` or `.ffpfs`), on its own or in a folder | `Games/Astro Bot.ffpfsc` |
| A game package (`.pkg`, PS5 or PS4), on its own or in a folder | `Games/Astro Bot.pkg` |

NASBridge only reads from your NAS. It never changes or deletes anything there.

## Good to know

- **Deleting big games takes a while.** The PS5 deletes files at around 200
  per second however it's asked, so a game of 50,000 files takes about four
  minutes. The game leaves the home screen at the start.
- **Copy speed depends on your NAS.** A NAS with a single spinning disk is
  slowest on folders of many small files. If copies make it struggle, lower
  the connection counts in Settings.
- **`.ffpfsc` images are copied as they are.** They stay compressed on the
  PS5, and ShadowMountPlus mounts them (its support for them is still
  experimental). Images made by MkPFS and Dump Forge are read, with an
  `.exfat`, `.ffpkg` or `.ffpfs` image inside.
- **`.pkg` packages are installed, not copied.** NASBridge hands the package
  to the PS5's own installer, reading it from the NAS as the installer asks,
  so no copy of the package is kept on the PS5. Fake packages need a
  jailbreak that allows them (kstuff with FPKG support). The installer can't
  pause: Pause stops the install, and Resume starts it again. Closing
  NASBridge mid-install doesn't stop it; a notification says when it's done.
  Every `.pkg` is discovered independently, including in game and DLC
  subfolders (up to 12 folder levels and 4096 folders per scan). Hidden
  entries and `sce_sys` directories are skipped. A scan warning appears if
  folders fail to list or the search limits are reached.
  Packages with matching title IDs and content-ID publisher/region prefixes
  are grouped under a unique base package. Unknown or ambiguous matches stay
  as separate tiles. Open **Updates and DLC** on a base package to select one
  update and individual DLC, use **Install all DLC**, or **Install everything**
  (base if not installed, selected update, all matching DLC). Nothing is
  preselected, and Install everything asks you to choose an update if any are
  available. DLC status is queried from the console when supported: Installed,
  Not installed, or Unknown. **Install missing DLC** skips installed and unknown
  items. Package compatibility and installed update versions aren't verified.
  Existing queued packages are skipped; a queue error reports how many packages
  were added before it stopped. Queue entries retain their individual progress.
  The connection test counts individual package files, while the library
  groups matched updates and DLC under their base game.
- **Patches and backports aren't copied.** For a game folder, NASBridge copies
  the folder holding `sce_sys`, and leaves out patch folders, archives and
  hidden files beside it.
- **Measuring huge game folders takes a while.** A folder game's size is
  added up from every file in it, after the library has appeared. A folder
  of tens of thousands of files can take minutes on its own. Its size shows
  as soon as it's measured, and is kept for next time unless the folder
  changes.

## Building from source

Everything runs inside a Docker container, so Docker and `make` are all you
need.

| Command | What it does |
| --- | --- |
| `make build` | Build everything into `out/` |
| `make install PS5_HOST=<ip>` | Build, then install to the PS5's home screen |
| `make uninstall PS5_HOST=<ip>` | Remove NASBridge from the PS5 |
| `make release` | Build `out/NASBridge-Plus-<version>.elf`, the single-file installer |
| `make test` | Run the test suites (on your computer, against a fake WebDAV NAS, a Samba server and a fake PS5) |
| `make snapshots` | Render every screen to `out/snapshots/` |
| `make shell` | Open a shell inside the toolchain container |
| `make clean` | Delete build output |

The build is reproducible. The toolchain image pins the
[PS5 payload SDK](https://github.com/ps5-payload-dev/sdk) and the UI kit at
exact commits, so two builds of the same commit produce the same files.

```
app/      the app: screens, artwork and home-screen metadata (sce_sys)
tools/    the installer, copy helper and delete helper payloads
tests/    test suites, with a fake WebDAV NAS, a real Samba server for SMB,
          and a fake PS5 loader
Dockerfile, Makefile, ps5.mk   the toolchain and build
```

## Credits

- UI built with ps5-homebrew-ui by BlackBearReloaded (GPL-3.0-or-later),
  including its OpenGL runtime, fonts and sound effects. The original
  repository is no longer public; its source is kept at
  [J7mbo/ps5-homebrew-ui](https://github.com/J7mbo/ps5-homebrew-ui).
- Selection music: an excerpt of "First Light" from the ps5-homebrew-ui kit,
  Copyright (C) 2026 BlackBearReloaded (GPL-3.0-or-later).
- Built on the [PS5 payload SDK](https://github.com/ps5-payload-dev/sdk).
- SMB support uses [libsmb2](https://github.com/sahlberg/libsmb2) by Ronnie
  Sahlberg (LGPL-2.1-or-later).
- Games are added to the home screen by
  [ShadowMountPlus](https://github.com/drakmor/ShadowMountPlus).

Every third-party component, with its copyright and licence, is listed in
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Licence

NASBridge is licensed under the [GPL-3.0-or-later](LICENSE), the same licence
as the ps5-homebrew-ui kit it's built on. Third-party components keep their
own licences; see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

NASBridge is an independent homebrew project, not affiliated with or endorsed
by Sony Interactive Entertainment.

## Custom package-grouping source build

The preceding source version built on GitHub and ran on the user's PS5. This correction still needs a new build and console test. The standalone
package discovery/matching/selection tests pass on the development computer.
The full app build, existing Linux integration suites, and rendered interface
still need validation in the project's Docker environment. See
`docs/PACKAGE-GROUPING.md` for behavior, test instructions and console checks.
The library cache format changes to version 4, triggering a fresh scan. Saved
connection settings are unchanged. The server's files are read only.

### DLC package-type correction

Package detection now also uses CNT type, patch indicators and standard PS5 app
metadata when a text category is absent. Unknown PKGs cannot match an installed
base by title ID or offer base deletion. The format-3 cache forces a rescan.
Small packages display KB/MB. See `docs/DLC-TYPE-FIX.md` for validation and limits.

### Live DLC status

The Updates and DLC screen shows live per-content-ID installation status, a
Refresh action, and Install missing DLC. Status uses an optional native service;
unavailable, failed, busy or stale checks remain Unknown. See
`docs/INSTALLED-DLC.md` for limits, tests and the console validation steps.

### Extracted folder-game correction

Extracted games nested in collection folders are discovered individually (up to
12 folder levels / 4096 directories). Identity, displayed path and size refer to
the actual folder holding `sce_sys`; copy planning uses that same source.
The format-4 cache discards sizes previously measured from collection folders.
See `docs/FOLDER-GAME-FIX.md`.

### SMB folder-copy stability

SMB extracted-game copies now use one persistent helper sign-in across both
small and large files. Connection-limit errors receive a 30-second cooldown.
PKG installation and WebDAV settings are unchanged. See
`docs/SMB-FOLDER-STABILITY.md` for retry and resume behavior.

### NASBridge Plus 0.8.1: name and Media category

The app title, in-app display text and installer notifications now say NASBridge
Plus. Release builds produce `NASBridge-Plus-0.8.1.elf`. The title ID and saved-data
paths remain the same for in-place updates. The descriptor requests Media placement
(`applicationCategoryType` 65536, badge 1, launchActivity intent, no amm block). This name/Media change
still needs console validation; an existing registered tile can retain cached name
or category. See `docs/PLUS-MEDIA-UPGRADE.md` before migrating an existing tile.
