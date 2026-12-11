# Changelog

## Unreleased

- Added Transfer History with saved outcomes, failure reasons, and retry for the stopped queue item.
- New name, **NASBridge Library**, and a distinct Games-tab icon. The app keeps its existing title ID and settings paths.
- Updated README download instructions to point to the current published release.

## NASBridge Plus 0.9.0

- Added independent PS4/PS5 and Installed cover badges.
- Added PS4/PS5 filters, title/title-ID search, and size sorting.
- Queue ETA stays hidden when any queued size is unknown.
- Compare exact bytes in the existing storage preflight and keep concrete
  warnings visible for packages. The PS5 still picks the install location.
- Reuse cached covers by NAS entry when refreshing large libraries.
- Added a local catalog-version check and refresh tool. No auto-publication.
- NASBridge Plus stays in the Games tab.

# NASBridge Plus 0.8.5

This release combines the improvements developed since public version 0.8.1.

## Updates and DLC

- Separate **Updates** and **DLC** views, preserving selections when switching.
- **Select all DLC**, **Clear selection**, and selected package counts and sizes.
- Shorter package names and natural number sorting: DLC 1, 2, 3 ... 10.
- Equivalent package copies share one row with a copy count and browsable NAS locations.
- Batch installation queues matching copies only once, including when another
  copy is already queued. Different versions and sizes remain separate.
- **Checking...** during status refresh, instead of temporarily displaying all
  DLC as Unknown.

## Installation review

- Review package count and total transfer size before installation.
- See package names, types, versions and sizes in queue order; browse long lists
  with Left/Right.
- Duplicate copies and already-queued packages are excluded from the preview.
- Cancel is selected by default. Confirmation rechecks the queue and available
  storage; changed package lists or totals require a fresh review.
- Clearer reinstall guidance and corrected singular/plural wording.

## Compatibility and limitations

- The app remains in the **Games tab**, retaining its identity and saved settings.
- Selection controls, duplicate grouping, single-copy installation, the Checking
  status transition and review-list scrolling have been confirmed on the tester's PS5.
- Natural sorting is locally tested; the final 0.8.5 build still needs a console check.
- Duplicate matching compares content ID, title ID, type, version and known file
  size. It does not compare file hashes or prove byte-for-byte equality.
- Unconfirmed DLC status remains Unknown; Install missing DLC skips those results.
- Installed update versions and DLC compatibility are not verified.
- Transfer size may differ from final installed space. Included installed DLC
  will be reinstalled. Interrupted folder copies retain completed files, but a
  partial file may restart.

## Credits

Based on [PSBrew's NASBridge](https://github.com/PSBrew/nasbridge) and the
[original NASBridge contributors](https://github.com/J7mbo/nasbridge-ps5).
Original credits, third-party notices and GPL-3.0-or-later licensing are preserved.

# NASBridge Plus 0.8.4

- Installation review now lists the actual pending package names, types (base
  game, update or DLC), versions and transfer sizes in queue order.
- Browse long batches with Left/Right; the list shows five packages at a time.
  Up/Down still chooses Cancel or Confirm; Circle cancels without enqueueing.
- Correct singular/plural wording for one package in the review and selection summary.
- Keeps the Games launch profile, duplicate filtering, storage rechecks and DLC
  Checking status behavior from the previous version.

Local menu tests pass. Full GitHub build and console validation of this review
layout remain pending. Duplicate grouping and single-copy installation were
confirmed on the tester's PS5 in the preceding build.

# NASBridge Plus 0.8.3

- Show **Checking...** while a DLC status request is pending or running. Unknown
  remains the result for unavailable, failed or unconfirmed checks.
- Review installation before queueing selected items, all DLC, everything, or
  confirmed missing DLC. The preview shows package count and total PKG transfer
  size after duplicate copies and already-queued packages are excluded.
- Cancel is selected initially. Circle returns to the package menu without
  enqueueing. Confirm installation rechecks package selection, queue and storage.
- If the pending package list or total size changes, a new preview is required.
- The review explains that included installed DLC will be reinstalled and that
  transfer size can differ from final installed space. Missing-DLC batches show
  how many unknown results were skipped.
- Correct singular wording when one package is queued.

The existing app identity, settings and Games launch profile are retained.
Local menu and status-watcher checks pass; the full GitHub build and PS5 review
screen/status-refresh test remain pending. Duplicate-copy handling still needs
console validation with duplicate PKG files on the NAS.

# NASBridge Plus 0.8.2

## Added

- Separate Updates and DLC views. Press Left/Right while focused on an action
  to switch views; your selections are kept.
- Select all DLC and Clear selection controls. Clearing resets both views.
- A selected-package count and size summary before installing selected items.
- Shorter package names when a repeated game prefix or type suffix can be removed safely.
- Metadata-equivalent package copies share one row with a copy count. Focus the
  row and press Left/Right to inspect the NAS locations. Viewing a location does
  not select that file as a preferred source.
- Batch installation skips equivalent copies, including copies already queued
  from another NAS path. Different versions and different sizes remain separate.

## Matching and compatibility

- Copy grouping requires identical full content ID, title ID, category, version
  and known nonzero file size. This is metadata matching, not a hash/integrity
  check or proof that the files are byte-identical. No NAS files are changed.
- Only one update can be selected. Install everything still requires an update
  choice when matching updates exist; Select all DLC does not choose an update.
- The size summary describes the explicit selection. Install all DLC, Install
  everything and Install missing DLC use their own batch rules and retain the
  existing storage checks before enqueueing.
- The app retains the Games launch profile and existing app/settings identity.
- Unconfirmed DLC status stays Unknown; Install missing DLC skips unknown results.
- Installed update versions and DLC compatibility are not verified.
- This menu update passes local host checks. Full GitHub build, controller layout
  and batch installation still require console validation.

Based on [PSBrew's NASBridge](https://github.com/PSBrew/nasbridge) and the
[original contributors](https://github.com/J7mbo/nasbridge-ps5).
Original credits and GPL-3.0-or-later licensing are preserved.

## 0.8.1

Introduced per-game updates/DLC, batch installation, DLC status checks, recursive
package discovery, folder-game identity/size fixes, SMB folder-copy stability
and NASBridge Plus branding. Confirmed working on the tester's PS5 using the Games tab.
Media placement was reverted following launch failures.
