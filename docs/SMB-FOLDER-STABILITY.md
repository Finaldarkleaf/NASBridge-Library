# SMB folder-copy stability

The reported `0xc00000d0` session-setup error is the server refusing more
connections. PKG installation worked on the same share, while extracted games
repeatedly progressed and retried. Lowering parallelism did not resolve it.

Folder copies previously alternated between batches of sub-16-MB files and
separate large-file jobs. Each job could establish new SMB sessions. This change
sends all files of an SMB folder game through one batch worker, which keeps its
SMB session between files. It therefore removes size-boundary reconnects and
ignores the parallel file/stream settings for this specific transfer path.
PKG installation and WebDAV parallel copying retain their existing behavior.

Connection-limit responses now receive a cancellable 30-second cooldown, with
an explicit status message. Repeated limit failures are bounded even when a few
files completed between failures, and the original reason is retained in the
terminal error. This does not change the PC's connection limits or forcibly
disconnect any other client.

Completed folder files remain reusable on resume. The current batched file is
copied again from its start after interruption; this now also applies to large
files in SMB folder copies. Per-file streaming for PKGs and images is unchanged.
Progress includes bytes flowing within a large batched file, capped at the plan's
total size. Stability may trade some peak throughput for fewer sign-ins.

14 new native policy checks passed. Existing Samba integration tests include a
folder with both a 24-MB file and many small files and check byte-for-byte copies.
The full build and Samba integration suites must run through GitHub; this change
has not yet been tested against the user's sharing PC or PS5. It addresses the
connection churn in NASBridge, but cannot guarantee the server has capacity if
other clients or lingering sessions already occupy its limit.

Upload the extracted update ZIP contents (`app`, `tests`, `docs`, `ps5.mk` and
`README.md`) to the existing repository, commit to main, and run Release.
Close NASBridge before installing the new ELF. Resume the saved folder-copy
queue; completed files should be kept. If the limit persists even with the new
single-session path, pause the queue and restart the sharing PC when convenient
to clear old sessions, then retry. No server restart is performed by this patch.
