<!-- SPDX-License-Identifier: MPL-2.0 -->
# MDeck Engine Codes · Changelog

This fork tracks its own [VERSION](VERSION). The development packages use [`tg-mdeck-engine-codes`](release/package.args) to keep catalog installations separate.

## 0.1.2 · December 22, 2026

- Centered instructions within their own panels during scans and on the [engine fault list](screenshots/04-detail-dme-right.png).
- Kept the scan and clear permissions unchanged.

![Scan progress with separate counts for faults, clean replies and missing responses](screenshots/26-scanning-single-dme.png)

[View all screenshots](README.md#screenshots) · Developer preview 0.1.2 · Sequence 1002

Desktop simulation. In-car testing is pending.

## 0.1.1 · December 22, 2026

During an update, the app now holds its lease and sends heartbeats until Manager ends the check. This check opens no display and requests no vehicle data. Normal launches and permissions are unchanged.

Developer package sequence 1001. In-car validation pending.

## 0.1.0 · December 21, 2026

Development started December 21, 2026. Hardware validation is pending.

### Vehicle identification

- Replaced the fixed F90 M5 header with the SDK chassis and a single optional cluster lookup per session. Added 14 model-year and descriptor combinations with check-digit validation.
- Added missing, invalid and conflicting identity cases to the host tests. The scan policy remains unchanged.

### Service and units

- Applied the selected units to CBS distances, manual entry, history and detail screens. Storage stays in whole kilometers.
- Prevented the brake-fluid placeholder from displaying as 327,680 km. Use a valid due date or an unavailable state when distance is inappropriate.

### Fault reads

- Distinguished no route from no reply. Incomplete reads cannot claim an all-clear result.
- Kept clear requests behind the existing parked-state and confirmation checks. The cluster remains read-only.

### Fork history

- Started the independent preview series with a new [README](README.md), original banner, build steps and roadmap. The package build defaults to the version in VERSION and sequence `1000` for this preview.
- Based on [mohamaddude1/mdeck-engine-codes · 0.6.5](https://github.com/mohamaddude1/mdeck-engine-codes/tree/681ad9794eed42eb45b22b9bffac1163f33429f1) at [`681ad979`](https://github.com/mohamaddude1/mdeck-engine-codes/commit/681ad9794eed42eb45b22b9bffac1163f33429f1). [Earlier history](https://github.com/mohamaddude1/mdeck-engine-codes/commits/681ad9794eed42eb45b22b9bffac1163f33429f1/) stays with the original project.
