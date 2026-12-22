<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center">
  <img src="docs/hero.jpg" alt="MDeck Engine Codes · G30 edition for NBT Evo" width="1200" />
</p>

<p align="center">
  <a href="CHANGELOG.md"><img src="docs/status.svg" alt="Preview 0.1.2 · NBT Evo · Bridge 1.20 · MPL-2.0" width="491" /></a>
</p>

<p align="center">
  <strong>Which modules answered? What did they say?</strong><br />
  Read faults, review a saved scan and check upcoming service on the iDrive screen.
</p>

<p align="center">
  <a href="#reading-a-scan">Reading a scan</a> &nbsp;·&nbsp;
  <a href="#screenshots">Screenshots</a> &nbsp;·&nbsp;
  <a href="#build">Build</a> &nbsp;·&nbsp;
  <a href="#roadmap">Roadmap</a> &nbsp;·&nbsp;
  <a href="CHANGELOG.md">Changelog</a>
</p>

> [!IMPORTANT]
> **Developer preview.** This fork uses [`tg-mdeck-engine-codes`](release/package.args) and appears as **MDeck Engine Codes Dev**. No signed build has been published. Use the controls only while parked.

## Reading a scan

The bridge policy lists **12 control units**. Eleven allow fault reads. The instrument cluster has a separate read-only role. The other 24 entries in the source registry are outside this package’s scope.

| Result | What you know |
| --- | --- |
| **Clean** | The unit answered and returned no codes. |
| **Faulted** | Open the unit for individual codes and any available details. |
| **No answer** or **Not reached** | That unit’s fault count is unknown. A partial scan stays incomplete. |
| **Refused** or **Busy** | The request did not produce a fault list. Keep the previous snapshot for comparison. |

Turn the controller to move, push to open a row and press **BACK** to return. Save a snapshot before considering a clear. Clearing requires confirmation and fresh parked-state data. The [bridge policy](release/bridge-diag.policy) limits which units can be cleared.

## Screenshots

These 0.1.2 simulator runs use separate sample data. During a scan, the right panel counts replies. Select an engine code in the module view to open its details.

**Scan in progress · single DME**

![Scan progress with separate counts for faults, clean replies and missing responses](screenshots/26-scanning-single-dme.png)

**Engine module · three sample codes**

![Engine fault list with the instruction centered below the codes](screenshots/04-detail-dme-right.png)

## Which car is this?

Home starts with the chassis reported by the head unit, when available. The first full scan or service read tries the cluster once for the VIN. A valid US check digit, model year and a known descriptor can add the model badge.

- The [offline table](src/vehicle.hpp) covers selected US 2016 F10 and 2017 G30 variants. Its source is the [Georgia Department of Revenue vehicle table](https://dlg.usg.edu/record/dlg_ggpd_y-ga-br400-pv4-bs1-br4-b2018-belec-p-btext).
- An unavailable VIN leaves the chassis or **Model unknown**. Conflicting data produces **Model conflict**. The label never changes the scan list or permissions.
- The lookup runs locally. It keeps the label and discards the VIN without writing it to logs or service history.

## Service & units

Open **Service → Read service** to see the car’s Condition Based Service items. Choose **Options → Units → Imperial** for miles. A vehicle check with 34,470 km remaining displays as **21,419 mi**. Saved entries keep their kilometer values across unit changes.

Brake fluid uses time or a valid due date. A missing interval shows **No reading**. The manual service log is separate from the car’s records and cannot reset a CBS interval.

## Updating a Dev install

For 0.1.2, sign sequence **1002** with the same developer key you used for the previous Dev installation. During an update, the app holds its lease and sends heartbeats until Manager ends the check. This check opens no display and requests no vehicle data. Normal launches and permissions are unchanged.

Run `python3 tests/check_update.py PATH_TO_HOST_BINARY` on Linux to check the lease, heartbeats and shutdown with the desktop app. Use a build of `src/main.cpp` linked to the pinned host SDK.

## Build

Use the [pinned SDK](https://github.com/NBTFoundry/sdk/tree/0ea6d572efcde40a8f32a22d41b224fd50cd980b) in `../sdk` with its submodules. Use a Linux host with a C++11 compiler, Python 3 and the SDK graphics dependencies. The tests include model identification, service formatting and the bridge policy.

```sh
make test
make sim
```

For the head unit, run `make -C ../sdk toolchain` once, then `make qnx`. Signing is a separate step. See the [original build and usage notes](https://github.com/mohamaddude1/mdeck-engine-codes/blob/681ad9794eed42eb45b22b9bffac1163f33429f1/README.md) for additional dependencies and background.

## Roadmap

- [x] Match supported vehicles offline and distinguish incomplete scans.
- [ ] Compare the service screen with factory iDrive on a parked car.
- [ ] Expand model coverage with sourced descriptors and anonymized test cases.

## Credits

This independent [NBT Manager](https://github.com/NBTFoundry/manager) fork starts from [mohamaddude1/mdeck-engine-codes](https://github.com/mohamaddude1/mdeck-engine-codes/tree/681ad9794eed42eb45b22b9bffac1163f33429f1) · [MPL-2.0](LICENSE). Original MDeck work by Moe Ali. See the [icon terms](release/ICON-LICENSE.md) and the upstream notes for the four CC0 generic OBD entries. The fault catalog is optional.

---

<p align="center">
  <strong>G30 &nbsp; / &nbsp; NBT Evo</strong><br />
  <strong>MDeck Engine Codes</strong> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/mdeck-gauges-g30">MDeck Gauges</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/mdeck-shift-g30">MDeck Shift</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/nbt-manager-decks-g30">NBT Manager Decks</a><br />
  <a href="https://github.com/teezyyoxo/bmw-evo-compass-g30">Compass</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/nf-gauges-g30">Gauges</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/nf-diagnostics-g30">Diagnostics</a> &nbsp;·&nbsp; <a href="https://github.com/teezyyoxo/nf-aura-g30">Aura</a>
</p>
