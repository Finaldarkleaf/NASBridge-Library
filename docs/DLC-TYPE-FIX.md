# DLC grouping correction

This update addresses the screenshot reporting "Package type unknown - not
grouped" and incorrectly offering "Delete from PS5" for an Avatar DLC package.

## What changed

- Recognize additional PS5 package-type signals when the text category is absent:
  CNT type, patch flags, delta/PlayGo entries, LIH wrappers and standard app fields.
- Normalize supported PS4 categories and PS5 `addcont`/string application categories.
- Unknown packages cannot match the installed base by title ID. The page action
  and final confirmation handler both refuse base deletion for non-base packages.
- Rebuild the library cache automatically (format 3), avoiding stale classifications.
- Display small package sizes in KB or MB rather than rounding them to 0.0 GB.
- Add package-reader tests to the existing GitHub build/test workflow via `ps5.mk`.

The format signals were cross-checked against the primary implementation in
[PKG Manager's parser](https://github.com/itsPLK/ps5-pkg-manager/blob/main/src/pkg_parser.c)
and its [architecture notes](https://github.com/itsPLK/ps5-pkg-manager/blob/main/ARCHITECTURE.md#7-package-parser--metadata-engine-pkg_parserc).
This is an independent implementation of those detection rules. Unlike that
parser's default-base fallback, unsupported combinations remain unknown here.

Header-based classification is a heuristic. The user's actual DLC bytes have
not been inspected; the screenshot alone does not establish the CNT type or
metadata fields of that file. A real rescan is necessary to confirm grouping.
Grouping still requires a unique recognized base package on the share, matching
title ID and publisher/region prefix. Multiple base copies remain ambiguous.

## Validation

- 28 catalogue checks passed (discovery, matching, selection and ordering).
- 36 package-reader checks passed using synthetic FIH/LIH headers and metadata.
  These compile the production `pkg.cpp`, `json_scan.cpp` and the unchanged
  `read_param_json` implementation, rather than substituting a fake reader.
- Native compilation used C++17 with high warnings and warnings treated as errors.
- The preceding version was successfully built on GitHub and run on the user's
  PS5. This correction still needs a new GitHub build and console test. No new
  ELF is included in the update ZIP.

## Apply through GitHub's website

1. Extract `nasbridge-dlc-fix-upload.zip`.
2. In the existing repository, choose **Add file → Upload files**.
3. Drag the extracted `app`, `tests`, `docs` folders and the loose `ps5.mk` and
   `README.md` files onto the upload page. Upload the contents, not the enclosing
   ZIP folder. These overwrite the matching paths and add the new files.
4. Commit directly to `main`.
5. Run **Actions → Release → Run workflow**, selecting `main`.
6. Download the new artifact, close NASBridge, and update it using the new ELF.
7. Allow the automatic rescan to finish. Open Avatar's base entry and inspect
   **Updates and DLC**. Unsupported packages should remain unclassified, with
   installation available but no inferred installed-base status or delete action.

No `.github` file needs to be uploaded again. Keep the existing Release workflow.
