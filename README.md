# NASBridge Library for PS5

Browse your NAS game library on PS5, install packages, and manage updates and DLC from each game’s page. Supports **SMB** and **WebDAV**, with a controller-friendly interface and an installation/copy queue.

NASBridge Library (formerly NASBridge Plus by Finaldarkleaf) is an independent fork based on [PSBrew’s NASBridge 0.8.0-beta.20](https://github.com/PSBrew/nasbridge), building on the work of the [original NASBridge contributors](https://github.com/J7mbo/nasbridge-ps5). Original credits and licenses are preserved.

**PS5 · Games tab**

Launching from Games, package grouping, installation, installed-DLC detection, duplicate handling, natural sorting, installation review, and the SMB folder-transfer fix have been confirmed working on the tester’s PS5. This does not imply testing on every firmware or NAS configuration.

[Download the latest release](https://github.com/Finaldarkleaf/NASBridge-Library/releases/latest) · [Changelog](CHANGELOG.md)

## Features

- **Browse your NAS:** display game covers, names, package versions and sizes over SMB or WebDAV.
- **Uncompressed `.ffpkg` support:** raw UFS2 images are read directly, alongside `.exfat` and `.ffpfsc`.
- **Per-game updates and DLC:** matching packages appear inside the base game’s **Updates and DLC** menu.
- **Separate views:** switch between Updates and DLC without losing your selections.
- **Flexible installation:** select one update and individual DLC, install all DLC, install confirmed missing DLC, or install everything.
- **Selection controls:** Select all DLC, Clear selection, and selected package counts and sizes.
- **DLC status checks:** display Installed, Not installed or Unknown, with **Checking…** while refreshing.
- **Duplicate handling:** matching copies share one row with a copy count and browsable NAS locations. Batch installation queues matching copies only once.
- **Natural sorting:** numbered titles appear as DLC 1, 2, 3 … 10.
- **Installation review:** check package names, types, versions and transfer sizes before confirming.
- **Recursive discovery:** find packages and extracted games in nested folders.
- **Folder-game transfers:** copy the actual game folder, with corrected size detection and persistent SMB connections.
- **Queue management:** reorder, pause and resume supported transfers.
- **External destinations:** copy supported games to connected external drives.
- **Read-only NAS access:** installing or deleting through the app does not modify the files on your NAS.

## Library controls

- **L2 / R2:** switch between All, Not installed, Installed, PS4 and PS5.
- **Square:** search by title or title ID. Submit an empty search to clear it.
- **R1:** cycle Title order, Largest first and Smallest first. Unknown sizes stay at the end of size sorts.
- Platform (PS4 or PS5) and Installed are independent badges. An unrecognized or missing title ID leaves the platform badge blank.

The PS5 still chooses the package install destination. The preflight check uses internal storage figures, and download size can differ from the final installed size.

For release maintenance, `python3 tools/check_catalog.py` checks that the
catalog matches `VERSION`. Add `--write` when preparing a stable release to
refresh the catalog locally. This does not upload or publish anything.

### Transfer History

Open the Queue and press **R1** to switch to History. It keeps the latest 30
attempts on this PS5, including copies, package handoffs, and stopped attempts
with their reported reasons. **Sent to PS5** records a handoff, not confirmation
of an installed package.

Press **Cross** on a retryable row to resume the matching item at the front of
the stopped queue. This resumes the existing queue; it does not add a duplicate
or rebuild a job that was removed. Use **Circle** or **R1** to go back.

## Screenshots

These screenshots show the console-tested **0.8.1 interface**. Version 0.8.5 adds separate Updates/DLC views, duplicate handling, selection totals and a detailed installation review.

### Game library

![NASBridge Library library with installation filters, game covers and package sizes](docs/screenshots/plus-library.png)

Browse base games using the All, Not installed and Installed filters. Matching updates and DLC are grouped inside each game’s page.

### Game details

![Game details with the Updates and DLC button selected](docs/screenshots/plus-game-details.png)

Open **Updates and DLC** from a matching base game’s details page.

### Updates, DLC and installation status

![Updates and DLC menu showing batch installation options and installed add-ons](docs/screenshots/plus-updates-dlc.png)

Select packages individually, install all DLC, or queue everything. The status summary and individual rows show which matching DLC the console confirms as installed.

## Requirements

- A jailbroken PS5 with an **ELF loader on port 9021**, such as etaHEN, elfldr or a compatible alternative. The app also uses the loader to start its helper payloads.
- **ShadowMountPlus 1.7beta6-fix2 or newer** for the documented installation and home-screen workflow.
- A NAS or computer sharing your games over **SMB 2 or newer** or **WebDAV**.
- For fake PKG installation, a jailbreak environment that supports those packages.
- Only for building locally: Docker and `make` in a compatible development environment. GitHub Actions can also build the release ELF.

The upstream README reports firmware 13.60 testing. Plus features have been tested on a PS5, but compatibility with every firmware, loader and NAS configuration has not been verified.

## Install

1. Install and run a compatible version of [ShadowMountPlus](https://github.com/drakmor/ShadowMountPlus/releases).
2. Download the `.elf` asset from the [latest release](https://github.com/Finaldarkleaf/NASBridge-Library/releases/latest).
3. Send the ELF to your PS5’s loader on port **9021**, using a payload sender such as [ps5upload](https://github.com/phantomptr/ps5upload).
4. Wait for the installation notification and the normal ShadowMountPlus scan.
5. Open **NASBridge Library** from the PS5’s **Games tab**.

From a Mac or Linux terminal, a compatible `nc` command can also send the ELF:

```sh
nc -w 5 192.168.1.123 9021 < "DOWNLOADED-FILE.elf"
```

Replace `192.168.1.123` with your PS5’s IP address and `DOWNLOADED-FILE.elf` with the downloaded filename.

### Updating

Close the app completely before updating. Earlier releases and the current Payload Manager entry may still be named NASBridge Plus.

The installer updates the existing app. Its title ID and saved-data locations are retained, preserving your connection settings.

### Removing the app

Delete `/data/homebrew/LAPY62737`, then remove NASBridge Library’s tile from the home screen.

Remove the folder first: ShadowMountPlus can rediscover a tile whose app folder remains.

## Connect your NAS

1. Open NASBridge Library.
2. Press **Options** to open Settings.
3. Enter your NAS address and connection details.
4. Use the folder browser to select your games folder.
5. Run **Test connection**, then return to the library.

### SMB

Enable SMB on your NAS or computer and give your account read access to the games share.

Enter the NAS’s IPv4 address, username and password. The first part of the selected path is the share name. For example:

```text
/PS5PKG/PS5
```

Here, `PS5PKG` is the share and `PS5` is a folder inside it.

Use an authenticated account for setup. Guest access is not a confirmed working configuration.

### WebDAV

Enable a WebDAV service on your NAS or computer, then enter its address, port and credentials.

For example, Synology’s WebDAV Server commonly uses port `5005` for HTTP. Use the settings configured on your own server.

## Organize your games

You do not need to flatten your library. Packages and extracted games can be discovered in nested folders, within the scan limits.

| Content | Example |
| --- | --- |
| Extracted game folder | `Games/Astro Bot/sce_sys/...` |
| Nested extracted game | `Games/Astro Bot/dump/PPSA01234-app/sce_sys/...` |
| Base package | `Games/Example Game/Base Game/base.pkg` |
| Update package | `Games/Example Game/Updates/update.pkg` |
| DLC package | `Games/Example Game/DLC/bonus.pkg` |
| `.exfat` image | `Games/Example Game.exfat` |
| Uncompressed `.ffpkg` image | `Games/Example Game.ffpkg` |
| Compressed `.ffpfsc` image | `Games/Example Game.ffpfsc` |

Folder names such as `Base Game`, `Updates` and `DLC` are organizational suggestions. **Package metadata determines type and grouping**, rather than the folder name alone.

Package scanning is bounded to **12 folder levels and 4096 folders per scan**. Hidden entries and `sce_sys` directories are skipped during package discovery. Listing failures or scan limits can produce a warning.

Unknown packages and ambiguous matches remain separate library entries.

## Install games, updates and DLC

Open a game from the library:

- For a **PKG**, use **Install on PS5**.
- For an **extracted folder or supported image**, use its copy/download action.
- Open **Updates and DLC** to manage packages matched to that base game.

### Updates and DLC controls

- **Up/Down:** move between actions and packages.
- **Left/Right on an action:** switch between Updates and DLC views.
- **Left/Right on a package:** inspect its available copy locations.
- **Cross on a package:** select or deselect it.
- **Circle:** return to the game page.

Selections are preserved when switching views. Only one update can be selected at a time.

### Installation options

| Action | Behavior |
| --- | --- |
| Install selected update / DLC | Queue the update and DLC you selected. |
| Install all DLC | Queue all matching DLC, excluding equivalent duplicates and already-queued packages. |
| Install everything | Queue the base game if needed, the selected update and all matching DLC. If updates exist, choose one first. |
| Install missing DLC | Queue only DLC confirmed as not installed. Installed and Unknown results are skipped. |
| Refresh DLC status | Request a fresh installation-status check. |
| Select all DLC | Select every DLC without automatically choosing an update. |
| Clear selection | Clear selections in both views. |

**Install all DLC** and **Install everything** use their own batch rules, rather than only the manually checked DLC.

### Review installation

Before packages enter the queue, the review screen shows:

- Package count and total transfer size.
- Package names, types, versions and individual sizes.
- Guidance about duplicate copies and reinstalling installed DLC.

Use **Left/Right** to browse longer lists. Use **Up/Down** to choose Cancel or Confirm installation.

**Cancel is selected by default.** Circle also cancels without adding packages.

Confirmation rechecks the pending packages and storage. If the package list or total size changes, the app requires a fresh review.

The displayed size is the **PKG transfer size**; final installed space may differ. Installed DLC included in a batch will be reinstalled.

## Understand DLC status

| Status | Meaning |
| --- | --- |
| Checking… | A status request is pending or running. |
| Installed | The console confirmed that content ID is installed. |
| Not installed | The console confirmed that it is missing. |
| Unknown | The app could not confirm its installation status. |

**Unknown does not mean Not installed.** Missing DLC can show Unknown on configurations where the check cannot establish absence.

You can select an Unknown DLC manually to install it. **Install missing DLC** leaves unknown results alone.

Starting an installation triggers a new status check. Checking should change to a result once the request completes; a failed or unavailable check can remain Unknown.

## Duplicate packages

Copies with matching full content ID, title ID, package type, version and known nonzero file size share one menu row.

- The row shows a copy count, such as **2 copies**.
- Focus it and use Left/Right to inspect its NAS locations.
- Batch installation queues an equivalent copy only once.
- Different versions and sizes remain separate.
- Viewing a location does not select that file as a preferred installation source.

This compares metadata, **not file hashes**. It does not prove that two packages have identical contents, and it does not delete or change either copy on your NAS.

## Transfers and storage

### Folder games

The app copies the actual game folder containing `sce_sys`. SMB folder transfers use one persistent helper connection across small and large files to avoid repeated sign-ins.

Completed files are retained after an interruption. A partially copied file may restart from its beginning when the transfer resumes.

Large folder sizes are measured by listing their contents. Libraries containing many files can take time to measure.

### PKG installation

Packages are handed to the PS5’s installer and served from the NAS as requested, rather than keeping a separate downloaded PKG copy on the PS5.

PKG installations cannot pause like folder copies: pausing stops the installation, and resuming starts it again. Closing NASBridge Library does not necessarily stop a package installation already handled by the system installer.

### Images

Supported `.exfat` and uncompressed `.ffpkg` images can be discovered without downloading the entire image first.

Compressed `.ffpfsc` images remain compressed when copied. Mounting support depends on ShadowMountPlus and remains experimental.

### External drives

Supported copies can use connected external drives as a destination. Games go into the drive’s `homebrew` folder for ShadowMountPlus to discover.

An unplugged destination can pause a copy. Keep the destination connected while transferring.

### Deleting games

Deletion removes the PS5 copy and its home-screen entry. Files on your NAS are not touched.

Deleting folders containing many files can take time.

## Known limitations

- The app uses the **Games tab**. Media-tab support is postponed following launch failures during testing.
- Installed update versions and DLC compatibility are not verified.
- Grouping requires consistent package identifiers and a unique recognized base package.
- Unknown or ambiguous packages remain separate library entries.
- Unconfirmed DLC status remains Unknown.
- Duplicate matching does not verify file integrity.
- Transfer size can differ from final installed size.
- Interrupted folder copies retain completed files, but a partial file may restart.
- Compatibility varies with firmware, loader, jailbreak environment and NAS configuration.

## Building from source

The project uses a Docker-based toolchain.

| Command | Purpose |
| --- | --- |
| `make build` | Build the project into `out/`. |
| `make release` | Build `out/NASBridge-Library-<version>.elf`. |
| `make install PS5_HOST=<ip>` | Build and install to the PS5. |
| `make uninstall PS5_HOST=<ip>` | Remove the app using the project’s uninstall workflow. |
| `make test` | Run the project’s test suites. |
| `make snapshots` | Render UI snapshots. |
| `make shell` | Open a shell in the toolchain container. |
| `make clean` | Remove build output. |

To build with GitHub Actions, open **Actions → Release → Run workflow**. A successful manual run keeps the ELF as an artifact without publishing a release.

Version tags matching `VERSION`, such as `v0.8.5`, trigger the release-publishing workflow.

The toolchain pins its SDK and UI-kit dependencies. See the build files for the exact versions.

```text
app/        App screens, artwork and home-screen metadata
tools/      Installer, copy and delete helpers
tests/      Host and integration test suites
docs/       Screenshots, implementation notes and release notes
```

## Credits

- Based on [PSBrew’s NASBridge](https://github.com/PSBrew/nasbridge) and the work of the [original NASBridge contributors](https://github.com/J7mbo/nasbridge-ps5).
- UI built with **ps5-homebrew-ui** by BlackBearReloaded, including its OpenGL runtime, fonts and sound effects. Source is preserved in [J7mbo/ps5-homebrew-ui](https://github.com/J7mbo/ps5-homebrew-ui).
- Selection music includes an excerpt of “First Light” from the UI kit, Copyright © 2026 BlackBearReloaded.
- Built on the [PS5 payload SDK](https://github.com/ps5-payload-dev/sdk).
- SMB support uses [libsmb2](https://github.com/sahlberg/libsmb2) by Ronnie Sahlberg.
- Home-screen discovery is provided by [ShadowMountPlus](https://github.com/drakmor/ShadowMountPlus).

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for third-party copyrights and licenses.

## License

NASBridge Library is licensed under [GPL-3.0-or-later](LICENSE). Third-party components retain their own licenses.

NASBridge Library is an independent homebrew project and is not affiliated with or endorsed by Sony Interactive Entertainment.
