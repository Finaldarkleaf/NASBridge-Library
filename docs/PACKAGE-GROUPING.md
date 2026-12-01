# Per-game packages — custom source modification

## Status

Experimental source changes based on the uploaded `nasbridge-0.8.0-beta.20.zip`.
This is not an installable PS5 release. The preceding version built on GitHub and ran on the user's PS5. This correction still needs a new build and console test. The pinned interface library could not
be fetched in this development session; Docker and WSL are not installed.

28 catalogue and 36 reader native C++ checks passed for the shared discovery, matching, version sorting,
queue identity and package-selection code. Linux integration expectations have
been updated, but those suites have not been run here.

## Using the existing share

Keep the current game folders and their `DLC` subfolders. Configure SMB with
the sharing computer's current IPv4 address, port `445`, and games folder
`/PS5PKG` (or `/PS5PKG/PS5/Games` to scan a narrower location).
Blank credentials still attempt guest access; acceptance is server-dependent.
This modification does not alter SMB authentication.

Every discovered PKG has its own relative path identity. The scanner searches
up to 12 folder levels below the configured root and at most 4096 directories,
including the root. Hidden entries and `sce_sys` directories are skipped.
Unreadable folders or limits produce a visible "Package scan incomplete" tile.

Matching requires a recognized base package, a matching nonempty title ID,
consistent title IDs inside the content IDs, the same first seven content-ID
characters (publisher/region prefix), and exactly one base candidate. Updates
use `gp` categories and DLC uses `ac`/`al`. The reader also uses CNT types, patch entries and standard app fields when the
text category is absent; see `DLC-TYPE-FIX.md`. Unsupported metadata stays unknown. Filenames,
directory proximity and file size never establish a package relationship.

Matched additions are hidden from the cover grid and shown under the base's
**Updates and DLC** action. Packages with unknown metadata or no unique base
remain separate tiles. Matching is organizational, not a compatibility check.
Multiple copies of a base can intentionally prevent automatic grouping.

## Controls and installation

- Open the base game's detail page, then **Updates and DLC**.
- Use the D-pad to scroll and Cross to toggle a package. Updates are mutually
  exclusive. Nothing is preselected.
- **Install selected update / DLC** queues only checked items.
- **Install all DLC** queues every matching DLC package and no update or base.
- **Install everything** queues the base unless the installed-game list reports
  it already installed, then one selected update, then all matching DLC.
  If updates exist, explicitly choose one first.
- Circle returns to the game page. The existing queue shows individual transfer
  progress and failures; a failure stops the queue under its normal behavior.

Already-queued package paths are skipped. Package sizes are checked together
against known internal free space before enqueueing. This is an estimate based
on package bytes, not a guarantee about final installer space requirements.
Queue additions are not atomic: a later enqueue refusal reports the number
already added. Existing queue order is retained.

Installed DLC status is now queried when the native service supports it; see
`INSTALLED-DLC.md`. Installed update versions are not checked. Selecting
all DLC again can reinstall packages. Conflicting DLC variants are not deduplicated.
The inherited installer considers a package handed off once all bytes have
been served; the PS5 can still be unpacking afterward. Dependency completion
and final installation success are not verified by this modification. Console
testing must confirm the system handles consecutive base/update/DLC requests.
The NAS files are never modified. Add-on cancellation cannot authorize removing
the base game by its shared title ID.

The library cache changes to format version 3 and will be rebuilt. Connection
settings and the original ZIP are retained. Install queue names for new PKG
installs use a hash of the relative path, allowing files named `DLC.pkg` in
different directories to coexist. Existing saved queue entries keep their old names.

## Build and checks still required

On a Linux/macOS machine with Docker and make, from the source directory:

```sh
make test
make snapshots
make release
```

The shared standalone checks can also be compiled without the PS5 dependencies:

```sh
c++ -std=c++17 -Wall -Wextra -Werror tests/test_package_catalog.cpp -o test_package_catalog
./test_package_catalog
```

Before treating a build as ready, inspect the rendered screen and test on the
console: discovery from the existing share, base already installed, a selected
update, many DLC entries and scrolling, all-DLC queueing, duplicate filenames,
missing metadata, insufficient space, interrupted installations and queue
restoration. Confirm final installation success in the PS5's own interface.
Guest access and firmware/FPKG compatibility need testing on the user's setup.
