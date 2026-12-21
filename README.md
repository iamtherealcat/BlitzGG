# BLITZ.CC Loader · Dear ImGui

![BLITZ.CC interface on the Code Engine background](docs/preview.png)

An animated two-screen Windows interface in C++20 with a DirectX 11 renderer. The project uses the BLITZ.CC name shown in the interface. Existing links and build filenames retain the original BlitzGG identifier.

## Try it

1. Drag the artwork or click to change cards. English is the default. Use the flag to switch languages.
2. Select **Continue** or press Enter with a text field active. Leave both fields empty or use fictitious input.
3. Scroll the product list, select a row and try the small pager below the banner. Drag the lower-left strip to reveal the second switch.
4. Select **Continue** to see a four-second simulated load. Escape dismisses the overlay or returns to the first screen.

The switches and status indicators update the interface locally. There is no authentication service, account storage, network connection or interaction with games.

## Build

Open [BlitzGG.sln](BlitzGG.sln) in **Visual Studio 2026**, with **Desktop development with C++**, MSVC v145 and a Windows SDK. Select **Release | x64** and press **Ctrl+F5**. The output is `bin/Release/BlitzGG.exe`.

Run `.\build.ps1 -Test` in PowerShell 7 to build and run the offline timeline and simulated input checks. Run the application with `--capture` to save selected UI states under `work/previews`.

## Source layout

- [framework/gui.cpp](framework/gui.cpp) contains the screen logic and artwork. [framework/widgets](framework/widgets) contains the controls.
- [framework/main.cpp](framework/main.cpp) handles the window. [framework/helpers](framework/helpers) contains the DirectX renderer.
- [framework/tests](framework/tests) drives the offline checks. [framework/settings](framework/settings) holds the build properties.

## Reference and credits

Based on [Past Owl's loader showcase](https://www.youtube.com/watch?v=B6SdosHnjc0). This unofficial study includes an animated guest avatar and original geometric placeholders for the game illustrations. No video frames are embedded. The artwork, trademarks and design in the reference remain with their respective owners.

See the licenses for [Dear ImGui](thirdparty/imgui/LICENSE.txt), [Inter](framework/data/fonts/Inter-OFL.txt) and [Font Awesome](framework/data/fonts/FontAwesome-LICENSE.txt).
