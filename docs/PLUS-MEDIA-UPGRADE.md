# NASBridge Plus name and Media-tab upgrade

Version 0.8.1 changes the displayed name to NASBridge Plus and the release ELF
to `NASBridge-Plus-0.8.1.elf`. It keeps `LAPY62737`, the content ID and existing
settings/cache/queue paths. It therefore updates the current app instead of
creating a second app with a separate save directory.

The initial Media metadata build failed to launch on the tester's PS5 with
CE-100022-5. The corrective build retains category 65536, restores badge 1 and
the launchActivity intent, and removes the amm memory block. This follows a
[native Media launch compatibility report](https://github.com/Darkatek7/ProsperoSunshine/blob/main/CLAUDE.md)
that identifies the same error with amm present. This is a targeted compatibility
fix, not yet a console-verified resolution for NASBridge Plus.
The installer refreshes this app's cached descriptor in an existing
`/user/appmeta/LAPY62737` directory, then asks ShadowMountPlus to scan as before.
Other titles' cached descriptors are not changed. No application databases are edited.

The PS5 stores registered names and categories separately from source metadata.
Refreshing files and requesting a scan is not proof that an existing tile moved.
This build needs a console test for both Media placement and launch behavior.

## Apply the update

1. Upload the update's visible folders/files to the existing repository and commit.
2. Replace `.github/workflows/release.yml` with the supplied updated workflow.
   If dragging `.github` is rejected as hidden, open that file on GitHub, select
   Edit, replace its contents, and commit. The separate workflow file in the
   deliverables has the exact same contents.
3. Run Actions → Release → Run workflow on main. The manual run builds an artifact
   without publishing. Download `NASBridge-Plus-0.8.1.elf` from the successful run.
4. Close NASBridge completely and load the new ELF through the existing loader.
5. Let the normal scan finish, then check Media and launch NASBridge Plus.

If the tile remains in Games, do not repeatedly reinstall or delete your settings.
The category may be cached in the PS5's application databases. A separate,
one-time registration/category refresh is needed on that console. An existing
utility such as [PS5 TabShifter](https://github.com/xvvulcanvx/PS5-TabShifter)
documents moving existing tiles; this release does not bundle it or claim that
its migration has been tested with this app. Change only NASBridge's tile if
using such a tool. Report whether the name/category updated and whether launch works.

## Publish release notes

After validating the build, use tag `v0.8.1`. The Release workflow uses
`docs/RELEASE-NOTES-v0.8.1.md` for the release description and appends installation
instructions. `CHANGELOG.md` contains the same cumulative Plus changes.
Until the Media change is tested, keep its validation note in the description.
