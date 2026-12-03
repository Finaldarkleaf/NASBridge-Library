# Extracted folder-game size correction

The Lost Ruins screenshot shows 1528.6 GB and a source of `/PS5PKG/PS5`, while
Windows shows 1,314,890,385 bytes for its actual extracted game folder. The
previous scanner used one entry per outer folder, selected the first nested
`sce_sys` for metadata, and measured the entire outer folder for its size.
Copy planning already selected the narrower source in most cases, so the size
preflight could incorrectly block a small copy. Collection folders could also
hide sibling extracted games.

## Changes

- Discover every extracted game root independently, identified by its own
  immediate `sce_sys` directory. The recursive scan uses the existing package
  scan bounds of 12 directory levels / 4096 directories and reports incomplete scans.
- Use the real relative root for the library/cache identity and source display.
- Measure only the folder selected for copying, excluding sibling games and
  unrelated packages in the collection. Archives retain their existing exclusions.
- Read the root's own metadata, so nested patch metadata cannot replace a game's
  title just because its cover is missing.
- Use a basename for newly discovered nested copy destinations; retain old flat
  entry names for queue compatibility.
- Bump the library cache to format 4 so the incorrect saved sizes are discarded.
- Keep existing image-wrapper selection for collections without extracted games.
  Image and PKG selection inside mixed collections otherwise retains the earlier
  folder-game precedence. Native PKG/DLC grouping and status behavior is unchanged.

For the reported Lost Ruins byte count, the display should be about **1.3 GB**.
Windows's 1.22 GB figure uses binary units; NASBridge uses decimal GB.
There is no need to move or rename the server's folders.

## Validation and update

17 native checks passed for collection discovery, sibling separation, exact
source roots, destination names, depth/folder bounds and cancellation. The Linux
WebDAV integration fixture now reproduces `PS5/notpkg/<game>` with a larger
sibling game and asserts the exact measured byte count. The SMB fixture checks
the new recursive identities. These integration suites and the full app build
still need to run in GitHub Actions; this correction has not been tested on a PS5.

Extract the update ZIP, upload its contents (`app`, `tests`, `docs`, `ps5.mk` and
`README.md`) to the existing GitHub repository, commit to main, and run the
existing Release workflow. No `.github` upload is needed. Close NASBridge before
updating with the new ELF. Let the automatic fresh scan and size measurement
finish. Open Lost Ruins and verify its own path, approximately 1.3 GB size and an
available copy action. Old queued folder copies should be removed and re-added
if they were created from the earlier collection-level entries.
