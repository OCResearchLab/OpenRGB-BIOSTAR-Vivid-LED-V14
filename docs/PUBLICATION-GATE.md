# Publication gate — 2026-12-13

Build #9 (82d941f276212c4b6e837dfa3e006c057ef59126) passed build, protocol tests, runtime archive checks, CLI smoke test, Qt source collection and independent source rebuild. These are engineering results, not legal clearance or hardware regression of the exact final package.

## Prevent unintended redistribution

The Windows build and Qt evidence jobs now run only when the event repository is private. This prevents new binary artifacts being uploaded by this workflow after a visibility change. It does NOT revoke old artifacts or logs.

Before changing repository visibility:
1. Preserve private copies of build #9 and Qt source evidence if needed.
2. Review and remove uncleared Actions artifacts and associated run logs, or keep this repository private and publish a separate reviewed source-only repository with a clean history. Do not delete the only copies of the build.
3. Review all historical commits and screenshot for proprietary material, credentials and personal information. Current tree path inspection found no executable/library/archive files; full history/content review is not complete.
4. Review release assets, branches, tags, issues and other private repository material before exposure.

At the time of review, ten unexpired artifacts were listed: 16669085022, 16668949440, 16668885897, 16666405476, 16629586009, 16629014274, 16617557542, 16617022132, 16615184229, 16612216036.

## Full binary release

Still gated on exact PawnIOLib/module provenance and redistribution terms, matching third-party corresponding source and notices, and final hardware smoke test. Do not label the full distribution cleared or publish it solely on the basis of the source overlay license. No change to controller logic. No artifact deletion or visibility change performed by this commit.

## Follow-up audit
All 21 main-history commit trees were inspected for executable/archive/key/log extensions; none matched. Available textual commit diffs (20 commits; one image upload had no textual diff) were scanned for common GitHub/AWS credential patterns, quoted secrets and Windows user paths; no matches. This is a limited heuristic scan, not exhaustive secret detection. Image metadata, CI logs, other refs and repository metadata remain outside that scan. The owner removed eight old artifacts; API confirmed only build #9 Windows/full-source and Qt evidence artifacts remain. These still must not be exposed until redistribution review is resolved or the archives are retained separately in private storage.
