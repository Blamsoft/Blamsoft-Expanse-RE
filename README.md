# Expanse Hyperwave Synthesizer (Reason Rack Extension)

Source code for **Expanse Hyperwave Synthesizer**, a Rack Extension for Reason by [Blamsoft, Inc.](https://blamsoft.com), released under the MIT license.

> Expanse brings wavetable synthesis in Reason to the next level. At the heart of Expanse are four wavetable oscillators with waveform modifiers, an additive engine, and modern unison capabilities.
>
> (From the user manual.)

- Product ID: `com.blamsoft.Expanse` (from `Expanse/RackExtension/info.lua`)
- Version string in `info.lua`: `3.2.0d1`
- Platform: Reason Rack Extension (built with the Reason Studios RE SDK)

## License

The code in this repository is released under the [MIT License](LICENSE).

`PolyCV/ReferenceImplementation/PolyCV.cpp` and `PolyCV.h` are Blamsoft's PolyCV reference implementation and carry their own MIT notice in the file header.

## The Reason Studios RE SDK is not included

This repository does **not** contain the Reason Studios Rack Extension (Jukebox) SDK. To build this project you must download the SDK separately from Reason Studios and use it under the Reason Studios SDK license agreement. Source files `#include` SDK headers such as `Jukebox.h`, which come from that SDK.

## Repository layout

The layout mirrors Blamsoft's internal source tree, so the relative paths inside the build scripts keep working.

```
Expanse/RackExtension/   Rack Extension source, build scripts and Lua definitions
Expanse/Manual/          user manual (PDF)
Expanse/Oversampler/     oversampling code that the RE build compiles in
PolyCV/ReferenceImplementation/   PolyCV.cpp / PolyCV.h
```

## Building

This section only describes the build files that are in this repository. See the Reason Studios SDK documentation for how the SDK's build tools work.

1. Download the Reason Studios RE SDK from Reason Studios.
2. `Expanse/RackExtension/build45.py` sets `JUKEBOX_SDK_DIR = "../../SDK4"`. Relative to `Expanse/RackExtension/`, that points to a folder named `SDK4` at the root of this repository. Put the SDK there (the folder is ignored by git), or edit that line to point at your SDK.
3. `build45.py` imports the SDK's build tool from `<SDK dir>/Tools/Build` and runs it with the arguments you give it.
4. Windows: `vcvars64.bat` and `local45.bat` are Blamsoft's helper scripts. `local45.bat` runs `python build45.py Win local45 64 Deployment`.
5. A Visual Studio solution is included: `Expanse.sln`.
6. An Xcode project is included: `Expanse.xcodeproj`.
7. A `Makefile` is included in `Expanse/RackExtension/`.
8. `copy64r.bat` / `copy64d.bat` copy a finished build into Blamsoft's local Rack Extensions development folder. They contain Blamsoft's own Windows paths, so edit them for your machine.

## What is not in this repository

- The Reason Studios RE SDK, including SDK headers and libraries, the Jukebox SDK build tools and the RE2D tools.
- The GUI resource files under `RackExtension/GUI/resources/` (3D models, materials, scene graphs and textures), other than the Lua GUI scripts. Many of these are standard Reason Studios GUI assets, so they were left out. This repository therefore does not contain everything needed to produce a finished, installable device. The `GUI2D/` image files were left out for the same reason.
- Factory patches (`Resources/Public/`).
- Binary build output, source art (Photoshop and Illustrator files), demo songs, tutorials, and business documents.

## Support and contributions

This code is published as-is, without warranty (see [LICENSE](LICENSE)). Questions: https://blamsoft.com
