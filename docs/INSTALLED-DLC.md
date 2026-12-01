# Installed DLC status

## Behavior

The Updates and DLC screen now checks each DLC by its full 36-character content
ID and shows **Installed**, **Not installed**, or **Unknown**, plus totals.
Checks run on a background thread every five seconds while the list is open.
Closing the list stops polling. Nothing is saved as a permanent installed flag.

- **Refresh DLC status** discards previous results and requests a fresh check.
- **Install missing DLC** queues only fresh, confirmed absent DLC, skips installed
  and unknown items, and deduplicates identical content IDs. It does not queue
  the base or an update. A message reports unknown items skipped.
- Existing selected/all/everything actions retain their behavior and can reinstall
  DLC. Update installation/version status is outside this change.

The existing copy helper performs a read-only native AppInstUtil query. Its status
function is resolved optionally from the module already linked into the helper;
there is no new mandatory firmware import. An older helper, unavailable export,
initialization failure, query error, malformed content ID or response, incomplete
reply, failed credential read or active installation yields Unknown. Intermediate
native states are Unknown. A successful native state 4 is Installed; state 0 is
Not installed. The wire protocol normalizes these to 1/0/-1.

Reference: [Kraken Mount's PS5 installation design](https://github.com/quer3q/kraken-mount/blob/main/DESIGN.md)
documents completed DLC state 4. PKG Manager's implementation uses a different
installed value; this build follows the PS5-specific state-4 reference and does
not treat state 1 as complete. The optional symbol is not present in the pinned
[SDK stub list](https://github.com/ps5-payload-dev/sdk/blob/f5d40f02770e9b0001dd9e18056eca70b3da8b40/sce_stubs/libSceAppInstUtil.c),
so lookup failure deliberately leaves status Unknown instead of breaking helper startup.

Results expire after 15 seconds and are cleared on opening another game's list,
manual refresh and installation-queue changes. Old in-flight results cannot
overwrite a newer game's status. Status queries are skipped while this helper
is serving an install, including its final serving period. They cannot detect
another tool's concurrent actions atomically.

This does not read the installed-DLC database or infer status from folders.
If the optional native function is unavailable, the labels can all remain Unknown
and Install missing DLC will queue nothing. Manual installation still works.
The native call and state interpretation require confirmation on the user's PS5.
No status check changes or deletes installed content or source packages.

## Validation

117 checks passed locally:

- 28 catalogue and 36 package-reader regression checks.
- 29 identifier, status-response, expiry and missing-selection checks.
- 17 production helper query/control-flow checks (including unavailable exports,
  initialization failure, intermediate states, credential restoration and busy installs).
- 7 background watcher refresh/cancellation checks. On Windows these use a small
  thread adapter; GitHub runs the same production watcher with POSIX threads.

The helper logic tests extract the exact production C functions and use fake
system calls. They do not call a PS5. Six socket-level helper checks are included
in `make test` for GitHub, but have not been run locally. The full new app build,
rendering and console checks are pending; the preceding grouping build was
confirmed working on the user's PS5.

## Update

Extract the upload ZIP and upload its contents (`app`, `tools`, `tests`, `docs`,
`ps5.mk` and `README.md`) to the existing repository. Commit to main and run the
existing Release workflow. No `.github` changes are required. Close NASBridge
before loading the newly built ELF.

On the PS5, open a game's Updates and DLC list and allow the status query to
finish. Compare a known installed DLC with a known absent one, then test Refresh
and Install missing DLC. Installed should mean confirmed by the service, not
merely sent to the installer. If status remains Unknown, report that result so
the firmware-specific service behavior can be investigated without guessing.
