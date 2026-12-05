# NASBridge Plus 0.8.6

- PKG details now show **PS5-managed storage**, explaining that installation
  location follows the PS5 settings instead of claiming Internal storage.
- Remove the misleading internal-storage free-space estimate from the idle
  PKG installation panel.
- Rename the PKG destination selector to **Download destination**. Folder-game
  destination labels are unchanged.

This changes display text only. The installer request, queue destination
bookkeeping and existing storage preflight checks are unchanged. In particular,
those checks still use internal storage for PKG installs; this update does not
query the system's actual selected installation drive.

The full GitHub build and on-console label/layout check remain pending.
