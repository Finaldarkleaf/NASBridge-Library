# Changelog

# NASBridge Plus 0.8.1

The first NASBridge Plus release, based on NASBridge 0.8.0-beta.20. This fork
focuses on organizing game packages, managing updates and DLC, and making
extracted-game transfers more reliable.

## Added

- **Per-game updates and DLC:** matching packages appear inside the game's detail
  page, keeping the main library focused on base games.
- **Flexible installation:** select one update and individual DLC, install all
  DLC, or queue the base game, selected update and DLC with Install everything.
- **DLC status checks:** show Installed, Not installed or Unknown using each DLC's
  full content ID. Includes Refresh DLC status and Install missing DLC.
- **Recursive package discovery:** scan existing game and DLC subfolders without
  requiring a flat library. Unknown or ambiguous packages remain separate.
- **NASBridge Plus branding:** updated app name, loading-screen text, installer
  notifications, release filenames and release-page titles.
- **Media-category metadata:** the app now requests placement in the PS5's Media tab.

## Fixed

- Improved PS5 base, update and DLC detection when packages omit a text category.
- Prevented unknown packages and add-ons from inheriting the base game's installed
  status or offering an action that could delete that base game.
- Fixed extracted games being identified as their enclosing collection folder,
  hiding sibling games and displaying the collection's total size.
- Measure and copy the actual extracted-game folder; refresh cached sizes.
- Fixed SMB folder-transfer instability by reusing one connection across small
  and large files. Connection-limit errors now receive a longer, bounded retry delay.
- Allow same-named PKG files in different folders to have distinct install queue identities.
- Display small package sizes in KB or MB instead of rounding them to 0.0 GB.

## Upgrade notes and known limitations

- The app retains its existing title ID and saved-data locations for in-place updates.
- Corrected Media launch metadata after a tester reported CE-100022-5:
  removed the amm block while retaining the build-required Media badge 2
  and omitting gameIntent. This
  corrective build still requires console validation.
- Existing PS5 tiles may retain a cached name or category until refreshed or
  re-registered. **Media placement and this branding update still need console validation.**
- Installed DLC detection, grouping, installation and the SMB folder-transfer fix
  were reported working on the tester's PS5. Uninstalled DLC can still show
  Unknown. Install missing DLC skips unknown results rather than assuming absence.
- Installed update versions and DLC compatibility are not verified. Matching
  requires a unique recognized base package and consistent identifiers.
- A partly copied file may restart from its beginning when an SMB folder copy
  resumes; completed files are retained.

## Credits

Based on [PSBrew's NASBridge](https://github.com/PSBrew/nasbridge) and the work of
the [original NASBridge contributors](https://github.com/J7mbo/nasbridge-ps5).
Original credits, third-party notices and the GPL-3.0-or-later license are preserved.
