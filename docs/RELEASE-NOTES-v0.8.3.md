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
