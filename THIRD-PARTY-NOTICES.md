# Third-Party Notices

The DotPad SDK includes the third-party open source components listed below. Each component is licensed under its own terms, which take precedence over the [DotPad SDK License Agreement](LICENSE-SDK.md) for that component. Full license texts are in the [LICENSES](LICENSES) directory.

When you distribute your application together with the DotPad SDK, include the notices for the components in the SDK release you ship.

Release archives under `*/download/` do not include these notices, except `lib/LICENSES/liblouis-LGPL-2.1.txt` in the Web SDK 3.0.2 and 3.0.3 archives, and `LICENSE-SDK.md`, this file and `LICENSES/` in the iOS SDK 2.4.0 archive. If you redistribute the SDK, copy [LICENSE-SDK.md](LICENSE-SDK.md), this file and the license texts for the components you ship from [LICENSES](LICENSES).

## Summary

| Component | License | Platforms / SDK versions |
|---|---|---|
| [liblouis](#liblouis) | LGPL-2.1-or-later | Android 3.0.0+, iOS 2.1.0+, Web 3.0.2+, Windows 1.1.0+ |
| [liblouis translation tables](#liblouis-translation-tables) | LGPL-2.1-or-later, some LGPL-3.0-or-later | Same as liblouis |
| [MeCab](#mecab) | BSD-3-Clause (chosen from GPL / LGPL / BSD) | Windows (all versions using `MeCab.dll`) |
| [IPAdic](#ipadic) | IPAdic License | Windows (all versions using `ipadic.zip`) |
| [JsonCpp](#jsoncpp) | MIT (or Public Domain) | Windows 1.0.0 – 1.4.0, 3.0.0 |
| [BluetoothKit](#bluetoothkit) | MIT | iOS (all versions) |
| [usb-serial-for-android](#usb-serial-for-android) | MIT | Android 2.0.0+ |
| [Sudachi](#sudachi) | Apache-2.0 | iOS 2.4.0+ |
| [Rust crates used by Sudachi](#rust-crates-used-by-sudachi) | MIT, Apache-2.0, ISC | iOS 2.4.0+ |
| [cJSON](#cjson) | MIT | iOS 2.4.0+ |
| [Unicode data](#unicode-data) | Unicode License v3 | iOS 2.4.0+ |
| [English hyphenation patterns](#english-hyphenation-patterns) | BSD-style / TeX permissive notices | iOS 2.4.0+ |

---

## liblouis

- Project: https://liblouis.io
- Source: https://github.com/liblouis/liblouis
- License: GNU Lesser General Public License, version 2.1 or later — [LICENSES/LGPL-2.1.txt](LICENSES/LGPL-2.1.txt)

```
Based on the Linux screenreader BRLTTY, copyright (C) 1999-2006 by The BRLTTY Team
Copyright (C) 2004, 2005, 2006 ViewPlus Technologies, Inc. www.viewplus.com
Copyright (C) 2004, 2005, 2006 JJB Software, Inc. www.jjb-software.com
Copyright (C) 2016 Mike Gray, American Printing House for the Blind
Copyright (C) 2016 Davy Kager, Dedicon
and the liblouis contributors
```

| Platform | SDK version | liblouis version | Form |
|---|---|---|---|
| Web | 3.0.2, 3.0.3 | 3.38.0 | WebAssembly module (`lib/liblouis.js`, `lib/liblouis.wasm`, `lib/liblouis.data`) |
| Windows | 1.1.0 | 3.27.0 | Shared library (`liblouis.dll`) |
| Windows | 1.2.0 – 3.0.3 | 3.31.0 | Shared library (`liblouis.dll`) |
| Android | 3.0.0 – 3.0.2 | 3.32.0 | Shared library (`jni/<abi>/liblouis.so`) |
| Android | 3.0.3 | 3.27.0 | Shared library (`jni/<abi>/liblouis.so`) |
| iOS | 2.1.0 – 2.3.2 | 3.26.0 | Linked into `DotPadFrameworks` |
| iOS | 2.4.0 | 3.39.0 | Separate dynamic framework (`liblouis.xcframework`) — iOS, Mac Catalyst and macOS |

The source code of each liblouis version is available from the upstream repository at the matching tag, for example https://github.com/liblouis/liblouis/tree/v3.38.0.

### Using a modified liblouis

Under the LGPL, you may replace the bundled liblouis with a modified version:

- **Android**: replace `jni/<abi>/liblouis.so` in the `.aar`.
- **Windows**: replace `liblouis.dll` next to your executable.
- **iOS**: liblouis is statically linked into `DotPadFrameworks` in iOS SDK 2.1.0 – 2.3.2, so it cannot be replaced separately. From iOS SDK 2.4.0, replace `liblouis.xcframework` with your own build of the same name.
- **Web**: rebuild the WebAssembly module with the wrapper source and build script in `Web/3.0.2/lib/liblouis-web/` (also included in the Web SDK 3.0.3 release archive).

## liblouis translation tables

The braille translation tables shipped with the SDK (`tables/`, `tables.zip`, `assets/tables/` and `liblouis.data`) come from liblouis.

- Most tables: LGPL-2.1-or-later — [LICENSES/LGPL-2.1.txt](LICENSES/LGPL-2.1.txt)
- Some tables: LGPL-3.0-or-later — [LICENSES/LGPL-3.0.txt](LICENSES/LGPL-3.0.txt), which incorporates [LICENSES/GPL-3.0.txt](LICENSES/GPL-3.0.txt)
- Tables supplied by ViewPlus Technologies, Inc.; hyphenation tables are those used in TeX and OpenOffice.
- Each table file states its own copyright holders and license in its header.

The following LGPL-3.0-or-later tables, and aliases that include them, are in the SDK releases (iOS 2.4.0 includes none of them):

| SDK releases | Tables |
|---|---|
| Android 3.0.0 – 3.0.3, iOS 2.3.1 – 2.3.2, Windows 3.0.1 – 3.0.3, Web 3.0.2 – 3.0.3 | `Es-Es-G0.utb`, `et-g0.utb`, `grc-international-es.utb`, `is-chardefs6.cti`, `is-chardefs8.cti`, `is.tbl`, `pt-pt-g2.ctb`, `pt.tbl`, `sr-Cyrl.ctb`, `sr-common.cti`, `sr-cyrletters.cti`, `sr-g1.ctb`, `sr-latletters.cti` |
| iOS 2.1.0 – 2.3.0, Windows 1.1.0 – 3.0.0 | `Es-Es-G0.utb`, `et-g0.utb`, `is-chardefs6.cti`, `is-chardefs8.cti`, `is.tbl`, `pt-pt-g2.ctb`, `pt.tbl`, `sr-g1.ctb` |

In the Web SDK, these tables are packed into `liblouis.data`. The build script in `Web/3.0.2/lib/liblouis-web/` is written to leave them out, but the published Web 3.0.2 and 3.0.3 builds include them.

## MeCab

- Project: https://taku910.github.io/mecab/
- Used in: Windows SDK (`MeCab.dll`, `mecabrc`), for Japanese braille translation
- License: MeCab is offered under GPL, LGPL or BSD. The DotPad SDK uses MeCab under the **BSD-3-Clause** license — [LICENSES/MeCab-BSD.txt](LICENSES/MeCab-BSD.txt)

```
Copyright (c) 2001-2008, Taku Kudo
Copyright (c) 2004-2008, Nippon Telegraph and Telephone Corporation
All rights reserved.
```

## IPAdic

- Used in: Windows SDK (`ipadic.zip`), Japanese dictionary for MeCab. `ipadic.zip` does not contain the original COPYING file; the license text is in [LICENSES/IPAdic.txt](LICENSES/IPAdic.txt).
- License: IPAdic License — [LICENSES/IPAdic.txt](LICENSES/IPAdic.txt)

```
Copyright 2000, 2001, 2002, 2003 Nara Institute of Science
and Technology.  All Rights Reserved.
```

A large portion of the dictionary entries originate from ICOT Free Software. The ICOT "NO WARRANTY" provisions in [LICENSES/IPAdic.txt](LICENSES/IPAdic.txt) apply.

## JsonCpp

- Project: https://github.com/open-source-parsers/jsoncpp
- Used in: Windows SDK 1.0.0 – 1.4.0 and 3.0.0 (`jsoncpp.dll`)
- License: MIT or Public Domain — [LICENSES/JsonCpp-MIT.txt](LICENSES/JsonCpp-MIT.txt)

```
Copyright (c) 2007-2010 Baptiste Lepilleur and The JsonCpp Authors
```

## BluetoothKit

- Project: https://github.com/rhummelmose/BluetoothKit
- Used in: iOS SDK (linked into `DotPadFrameworks`), for Bluetooth Low Energy communication
- License: MIT — [LICENSES/BluetoothKit-MIT.txt](LICENSES/BluetoothKit-MIT.txt)

```
Copyright (c) 2015 Rasmus Taulborg Hummelmose - https://github.com/rasmusth
```

## usb-serial-for-android

- Project: https://github.com/mik3y/usb-serial-for-android
- Used in: Android SDK 2.0.0 – 3.0.3 (compiled into `classes.jar` in the `.aar`, repackaged as `com.dotincorp.libs.usbserial`), for USB serial communication
- License: MIT — [LICENSES/usb-serial-for-android-MIT.txt](LICENSES/usb-serial-for-android-MIT.txt)

```
Copyright (c) 2011-2013 Google Inc.
Copyright (c) 2013 Mike Wakerly
```

## Sudachi

- Project: https://github.com/WorksApplications/sudachi.rs
- Used in: iOS SDK 2.4.0+ (statically linked into `DotPadFrameworks`), Japanese morphological analysis for braille translation. The configuration files `sudachi.json`, `char.def`, `unk.def` and `rewrite.def` are in the framework's `sudachi/` resources.
- Version: 0.6.12-a1
- License: Apache License 2.0 — [LICENSES/Apache-2.0.txt](LICENSES/Apache-2.0.txt)

```
Copyright (c) 2021 Works Applications Co., Ltd.
```

The Sudachi system dictionary (`system.dic`) is not included in the SDK. Apps that download it with `JapaneseDictionary` must follow the dictionary's own license.

## Rust crates used by Sudachi

Statically linked into `DotPadFrameworks` in iOS SDK 2.4.0+ together with Sudachi. Where a crate offers a choice of licenses, the DotPad SDK uses it under the license in the **Used under** column. The copyright notices of the crates used under MIT are in [LICENSES/Rust-crates-MIT.txt](LICENSES/Rust-crates-MIT.txt).

| Crate | Version | License | Used under |
|---|---|---|---|
| aho-corasick | 1.1.5 | Unlicense OR MIT | MIT |
| bit-set | 0.5.3 | MIT / Apache-2.0 | MIT |
| bit-vec | 0.6.3 | MIT / Apache-2.0 | MIT |
| bitflags | 2.13.1 | MIT OR Apache-2.0 | MIT |
| cfg-if | 1.0.4 | MIT OR Apache-2.0 | MIT |
| csv | 1.4.0 | Unlicense / MIT | MIT |
| csv-core | 0.1.13 | Unlicense / MIT | MIT |
| either | 1.17.0 | MIT OR Apache-2.0 | MIT |
| equivalent | 1.0.2 | Apache-2.0 OR MIT | MIT |
| fancy-regex | 0.13.0 | MIT | MIT |
| hashbrown | 0.17.1 | MIT OR Apache-2.0 | MIT |
| indexmap | 2.14.0 | Apache-2.0 OR MIT | MIT |
| itertools | 0.13.0 | MIT OR Apache-2.0 | MIT |
| itoa | 1.0.18 | MIT OR Apache-2.0 | MIT |
| lazy_static | 1.5.0 | MIT OR Apache-2.0 | MIT |
| libc | 0.2.189 | MIT OR Apache-2.0 | MIT |
| libloading | 0.8.9 | ISC | ISC — [LICENSES/libloading-ISC.txt](LICENSES/libloading-ISC.txt) |
| memchr | 2.8.3 | Unlicense OR MIT | MIT |
| memmap2 | 0.9.11 | MIT OR Apache-2.0 | MIT |
| minimal-lexical | 0.2.1 | MIT / Apache-2.0 | MIT |
| nom | 7.1.3 | MIT | MIT |
| regex | 1.13.1 | MIT OR Apache-2.0 | MIT |
| regex-automata | 0.4.18 | MIT OR Apache-2.0 | MIT |
| regex-syntax | 0.8.11 | MIT OR Apache-2.0 | MIT |
| ryu | 1.0.23 | Apache-2.0 OR BSL-1.0 | Apache-2.0 |
| serde | 1.0.229 | MIT OR Apache-2.0 | MIT |
| serde_core | 1.0.229 | MIT OR Apache-2.0 | MIT |
| serde_json | 1.0.151 | MIT OR Apache-2.0 | MIT |
| thiserror | 1.0.69 | MIT OR Apache-2.0 | MIT |
| tinyvec | 1.12.0 | Zlib OR Apache-2.0 OR MIT | MIT |
| tinyvec_macros | 0.1.1 | MIT OR Apache-2.0 OR Zlib | MIT |
| unicode-normalization | 0.1.25 | MIT OR Apache-2.0 | MIT |
| yada | 0.5.1 | MIT OR Apache-2.0 | MIT |
| zmij | 1.0.23 | MIT | MIT |

- MIT: each crate's own license text and copyright notice — [LICENSES/Rust-crates-MIT.txt](LICENSES/Rust-crates-MIT.txt). Apache-2.0 (ryu): [LICENSES/Apache-2.0.txt](LICENSES/Apache-2.0.txt).
- Build-time only crates (procedural macros `proc-macro2`, `quote`, `syn`, `serde_derive`, `thiserror-impl`, `unicode-ident`) and the Windows-only `windows-link` are not part of the SDK binary.

## cJSON

- Project: https://github.com/DaveGamble/cJSON
- Used in: iOS SDK 2.4.0+ (statically linked into `DotPadFrameworks` as part of the braille engine)
- License: MIT — [LICENSES/cJSON-MIT.txt](LICENSES/cJSON-MIT.txt)

```
Copyright (c) 2009-2017 Dave Gamble and cJSON contributors
```

## Unicode data

- Used in: iOS SDK 2.4.0+ (compiled into the braille engine in `DotPadFrameworks`) — Unicode normalization (NFC) tables, Serbian normalization data, and the `kHangul` readings of the Unihan database for Korean Hanja
- License: Unicode License v3 — [LICENSES/Unicode-3.0.txt](LICENSES/Unicode-3.0.txt)

```
Copyright © 1991-2026 Unicode, Inc.
```

## English hyphenation patterns

- Used in: iOS SDK 2.4.0+ (compiled into the braille engine in `DotPadFrameworks`), for English braille line breaking
- Source: `hyph_en_US.dic` (OpenOffice.org, Laszlo Nemeth), based on the plain TeX hyphenation table and the TUGboat exception log
- License: BSD-style and TeX permissive notices — [LICENSES/Hyphenation-en-US.txt](LICENSES/Hyphenation-en-US.txt)

```
Copyright 2007 TeX Users Group.
```

## Microsoft Visual C++ Runtime

Windows SDK `20cell-1.0.12` includes `msvcp140.dll`, a Microsoft Visual C++ runtime file redistributed under the Microsoft Visual Studio redistribution terms. It is not open source software. You can install the official runtime from https://learn.microsoft.com/cpp/windows/latest-supported-vc-redist instead.
