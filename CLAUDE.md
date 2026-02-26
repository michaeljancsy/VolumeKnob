# VolumeKnob

AUv3 audio effect plugin (volume control) for macOS, iOS, and visionOS. Built with Apple's Audio Unit Extension framework.

## Build

Xcode project — no CMake or external package managers. Open `VolumeKnob.xcodeproj` or build from CLI:

```bash
xcodebuild -project VolumeKnob.xcodeproj -scheme VolumeKnob build
xcodebuild -project VolumeKnob.xcodeproj -scheme VolumeKnob test   # runs unit + UI tests
```

Requires Xcode with Swift 5.0+ and C++20 support. Deployment targets: macOS 26.2+, iOS 26.2+, visionOS 26.2+.

## Architecture

- **Swift + SwiftUI** for all UI and host app logic
- **C++20** for the real-time DSP kernel (no ObjC — render-thread safe)
- **Bridging header** (`VolumeKnobExtension-Bridging-Header.h`) for Swift ↔ C++ interop

## Project Structure

```
VolumeKnob/                  Host app — loads and tests the AU extension
  Model/                     AudioUnitHostModel, AudioUnitViewModel
  Common/Audio/              SimplePlayEngine (AVAudioEngine wrapper)
  Common/MIDI/               MIDIManager
VolumeKnobExtension/         The AU plugin itself
  DSP/                       VolumeKnobExtensionDSPKernel.hpp — core audio processing
  Parameters/                Parameter addresses (.h) and specs (.swift)
  UI/                        SwiftUI views (ParameterSlider, MainView)
  Common/Audio Unit/         VolumeKnobExtensionAudioUnit.swift — AUAudioUnit subclass
  Common/DSP/                AUProcessHelper.hpp, BufferedAudioBus.hpp
  Common/UI/                 AudioUnitViewController, ObservableAUParameter
  Common/Parameters/         ParameterSpecBase (result-builder DSL)
VolumeKnobTests/             Unit tests (Swift Testing)
VolumeKnobUITests/           UI tests (XCUITest)
```

## Parameter System

Parameters are defined in three layers that must stay in sync:

1. **C header** (`VolumeKnobExtensionParameterAddresses.h`) — `NS_ENUM` with address values
2. **Swift spec** (`Parameters.swift`) — `ParameterSpec` with range, default, units
3. **C++ kernel** (`VolumeKnobExtensionDSPKernel.hpp`) — `setParameter`/`getParameter` switch cases

Currently one parameter: `gain` (address 0, linear 0.0–1.0, default 0.25).

## DSP Conventions

- The kernel class (`VolumeKnobExtensionDSPKernel`) is pure C++ — no ObjC runtime calls, safe for the real-time audio thread
- Processing is sample-by-sample per channel in `process()`
- Bypass copies input to output unchanged
- `AUProcessHelper` handles event-driven rendering and parameter automation

## Dependencies

No external dependencies. Uses only Apple frameworks: AudioToolbox, AVFoundation, CoreAudioKit, CoreMIDI, SwiftUI, Combine.

## Plugin Identity

- Type: `aufx` (effect)
- Manufacturer: `A000`
- Subtype: `0000`
