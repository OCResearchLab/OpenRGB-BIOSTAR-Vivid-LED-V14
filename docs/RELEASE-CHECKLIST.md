# Public release gate

- [x] DEV-05 hardware validation reported on A620MP-E PRO.
- [x] GPL v2 license text included and project notice added.
- [x] Initial third-party component inventory documented.
- [x] RC1 and RC2 CI build and unit tests.
- [x] RC2 general hardware operation reported working.
- [ ] Explicit RC2 packaged startup and cold boot regression.
- [x] Independent rebuild from extracted FullSource (build #7, commit 0fb2bc0b).
- [ ] Check repository history for proprietary material, secrets and personal identifiers.
- [ ] Verify file-level upstream license grants and compatibility with actual Qt and other dependencies.
- [x] Inventory build #7 runtime binaries and verify both archive hashes; see BINARY-AUDIT.md.
- [x] Match nine prebuilt runtime files against pinned upstream tree.
- [ ] Verify original dependency releases, exact source and distribution rights (including static dependencies and DirectX).
- [ ] Obtain applicable full licenses, notices and corresponding source (including dependencies as required).
- [ ] Package complete corresponding source for exact binary, including build/install scripts and any required interface definitions; publish equivalent access alongside binary.
- [x] RC2 immutable revisions and archive SHA256 checksums generated; final release hashes still required.
- [ ] Verify redistribution rights and runtime dependency obligations.
- [ ] Authorize visibility change and release publication.
- [ ] Prepare upstream merge request separately.

Until these gates pass, do not publish binary artifacts as a compliant stable release.
