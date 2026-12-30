# Cursor Flow

I made [Cursor Flow](https://windhawk.net/mods/cursor-flow) because my cursor app drew one pointer and Windows reported another. I wanted the blur to match the pointer I could see.

**1.0.4** follows the path the mouse takes between frames. Each frame blends the cursor’s colors over the last 24 ms of movement. A quick turn bends the blur. Stop moving and it clears within one exposure.

![Cursor Flow 1.0.3 and 1.0.4 rendering the same straight and curved movements with a white arrow and a blue ring](assets/comparison.png)

[Watch the slow-motion comparison](assets/comparison.mp4) · The two renderers use the same scripted paths and their respective default settings. The examples are enlarged 3×.

## Install

1. [Download Windhawk](https://windhawk.net/) and open **Explore**.
2. Search for **Cursor Flow** by **The Unnamed**. While [the submission](https://github.com/ramensoftware/windhawk-mods/pull/9379) is under review, use Windhawk 2.0 beta 1 or newer and enable **Show external mods** in Settings.
3. Open **Details** and select **Install** or **Update**. Check the displayed version, as the external catalog can lag behind this repository.

Turn off any other cursor blur mods. You can keep your cursor app running.

## Tune the blur

Open **Home → Cursor Flow → Details → Settings**. Start with **Motion blur**, **Continuous** and a **Pointer gap** of **0 px**. If you updated from 1.0.3, your saved 42 ms exposure and 5 px gap can make the effect look longer and more detached than the new defaults.

| Feel | Exposure | Maximum blur length | Opacity | Shutter profile |
| --- | ---: | ---: | ---: | --- |
| Short and crisp | 12 ms | 72 px | 45% | Linear |
| Everyday defaults | 24 ms | 144 px | 55% | Smooth |
| Longer sweep | 38 ms | 220 px | 62% | Smooth |

**Exposure** sets how long movement stays visible. **Maximum blur length** limits how far it stretches, even around a bend. **Opacity** sets the peak visibility. **Blur strength** helps fast strokes stay visible. Start at 100% and lower it if flicks look too bright.

- For softer edges, try **Motion + Gaussian** with **Edge softness** at 15%. You can change the softness without changing the exposure.
- To keep small movements clear, raise **Start blurring at**. The blur reaches full opacity at **Full opacity at**.
- For individual copies, choose **Afterimages**. **Maximum afterimages** controls the copy count. Continuous motion fills the path automatically.
- To reduce CPU use, try 60 FPS or a shorter length limit. **Maximum overlay area** drops older movement first when a large cursor or a diagonal flick hits the limit.

## Choose the cursor image

**Automatic** starts with the Windows pointer. Enter the cursor app’s exact `.exe` name from **Task Manager → Details** to try the app’s overlay first. Leave the name blank to skip window capture.

### MouseX and other overlays

To verify capture, choose **External overlay only**, keep the executable name filled in, clear the custom image path and select **No trail** as the fallback. Move the mouse. In Windhawk’s debug log, `Source 2` means Cursor Flow received an image from the external window. The blur can keep following the mouse between image updates.

Overlay capture is experimental. On Windows 11, leave **Allow Windows capture border if required** off to skip capture when Windows requires a border. On Windows 10, allow the border to try capture. Large overlays need an explicit executable name and use more GPU memory.

### Custom file

If an app blocks capture or draws directly into a game, choose **Custom image file** and enter the full path to a transparent PNG or CUR. For a centered 32 × 32 PNG, set both hotspot values to `16`. For an arrow, use the coordinates of its tip. CUR files carry their own hotspot.

## Optional pointer hiding

**Hide Windows cursor during fast movement** is off by default. It works with the native Windows pointer, including when **Automatic** selects it. At the default threshold of 2,500 px/s, the mod can hide the system pointer while the blur is visible. **Pointer detail while hidden** controls how much of the cursor you see at the front. A separate overlay stays visible.

Leave hiding off with **Mouse Cursor Themes**, **Cursor Theme Sync**, **Language Cursor** or another app that replaces Windows pointers. Restoring your saved Windows scheme can undo changes made by those tools. If that happens, turn hiding off and reapply your theme.

If a crash leaves the pointer invisible, restart the mod or press **Win+R**, enter `main.cpl` and reapply your scheme under **Pointers**.

## Test the renderer

The mod is a single [Windhawk source file](cursor-flow.wh.cpp). The [tests](tests) build with Windhawk’s compiler and editor stubs. They exercise the blur with synthetic paths and test the Windows image cache, PNG decoding and presentation in a hidden window. They leave your system cursors and active mods alone.

Run the tests from the repository root in PowerShell, substituting your installation path if needed.

```powershell
.\tests\run.ps1 -Windhawk "C:\Program Files\Windhawk"
```

[Report a bug](https://github.com/NotTheUnnamed/Cursor-Flow/issues) · Inspired by [Pointer Afterimage Motion Blur](https://windhawk.net/mods/pointer-afterimage-motion-blur) by sidlikesgrapess.

© 2026 The Unnamed · [The Unnamed Proprietary License 1.0](LICENSE.md)
