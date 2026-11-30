# DotPadSDK 2.4.0 for iOS / macOS

A sample app that connects to DotPad braille display devices via BLE (and USB on Mac) and outputs graphic/braille data using the DotPadFrameworks SDK.

## What's New in 2.4.0

- **macOS support** — `DotPadFrameworks.xcframework` now includes Mac Catalyst and native macOS slices (macOS 13.0+). See [Mac Apps](#mac-apps).
- **USB connection on Mac** — connect a DotPad over USB from a Mac app. See [USB Connection (Mac Only)](#1-1-usb-connection-mac-only).
- **liblouis ships as a separate `liblouis.xcframework`** — add **both** frameworks to your app and set both to **Embed & Sign**. See [Adding the SDK to Your App](#adding-the-sdk-to-your-app).
- **iOS Simulator slice** — the framework now also builds for the iOS Simulator (BLE is still unavailable there).
- **Six Indian languages** — Hindi, Marathi, Kannada, Tamil, Telugu and Malayalam (Bharati braille). See [Full Reference](#full-reference-language--engine--grade).
- **Portuguese and Serbian now use the built-in `.Dot` engine** instead of liblouis. Braille output for these languages may differ from 2.3.2.
- **Updated braille engines** — the built-in engine and liblouis (3.26.0 → 3.39.0) were updated. Braille output for other languages may also differ slightly from 2.3.2.
- **All function key combinations** — new `KeyCodes` for every function key combination, with and without the panning keys. See [Callback Events](#callback-events-dotdevicemessage).
- **BRF / BRL reader** — `BrfDocumentReader` splits a BRF or BRL file into pages sized for the device. See [9. Reading BRF / BRL Files](#9-reading-brf--brl-files).

No public API was removed, so code written for 2.3.2 builds without changes.

---

## Requirements

- Xcode 15 or later
- iOS 15.0+ · macOS 13.0+ (Mac Catalyst / native macOS)
- Swift 5.0
- [XcodeGen](https://github.com/yonaskolb/XcodeGen)

---

## Project Setup

### 1. Build DotPadFrameworks SDK

The demo app uses its own `Frameworks/` folder containing `DotPadFrameworks.xcframework` and `liblouis.xcframework`.  
The SDK does not include liblouis inside it, so **both must be set to Embed & Sign** in the app.

### Build and Run

Open `DotPadDemoApp.xcodeproj` in Xcode, select the `DotPadDemoApp` scheme, and build.  
To run on a Mac, choose **My Mac (Mac Catalyst)** as the run destination.

> The simulator does not support BLE, so you must run on a physical iOS device or a Mac.

---

## Adding the SDK to Your App

The SDK ships as two files. Add **both** to your app target.

| File | Contents |
|------|----------|
| `DotPadFrameworks.xcframework` | DotPad SDK — BLE/USB connection, display output, braille translation |
| `liblouis.xcframework` | The open-source [liblouis](http://liblouis.io/) braille translation library used by the SDK (LGPL-2.1) |

1. Drag both `.xcframework` files into your Xcode project.
2. In your app target, open **General → Frameworks, Libraries, and Embedded Content** and set both to **Embed & Sign**.
3. Add `NSBluetoothAlwaysUsageDescription` to your Info.plist.

> If `liblouis.xcframework` is missing or set to *Do Not Embed*, the app quits on launch with `Library not loaded: @rpath/liblouis.framework`.

### Mac Apps

Both files include Mac slices, so the same two files work in a Mac app.

| Slice | Use |
|-------|-----|
| `ios-arm64` | iPhone / iPad |
| `ios-arm64_x86_64-simulator` | iOS Simulator (BLE not available) |
| `ios-arm64_x86_64-maccatalyst` | Mac Catalyst app |
| `macos-arm64_x86_64` | Native macOS app (AppKit / SwiftUI) |

- **Mac Catalyst**: macOS 13.0+ — build the Mac Catalyst variant with an iOS 16.0 deployment target.
- **Native macOS** (AppKit / SwiftUI): macOS 13.0+
- If App Sandbox is enabled, turn on **Hardware → Bluetooth** (`com.apple.security.device.bluetooth`).
- Mac apps can also connect over **USB** (see [USB Connection](#1-1-usb-connection-mac-only)). If App Sandbox is enabled, add `com.apple.security.device.serial` to your entitlements file.
- iPhone and iPad apps cannot connect over USB — iOS does not allow apps to access USB devices that are not MFi-certified accessories.

### liblouis License

liblouis is licensed under the [GNU LGPL 2.1](https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html). Keep it as the separate `liblouis.xcframework` and include its license notice in your app's open-source notices. See [THIRD-PARTY-NOTICES.md](../../THIRD-PARTY-NOTICES.md).

---

## UI Layout and Usage

The app presents a single main screen with all controls.

### 1. BLE Connection

| Step | Action |
|------|--------|
| Tap **Start Scan** | Starts BLE scanning for nearby DotPad devices |
| Tap a device in the list | Connects to the device (list shows device name and RSSI signal strength) |
| Connection complete | Button text changes to **Disconnect** and device name is automatically retrieved |
| Tap **Disconnect** | Disconnects and resets the device list |

> After connection, the app waits 3 seconds then automatically requests the device name (`requestDeviceName()`).  
> Graphic/braille display support is automatically determined based on the device name.

### 1-1. USB Connection (Mac Only)

When running on a Mac (Mac Catalyst), the device list has two sections: **USB** and **Bluetooth**.  
DotPad's USB is an FTDI USB serial device, so macOS's built-in driver creates a `/dev/cu.usbserial-…` port (115200 · 8N1). No driver installation is needed.

| Step | Action |
|------|--------|
| Plug in the DotPad USB cable | The port name (e.g. `cu.usbserial-11300`) appears under **USB** right away — no scan needed |
| Click the USB item | Connects over USB; the button changes to **Disconnect** and the device name is retrieved automatically |
| Unplug the cable | The connection ends. Plugging it back in reconnects automatically |
| Click **Disconnect** | Disconnects USB (and BLE) |

> When both BLE and USB are connected, data is sent and received over USB; unplugging USB hands over to BLE.  
> If another app (such as the DotPad middleware) has the same port open, the connection fails.

Connection, disconnection, device name and key events arrive through the same callbacks as BLE (`msg` is `"USB"` for USB events). The USB APIs are compiled only for Mac (`#if targetEnvironment(macCatalyst) || os(macOS)`) and are not available on iOS:

```swift
#if targetEnvironment(macCatalyst) || os(macOS)
// Watch plug/unplug — Discovery_List callback (msg "USB") whenever the list changes
sdk.dotPadAPI.dotPadUsbScan(isScan: true)
let usbDevices = sdk.dotPadAPI.getUsbDevices()     // [DotUsbDevice] — one per device

// Connect over USB — Connected callback (msg "USB"). Reconnects automatically when re-plugged
sdk.dotPadAPI.connectUsbDevice(usbDevices[0])
sdk.dotPadAPI.isUsbConnect()

// Disconnect USB only (continues over BLE if connected). Use dotPadDisconnect() to end both
sdk.dotPadAPI.dotPadUsbDisconnect()
#endif
```

| Method | Description |
|--------|-------------|
| `dotPadUsbScan(isScan: Bool)` | Starts/stops watching for DotPad USB devices being plugged in or unplugged |
| `getUsbDevices() -> [DotUsbDevice]` | Returns the DotPad USB devices currently plugged in |
| `connectUsbDevice(_ device: DotUsbDevice)` | Connects to the device over USB |
| `isUsbConnect() -> Bool` | Whether a device is connected over USB |
| `dotPadUsbDisconnect()` | Disconnects USB only; a BLE connection, if any, stays |

### 2. Device Info

- Tap **Device Name** button → Requests the connected device's name and displays it in the adjacent text field
- If the device name contains `KM2-20` → Only braille display is enabled
- If the device name contains `DotPad320` → Both graphic and braille displays are enabled

### 3. Braille Text Output

1. Enter text in the **Text** input field
2. Tap **Display Braille Data**
3. Text is converted to braille and displayed on the DotPad braille cells
4. The converted braille string is also shown in the **Braille Output** label

### 4. Graphic Data Output (DotPad320 Only)

- Tap **Display Graphic Data**
- A predefined hex data string (600 characters, 300 bytes) is sent to the graphic display
- Does nothing if the connected device is not a DotPad320

### 5. Pin Control

| Button | Action |
|--------|--------|
| **All Up** | Raises all pins (graphic: `FF` × 300, braille: `FF` × 20) |
| **All Down** | Lowers all pins (resets graphic/braille displays) |

### 6. Manual Braille Data Navigation

By default, pressing the panning keys automatically advances/rewinds the braille data currently loaded via `displayTextData(text:)`, one display-width chunk at a time. Three new APIs let the app take manual control over this behavior:

```swift
// Disable the SDK's automatic next/prev display on panning key input
sdk.dotPadAPI.setUseAutoBrailleNextPrev(false)

// Manually display the next chunk of the currently loaded braille text
sdk.dotPadAPI.displayBrailleDataNext()

// Manually display the previous chunk of the currently loaded braille text
sdk.dotPadAPI.displayBrailleDataPrev()
```

| Method | Description |
|--------|-------------|
| `setUseAutoBrailleNextPrev(_ use: Bool)` | Turns the SDK's built-in panning-key auto next/prev behavior on/off. Defaults to `true` (auto). Set to `false` when the app wants to own panning-key handling itself (e.g. custom paging logic). |
| `displayBrailleDataNext()` | Advances the offset of the currently loaded braille text by one display-width chunk and re-renders it on the device. If already at the last chunk, it does nothing and only triggers the device's vibration feedback. |
| `displayBrailleDataPrev()` | Rewinds the offset of the currently loaded braille text by one display-width chunk and re-renders it on the device. If already at the first chunk, it does nothing and only triggers the device's vibration feedback. |

> With `setUseAutoBrailleNextPrev(false)`, panning key presses still fire `PanningLeft` / `PanningRight` (via `receivedKeyCallBack(_:_:)`) and `onKeyDown` / `onKeyUp`, but no longer move the displayed braille data by themselves — call `displayBrailleDataNext()` / `displayBrailleDataPrev()` from those callbacks yourself to move between chunks.

The SDK also provides `requestVibrator(...)` for triggering the device's vibration feedback directly — this is the same call `displayBrailleDataNext()` / `displayBrailleDataPrev()` make internally when navigation hits the first/last chunk, and can be used on its own for custom feedback:

```swift
// Request vibration feedback with default pattern (onMs: 70, offMs: 50, repeatCount: 2)
sdk.dotPadAPI.requestVibrator()

// Or with custom timing
sdk.dotPadAPI.requestVibrator(onMs: 100, offMs: 50, repeatCount: 3)
```

| Parameter | Description |
|-----------|-------------|
| `onMs` | Duration of each vibration pulse (ms). Default `70`. |
| `offMs` | Duration of each pause between pulses (ms). Default `50`. |
| `repeatCount` | Number of vibration pulses, `1`~`5`. Default `2`. |

### 7. Text-to-Braille Translation (No Device Required)

`translateText(_:completion:)` converts input text to braille hex data via a callback, using the SDK's translation engine directly — it works even without a connected device.

```swift
sdk.dotPadAPI.translateText("Hello") { hexString in
    // hexString: translated braille data as a hex string (e.g. "0102...")
}
```

The translation result depends on the currently configured language, grade, and word-wrap cell count, so set those beforehand. Use `setBrailleLanguage(_:)` with a `BrailleLanguage` — it sets the language and its default grade in one call:

```swift
// Language (e.g. Korean) — configures the SDK for that language, including its default grade
sdk.dotPadAPI.setBrailleLanguage(.korean)

// Number of braille cells per line (word-wrap width)
sdk.dotPadAPI.setNumberOfBraillePerLine(20)

sdk.dotPadAPI.translateText("Hello") { hexString in
    // ...
}
```

| Method | Description |
|--------|-------------|
| `translateText(_ text: String, completion: @escaping (String) -> Void)` | Translates `text` to braille and returns the result as a hex string via `completion`. Does not require a device connection. |
| `setNumberOfBraillePerLine(_ count: Int32)` | Sets the number of braille cells displayed per line (word-wrap character count) used by translation. |

> `setBrailleLanguage(...)` / `setBrailleLanguageGrade(...)` can be called either before or after connecting a device — the language/grade currently configured always applies to the next `translateText(...)` call, whether or not a device is connected.

#### Selecting a Language: `BrailleLanguage`

`BrailleLanguage` is the list of every language the SDK supports. Pick one and call `setBrailleLanguage(_:)` — that's all you need to configure translation for that language.

```swift
// Discover every language the SDK supports
let languages = sdk.dotPadAPI.getBrailleLanguages()   // [BrailleLanguage]
for language in languages {
    print(language.displayName, language.englishDescription, language.languageCode)
}

// Select one — everything the SDK needs is set automatically,
// and grade defaults to that language's defaultGradeValue (skipped if the language has no grade concept)
sdk.dotPadAPI.setBrailleLanguage(.korean)

// Or specify the grade explicitly
sdk.dotPadAPI.setBrailleLanguage(.english, grade: 1)

// Look a language up by its raw code, e.g. to reflect the currently active language in a picker
if let current = BrailleLanguage.from(languageCode: sdk.dotPadAPI.getBrailleLanguage()) {
    print(current.displayName)
}

// Or by display name, e.g. if you persisted the selection as a string
if let selected = BrailleLanguage.fromDisplayName("한국어") {
    sdk.dotPadAPI.setBrailleLanguage(selected)
}
```

| Method | Description |
|--------|-------------|
| `getBrailleLanguages() -> [BrailleLanguage]` | Returns every language the SDK supports, with its display name, English description, and grade options. |
| `setBrailleLanguage(_ language: BrailleLanguage, grade: Int? = nil)` | Configures the SDK for the given language in one call. If `grade` is omitted, applies that language's `defaultGradeValue` (languages with no grade concept, e.g. Japanese, are left untouched). |
| `BrailleLanguage.fromDisplayName(_ name: String) -> BrailleLanguage?` | Looks up a language by its display name. |
| `BrailleLanguage.from(languageCode: Int32) -> BrailleLanguage?` | Looks up a language by its raw code — e.g. the value returned by `getBrailleLanguage()`. |

> `defaultGrade` (`String?`) is the human-readable label (e.g. `"Grade2"`, or `"Xianxing (Shengdiao)"` for Chinese); `defaultGradeValue` (`Int?`) is the numeric value actually passed to `setBrailleLanguageGrade(gradeValue:)`. These don't always line up by simple `1`/`2`/`3` — Chinese's three options in particular don't map to `gradeValue` in list order — so use `defaultGradeValue`, not the index of `defaultGrade` within `grades`, if you need the number yourself.

> **Japanese:** `BrailleLanguage.japanese` is translated via a remote API call rather than on-device, so it requires a network connection — see [Japanese Remote Translation](#japanese-remote-translation) below.

#### Braille Grade (`gradeValue: Int`)

> If you're using `setBrailleLanguage(_:)` (recommended, see above), you don't need this table for the default case — it already applies the language's default grade for you. Use `setBrailleLanguageGrade(gradeValue:)` directly (or `setBrailleLanguage(_:grade:)`) only when you want a **non-default** grade, or need the raw value for some other reason.

`setBrailleLanguageGrade(gradeValue:)` takes a plain `Int` (1–3), which the SDK maps internally to `GradeOption`:

| Grade | `GradeOption` raw value |
|---|---|
| 1 | `0x01` |
| 2 | `0x02` |
| 3 | `0x03` |

Grade generally distinguishes how much text abbreviation/contraction is applied during translation (Grade 1 = uncontracted, letter-for-letter braille; Grade 2 = contracted braille using standard abbreviation rules). Not every language exposes all three grades — most languages that support grade selection only use **Grade 1 / Grade 2**. The one exception is **Chinese (Simplified)**, whose three variants map to grade values differently:

| Chinese (Simplified) option | `gradeValue` |
|---|---|
| Xianxing (Shengdiao) — tonal, letter-for-letter | 1 |
| Shuang Pin — Pinyin shorthand | 2 |
| Xianxing (No Shengdiao) — non-tonal, letter-for-letter | 3 |

Languages without a documented default below either don't support grade selection, or should be left at the SDK's default (`Grade2`).

| Default grade | Languages |
|---|---|
| Grade 2 | English, Korean, Arabic, Vietnamese, German, Mongolian |
| Grade 1 | French, Portuguese, Danish, Swedish, Uzbek |
| Xianxing (Shengdiao) | Chinese (Simplified) |

```swift
// Example: English, Grade 2 (contracted)
sdk.dotPadAPI.setBrailleLanguageGrade(gradeValue: 2)
```

#### Full Reference: Language / Engine / Grade

Combines the language and grade tables above into a single lookup — every language the SDK currently supports (via `BrailleLanguage`), its available grades, default grade, and internal translation engine (`.Dot` = the SDK's own built-in engine, `.Louis` = the open-source [Liblouis](http://liblouis.io/) library):

| Language | Code (hex) | Grades | Default Grade | `defaultGradeValue` | Engine |
|---|---|---|---|---|---|
| Arabic | `0x01` | Grade1, Grade2 | Grade2 | 2 | `.Dot` |
| Chinese (Simplified) | `0x03` | Xianxing (Shengdiao), Xianxing (No Shengdiao), Shuang Pin | Xianxing (Shengdiao) | 1 | `.Dot` |
| Dutch | `0x04` | Grade1, Grade2 | — | — | `.Louis` |
| English | `0x05` | Grade1, Grade2 | Grade2 | 2 | `.Louis` |
| French | `0x06` | Grade1, Grade2 | Grade1 | 1 | `.Louis` |
| German | `0x07` | Grade1, Grade2 | Grade2 | 2 | `.Louis` |
| Italian | `0x08` | — | — | — | `.Louis` |
| Japanese | `0x09` | — | — | — | `.Dot`* |
| Korean | `0x0A` | Grade1, Grade2 | Grade2 | 2 | `.Dot` |
| Russian | `0x0B` | — | — | — | `.Dot` |
| Spanish | `0x0C` | — | — | — | `.Louis` |
| Vietnamese | `0x0D` | Grade1, Grade2 | Grade2 | 2 | `.Louis` |
| Portuguese | `0x0F` | Grade1, Grade2 | Grade1 | 1 | `.Dot` |
| Czech | `0x10` | — | — | — | `.Louis` |
| Polish | `0x11` | — | — | — | `.Louis` |
| Norwegian | `0x12` | — | — | — | `.Louis` |
| Kazakh | `0x13` | — | — | — | `.Louis` |
| Danish | `0x14` | Grade1, Grade2 | Grade1 | 1 | `.Louis` |
| Greek | `0x15` | — | — | — | `.Louis` |
| Swedish | `0x16` | Grade1, Grade2 | Grade1 | 1 | `.Louis` |
| Finnish | `0x17` | — | — | — | `.Louis` |
| Thai | `0x18` | — | — | — | `.Louis` |
| Catalan | `0x19` | — | — | — | `.Louis` |
| Khmer | `0x1A` | — | — | — | `.Louis` |
| Chinese (Traditional, TW) | `0x1D` | — | — | — | `.Louis` |
| Uzbek | `0x22` | — | Grade1 | 1 | `.Louis` |
| Mongolian | `0x23` | Grade1, Grade2 | Grade2 | 2 | `.Louis` |
| Romanian | `0x25` | — | — | — | `.Louis` |
| Hungarian | `0x26` | Grade1, Grade2 | — | — | `.Louis` |
| Welsh | `0x27` | Grade1, Grade2 | — | — | `.Louis` |
| Serbian | `0x28` | — | — | — | `.Dot` |
| Croatian | `0x2A` | — | — | — | `.Louis` |
| Hindi | `0x2B` | — | — | — | `.Dot` |
| Marathi | `0x2C` | — | — | — | `.Dot` |
| Kannada | `0x2D` | — | — | — | `.Dot` |
| Tamil | `0x2E` | — | — | — | `.Dot` |
| Telugu | `0x2F` | — | — | — | `.Dot` |
| Malayalam | `0x34` | — | — | — | `.Dot` |

> \* Japanese: see [Japanese Remote Translation](#japanese-remote-translation) — `.Dot` routes through the remote translation API rather than a local table.
> Languages listing "—" for Grades/Default Grade don't expose grade selection; leave `setBrailleLanguageGrade(...)` untouched (SDK default `Grade2`) for those. Uzbek is a source quirk: it has no enumerated `grades` list but does report a `defaultGradeValue` of 1.

### 8. Braille Text Output with Async Translation (`displayTextData(text:completion:)`)

In addition to the synchronous `displayTextData(text:) -> String` used in [section 3](#3-braille-text-output), the SDK provides an async, completion-based variant that translates the text and sends it directly to the connected device, returning the resulting braille string via a callback:

```swift
sdk.dotPadAPI.displayTextData(text: "Hello") { brailleUnicode in
    // brailleUnicode: readable braille unicode string for the first display-width chunk
}
```

Internally this shares the same translation path as `translateText(_:completion:)` — the result is identical to the synchronous `displayTextData(text:)` for every language/engine combination, except **Japanese with the `.Dot` engine** (see below), where it awaits a network response before sending to the device.

#### Japanese Remote Translation

`BrailleLanguage.japanese`'s local translator has no Japanese table, so `translateText(_:completion:)` and `displayTextData(text:completion:)` route Japanese text to the remote translation API instead of translating locally. This remote routing applies to Japanese only — every other language still translates fully locally.

```swift
sdk.dotPadAPI.setBrailleLanguage(.japanese)                   // configures the SDK for Japanese in one call

// Japanese has no Grade1/Grade2 concept locally, so BrailleLanguage.japanese has no defaultGradeValue and
// setBrailleLanguage(.japanese) leaves the grade untouched — set it explicitly, it's sent as the request's OPTION value
sdk.dotPadAPI.setBrailleLanguageGrade(gradeValue: 2)
sdk.dotPadAPI.setNumberOfBraillePerLine(20)                   // sent as the request's word-wrap cell count

sdk.dotPadAPI.translateText("こんにちは") { hexString in
    // hexString returned by the remote API
}
sdk.dotPadAPI.displayTextData(text: "こんにちは") { brailleUnicode in
    // translated remotely, then sent to the connected device
}
```

> **Important:** the remote API is only reached through `translateText(_:completion:)` and `displayTextData(text:completion:)`. Other APIs that translate text — the synchronous `displayTextData(text:) -> String`, or any local-translation path — always translate locally regardless of language, and **do not** call the remote API even for Japanese. If your app uses Japanese, make sure every text-to-braille call site uses one of these two async APIs — otherwise Japanese text is silently passed to the SDK's built-in `.Dot` engine, which has no Japanese table and will not produce correct output.

| Method | Description |
|--------|-------------|
| `displayTextData(text: String, completion: @escaping (String) -> Void)` | Translates `text` (locally, or via the remote API for Japanese) and sends the result to the connected device. Returns the braille unicode string for the first display-width chunk via `completion`. |

### 9. Reading BRF / BRL Files

`BrfDocumentReader.readPages(...)` reads a BRF or BRL file (already-translated braille) and splits it into reading pages sized for the device. It does not need a device connection.

```swift
let data = try Data(contentsOf: brfFileURL)

// 20 cells × 1 line — the DotPad braille display
let pages = try BrfDocumentReader.readPages(data: data, width: 20, height: 1)

print(pages.pageCount)          // number of reading pages
let first = pages.cells[0..<(pages.width * pages.height)]   // 6-dot cells of page 0 (bit0 = dot 1 … bit5 = dot 6)

// Save the reading position in the source file, then find the same place again later
let currentPage = 0
let position = pages.anchors[currentPage]       // BrfSourcePosition(line:cell:), Codable
let page = pages.pageIndex(for: position)       // works even after width / height / options change
let printPage = pages.printPages[page]          // print page number from the file, or nil
```

| Member | Description |
|--------|-------------|
| `readPages(data:width:height:options:recoverInvalid:)` | Splits the whole document into pages of `width` × `height` cells. Throws an `NSError` in `BrfDocumentReader.errorDomain`. With `recoverInvalid: true` (default), characters outside the BRF character set become blank cells instead of an error. |
| `BrfReadingPages.cells` | All pages' cells in page → row → column order. Each cell is a 6-dot pattern (`0...63`); blank cells are `0`. |
| `BrfReadingPages.anchors` | Source position (`line`, `cell`, 0-based) of the first content on each page. |
| `BrfReadingPages.printPages` | Print page number each page belongs to, from print page indicator lines (`------#12`), or `nil`. |
| `BrfReadingPages.pageIndex(for:)` | Page that contains a source position — use it to restore a saved reading position. |

| `BrfReaderOptions` | Effect |
|--------------------|--------|
| `[]` (default) | Hides detected page numbers, repeated headers/footers and print page indicator lines; joins source lines where appropriate; wraps at word boundaries. |
| `.keepAnnotations` | Shows page numbers, headers/footers and print page indicator lines. |
| `.disableReflow` | Keeps source line breaks (lines are still split to fit the device width). |
| `.preserveSourcePages` | Starts a new reading page at each source page break. |
| `.disableWordWrap` | Splits at the device width instead of at word boundaries (no content is cut). |

---

## Features

| Feature | Description |
|---------|-------------|
| BLE Scan / Connect | Scan for nearby DotPad devices and connect |
| USB Connect (Mac) | Connect over USB from a Mac app; reconnects automatically when re-plugged |
| macOS Support | Same SDK for iPhone / iPad, Mac Catalyst and native macOS apps |
| Device Info | Check the connected device's name and type |
| Braille Text Output | Convert input text to braille and display on braille cells |
| Graphic Data Output | Send hex data to DotPad320 graphic display |
| All Up / All Down | Raise all pins or reset displays |
| Manual Braille Navigation | Disable auto next/prev on panning key input and trigger it manually |
| Key Press / Release Events | Receive `onKeyDown` / `onKeyUp` callbacks for hardware key state changes |
| Text-to-Braille Translation | Convert text to braille hex data via `translateText`, without a device connection |
| Language List | Discover every supported language via `getBrailleLanguages()` and configure one in a single call via `setBrailleLanguage(_:)` |
| Async Braille Text Output | Translate text (or fetch via the remote API for Japanese) and send it to the connected device via `displayTextData(text:completion:)` |
| Japanese Remote Translation | `BrailleLanguage.japanese` translates Japanese text via a remote API call instead of on-device |
| Function Key Combinations | Separate `KeyCodes` for every function key combination, with and without the panning keys |
| BRF / BRL Reader | Split a BRF / BRL file into device-sized reading pages via `BrfDocumentReader` |

---

## Supported Devices

| Device | Graphic Display | Braille Display |
|--------|:-:|:-:|
| DotPad320 | O | O |
| KM2-20 | - | O |

---

## Code Structure

```
DotPadDemoApp/
├── AppDelegate.swift         # App entry point
├── SceneDelegate.swift       # Scene management
├── ViewController.swift      # Main screen (BLE connection, data output)
├── DotPadSDK.swift           # DotPadAPI singleton wrapper
├── BLEPeripheralCell.swift   # BLE device list cell
└── Base.lproj/
    └── Main.storyboard       # Main UI layout
```

### Key Classes

- **`DotPadSDK`**: Singleton wrapper that manages the `DotPadAPI` instance. Includes device type configuration (`setDeviceType`)
- **`ViewController`**: Implements `DotDeviceMessage` to receive device events (connection/disconnection/key input, etc.). Uses `sdk` property for simplified SDK access
- **`BLEPeripheralCell`**: Table view cell for BLE scan results (device name + RSSI signal strength)

### Callback Events (`DotDeviceMessage`)

Message events and key events are separated into distinct methods.

**`receivedMessageCallBack(_:_:)`** — connection/status events:

| DataCode | Description |
|----------|-------------|
| `Discovery_List` | BLE scan results updated |
| `Connected` | Device connection complete |
| `Disconnected` | Device disconnected |
| `DeviceName` | Device name/type received |
| `FirmwareInfo` | Firmware version received |

**`receivedKeyCallBack(_:_:)`** — hardware key input events:

| KeyCode | Description |
|---------|-------------|
| `PanningLeft` / `PanningRight` | Panning keys |
| `PanningAll` | Both panning keys simultaneously (`msg: "PanningAll"` / `"PanningAllLongPress"`) |
| `KeyFunction1` ~ `KeyFunction4` | Function key press |
| `KeyFunction12` … `KeyFunction1234` | Two or more function keys pressed together — every combination (`KeyFunction12`, `13`, `14`, `23`, `24`, `34`, `123`, `124`, `134`, `234`, `1234`) |
| `LPF1` … `LPF1234` | Left panning key + function keys, in the same combinations |
| `RPF1` … `RPF1234` | Right panning key + function keys, in the same combinations |
| `APF1` … `APF1234` | Both panning keys + function keys, in the same combinations |
| `KeyElse` | Other key input (hex value in `msg`) |

> 2.4.0 added every combination above. Earlier versions had only `KeyFunction12` / `13` / `23` / `24` / `34`, `LPF1` and `RPF4`, and reported the rest as `KeyElse`.

### Key Press / Release Events (`onKeyDown` / `onKeyUp`)

In addition to `receivedKeyCallBack(_:_:)`, `SendDataProtocol` now provides granular key press/release callbacks:

```swift
func onKeyDown(key: DotPadKey, dotKeyBinary: String) {
    // Called when a hardware key is pressed
}

func onKeyUp(key: DotPadKey, dotKeyBinary: String) {
    // Called when a hardware key is released
}
```

- `key`: `DotPadKey` enum — `.KeyFunction1` ~ `.KeyFunction4`, `.PanningLeft`, `.PanningRight`
- `dotKeyBinary`: raw key state as a binary string

Both methods have empty default implementations, so you only need to override the ones you use.

---

## SDK Integration Summary

Minimal flow for integrating the SDK in the demo app:

```swift
// 1. Initialize singleton and register callback delegate
sdk.dotPadAPI.setCallBack(dotDeviceMessage: self)

// 2. BLE scan
sdk.dotPadAPI.dotPadDeviceScan(isScan: true)

// 3. Connect to device (selected from scan results after Discovery_List callback)
let devices = sdk.dotPadAPI.getDeviceFiltered()
sdk.dotPadAPI.connectDevice(peripheral: devices[0].remotePeripheral)

// 4-a. Display braille text
sdk.dotPadAPI.displayTextData(text: "Hello")

// 4-b. Display graphic hex data (DotPad320)
sdk.dotPadAPI.displayGraphicData(data: hexString)

// 5. Manual braille data navigation (optional)
sdk.dotPadAPI.setUseAutoBrailleNextPrev(false)
sdk.dotPadAPI.displayBrailleDataNext()
sdk.dotPadAPI.displayBrailleDataPrev()

// 6. Disconnect
sdk.dotPadAPI.dotPadDisconnect()

// 6-1. USB (Mac only) — see "USB Connection (Mac Only)"
#if targetEnvironment(macCatalyst) || os(macOS)
sdk.dotPadAPI.dotPadUsbScan(isScan: true)
if let usb = sdk.dotPadAPI.getUsbDevices().first {
    sdk.dotPadAPI.connectUsbDevice(usb)
}
#endif

// 7. Text-to-braille translation (optional, no device required)
// Discover supported languages and select one — the SDK configures itself for that language, including its default grade
let languages = sdk.dotPadAPI.getBrailleLanguages()
sdk.dotPadAPI.setBrailleLanguage(.korean)
sdk.dotPadAPI.setNumberOfBraillePerLine(20)
sdk.dotPadAPI.translateText("Hello") { hexString in
    // hexString: translated braille data
}

// 8. Async translate + display in one call (Japanese is translated via a remote API call)
sdk.dotPadAPI.displayTextData(text: "Hello") { brailleUnicode in
    // brailleUnicode: readable braille string for the first display-width chunk
}
```

---

## Troubleshooting

| Symptom | Cause and Solution |
|---------|-------------------|
| Quits on launch: `Library not loaded: @rpath/liblouis.framework` | Make sure `liblouis.xcframework` is added and set to Embed & Sign |
| Mac app quits on launch: `... different Team IDs` | Embed & Sign both frameworks so they are signed with your team, not copied as-is |
| Build error: `no library for this platform was found` | Use the 2.4.0 frameworks — earlier versions have no Mac slices |
| Devices not found during scan | Ensure Bluetooth is ON; `NSBluetoothAlwaysUsageDescription` required in Info.plist. With App Sandbox on Mac, `com.apple.security.device.bluetooth` is required |
| Does not work on simulator | BLE only works on physical iOS devices or a Mac |
| USB device not listed on Mac | Check the cable and port. Run `ls /dev/cu.usbserial-*` in Terminal to see whether the port exists |
| USB item does not connect on Mac | Check whether another app (such as the middleware) is using the port. With App Sandbox, `com.apple.security.device.serial` is required |

