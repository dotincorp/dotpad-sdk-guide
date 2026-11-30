# DotPadSDK for iOS

## Overview
* An iOS Swift library for Dot Incorporation's Dot Pad
* Available for use as a Framework in Xcode
* From 2.4.0, the same framework also supports Mac apps (Mac Catalyst and native macOS, macOS 13.0+), including USB connection on Mac
* The open source BluetoothKit(https://github.com/rhummelmose/BluetoothKit) was used for Bluetooth Low Energy (BLE)
* To be used for app development for the Dot Pad

## License
* The DotPad SDK for iOS is licensed under the [DotPad SDK License Agreement](../LICENSE-SDK.md). Sample code in `DemoApp/` is licensed under the [Apache License 2.0](../LICENSE), except the SDK and third-party files copied into `DemoApp/`, which keep their own licenses.
* Bundled third-party components: BluetoothKit (all versions), liblouis and its translation tables (SDK 2.1.0 and later; a separate `liblouis.xcframework` from 2.4.0), Sudachi and its Rust crates, cJSON, Unicode data and English hyphenation patterns (SDK 2.4.0 and later). See [THIRD-PARTY-NOTICES.md](../THIRD-PARTY-NOTICES.md).
