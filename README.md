# NASBridge Plus for PS5

Browse your NAS game library on PS5, install packages, and manage updates and DLC
from each game's page. Supports SMB and WebDAV shares, with a controller-friendly
interface and an installation/copy queue.

NASBridge Plus is a modified fork based on
[PSBrew's NASBridge 0.8.0-beta.20](https://github.com/PSBrew/nasbridge), building on
the work of the [original NASBridge contributors](https://github.com/J7mbo/nasbridge-ps5).
Original credits and licenses are preserved.

**0.8.5 release candidate · Games tab.** Launching in Games, package grouping,
installation, installed-DLC detection and the SMB folder-transfer fix have been
confirmed working on the tester's PS5. Media-tab support is postponed following
launch failures during testing.

[Download a release](https://github.com/Finaldarkleaf/NASBridge-Plus/releases)
· [Changelog](CHANGELOG.md)

## What's new in Plus

- **A cleaner library:** matching updates and DLC sit under their base game.
- **Per-game Updates and DLC menu:** choose one update and individual add-ons.
- **Batch installation:** Install all DLC, Install everything, or Install missing DLC.
  Install everything queues the base game first when needed, then the selected update
  and matching DLC.
- **DLC status checks:** see installed add-ons and refresh their status. Unconfirmed
  results stay Unknown; Install missing DLC skips those results.
- **Recursive discovery:** find packages and extracted games in nested folders.
- **Folder-game fixes:** correct game paths and sizes, plus more reliable SMB copies.

### 0.8.2 menu improvements

Updates and DLC now have separate views. Use Left/Right on an action to switch;
use Left/Right on a package to inspect its copy locations. Select all DLC,
Clear selection and the selected-size summary help prepare an installation.
Metadata-equivalent copies share one row and are queued once; different versions
and sizes stay separate. Copy matching does not verify file hashes.
See [0.8.2 notes](docs/RELEASE-NOTES-v0.8.2.md) for batch-size semantics and limits.
This menu update still needs a full GitHub build and console test.

### 0.8.3 installation review

Install actions first show a review screen with package count and total transfer
size, excluding duplicate copies and packages already queued. Cancel is selected
initially; confirming rechecks the batch and storage. Included installed DLC will
be reinstalled. DLC status rows display Checking... during refresh instead of
temporarily showing every add-on as Unknown. This update still needs console
validation. See [0.8.3 notes](docs/RELEASE-NOTES-v0.8.3.md).

### 0.8.5 release candidate

Natural number sorting now puts DLC 2 before DLC 10. This release combines the
menu, duplicate handling, status refresh and detailed installation review updates
since public 0.8.1. See [combined release notes](docs/RELEASE-NOTES-v0.8.5.md).
The final build still needs a console check before publication.

## Screenshots

The screenshots below show the console-tested 0.8.1 interface.


### Game library

![NASBridge Plus library with installed filters, game covers and package sizes](docs/screenshots/plus-library.png)

Browse base games with All, Not installed and Installed filters. Matching updates
and DLC are grouped inside the game's page instead of filling the library.

### Game details

![Game details with the Updates and DLC button selected](docs/screenshots/plus-game-details.png)

Open **Updates and DLC** from a matching base game's details page.

### Updates, DLC and installation status

![Updates and DLC menu showing batch installation options and 22 installed add-ons](docs/screenshots/plus-updates-dlc.png)

Select packages individually, install all DLC, or queue everything. The status
summary and individual rows show which matching DLC the console confirms installed.

## What it does

- **Browses your NAS over WebDAV or SMB**. Your games show up as a library with 
  their names, covers and
  sizes, read from each game's `sce_sys` folder. Game folders are found up to
  12 folder levels down, and `.exfat` and `.ffpfsc` images and `.pkg` packages
  are read without downloading them.
- **Copies games to the PS5.** Queue as many as you like. The queue can be
  reordered, paused and resumed, and it picks up where it left off if
  NASBridge or the PS5 restarts. Free space is checked before each game.
- **Also supports external drives plugged into the PS5 as a destination.**
  Games go in the drive's `homebrew` folder, where ShadowMountPlus finds them.
  Games on a drive show as installed while it's plugged in and disappear when
  it's unplugged. If the drive is unplugged mid-copy, the queue pauses and
  carries on by itself when it's plugged back in.
- **Transfers through helper payloads.** SMB folder games use one persistent
  connection across small and large files to avoid repeated sign-ins. Other
  transfer paths retain their connection settings.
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

The upstream README reports firmware 13.60 testing. The Plus tester has confirmed
the features listed above; this is not a claim of testing on every firmware.

## Install

1. Make sure you have ShadowMountPlus 1.7beta6-fix2 or newer, from its
   [releases](https://github.com/drakmor/ShadowMountPlus/releases).
2. Download `NASBridge-Plus-<version>.elf` from [Releases](https://github.com/Finaldarkleaf/NASBridge-Plus/releases),
   or the artifact from a successful **Actions** build.
3. Send it to the ELF loader the same way, with any payload sender, such as
   [ps5upload](https://github.com/phantomptr/ps5upload). From a Mac or Linux
   terminal, this works too:
   ```sh
   nc -w 5 192.168.1.123 9021 < NASBridge-Plus-0.8.5.elf   # your PS5's IP address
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
3. Open a game. Use **Install on PS5** for a package or the copy/download action
   for a folder game. Open **Updates and DLC** to select matching add-ons or an update.
4. Watch the queue for progress, speed and time left. Copied games are picked up
   by ShadowMountPlus; packages use the PS5's package installer.

Your NAS's games folder can hold:

| Layout | Example |
| --- | --- |
| A game folder | `Games/Astro Bot/sce_sys/...` |
| A game folder nested inside others (up to 12 levels) | `Games/Astro Bot/dump/PPSA01234-app/sce_sys/...` |
| An `.exfat` image, on its own or in a folder | `Games/Astro Bot.exfat` |
| A compressed `.ffpfsc` image (holding an `.exfat`, `.ffpkg` or `.ffpfs`), on its own or in a folder | `Games/Astro Bot.ffpfsc` |
| A game package (`.pkg`, PS5 or PS4), on its own or in a folder | `Games/Astro Bot.pkg` |

NASBridge only reads from your NAS. It never changes or deletes anything there.

## Good to know

- **Deleting big games takes a while.** The PS5 deletes files at around 200
  per second however it's asked, so a game of 50,000 files takes about four
  minutes. The game leaves the home screen at the start.
- **Copy speed depends on your NAS and network.** Folders with many small files
  can be slower. SMB folder copies use a single persistent connection regardless
  of the parallel-transfer settings. Completed files are retained after an
  interruption; a partially copied file may restart from the beginning.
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

## Known limitations

- Uninstalled DLC may show **Unknown**. **Install missing DLC** only queues DLC
  confirmed missing; unknown results can still be selected manually.
- Installed update versions and DLC compatibility are not verified. Matching
  requires consistent package identifiers and a unique recognized base package.
- Unknown or ambiguous packages remain separate library entries.
- An interrupted folder transfer keeps completed files, but the current partial
  file may restart. PKG installs follow the separate pause/resume behavior above.
- The app uses the **Games tab**. Media-tab support is not part of the working release.

Implementation and testing notes: [package grouping](docs/PACKAGE-GROUPING.md),
[DLC detection](docs/DLC-TYPE-FIX.md), [DLC status](docs/INSTALLED-DLC.md),
[folder discovery](docs/FOLDER-GAME-FIX.md), and
[SMB folder transfers](docs/SMB-FOLDER-STABILITY.md).
