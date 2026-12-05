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
