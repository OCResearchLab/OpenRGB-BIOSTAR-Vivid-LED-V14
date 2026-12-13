# Publication options

A. Source overlay only: publish original controller, scripts, tests and docs under compatible GPL terms after reviewing repository history and contributions. Users build locally using pinned upstream. No Windows binaries or FullSource containing prebuilt third-party binaries published. This does not certify local builds for redistribution.

B. Complete release: publish Windows x64 and matching source with all required third-party notices and corresponding sources after dependency audit and rebuild validation. Preferred final deliverable.

Do not change repository visibility until owner approves and history review passes. Private CI artifacts may become accessible after visibility change: review or remove uncleared artifacts before publication. Source-only publication must not expose uncleared binary artifacts.

Upstream integration can proceed separately with the minimal native controller patch, retaining upstream copyright and licensing conventions. No vendor proprietary binaries or firmware should be included.
