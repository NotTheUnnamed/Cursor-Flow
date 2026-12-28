# Cursor Flow

I made Cursor Flow because I wanted motion blur on my cursor, and seeing the default Windows arrow trail behind a completely different cursor was getting a bit annoying.

It’s a [Windhawk](https://windhawk.net/) mod for Windows. Move your mouse and you’ll see fading copies of your cursor along the path you took. Stop moving and the blur fades away.

## How do I install it?

1. [Download Windhawk](https://windhawk.net/) if you haven’t already.
2. Open **Explore** in Windhawk and search for **Cursor Flow**.
3. Look for [Cursor Flow](https://windhawk.net/mods/cursor-flow) by **The Unnamed** and click **Details → Install**.

If it doesn’t show up yet, check back once it’s listed in Windhawk.

## Where do I change the settings?

Go to **Home → Cursor Flow → Details → Settings**. Pick **Motion + Gaussian** for a smooth trail with soft edges. The defaults in 1.0.3 are **115% blur strength** and **42 ms of persistence**. If you want a shorter trail, lower **Persistence**.

**Hide Windows cursor during fast movement** is off by default. If you turn it on, the Windows pointer hides above 2,500 pixels per second while the trail is visible. This works with the Windows pointer in **Automatic** or **Live Windows cursor only**. It can't hide a separate overlay.

Leave hiding off if you use **Mouse Cursor Themes**, **Cursor Theme Sync**, **Language Cursor** or another app that replaces Windows pointers. When you slow down, Windows reloads your saved scheme and can undo those changes. If that happens, turn hiding off and reapply your cursor theme.

If a crash leaves the pointer invisible, restart the mod or press **Win+R**, enter `main.cpl` and reapply your scheme under **Pointers**.

Turn off any other cursor blur mods so you don’t get two trails. You can leave your cursor app running.

## Using MouseX or another cursor app?

**Automatic** uses the Windows pointer unless you enter the cursor app's exact `.exe` name from **Task Manager → Details**. With a name set, it tries the app first and falls back to Windows.

To check which cursor you're getting, choose **External overlay only**, keep the app's name filled in and leave the custom file path blank. Set the fallback to **No trail**. Move the mouse and check that the trail matches your custom cursor. In Windhawk's debug log, `Source 2` means Cursor Flow picked up an image from the external window.

Overlay capture is experimental. On Windows 11, leave **Allow Windows capture border if required** off to skip capture when Windows requires a border. On Windows 10, you'll need to allow the border to try capture. If your app draws directly into a game or blocks capture, choose **Custom image file** and use a matching transparent PNG or CUR.

[Report a bug](https://github.com/NotTheUnnamed/Cursor-Flow/issues)

Inspired by [Pointer Afterimage Motion Blur](https://windhawk.net/mods/pointer-afterimage-motion-blur).

© 2026 The Unnamed · [The Unnamed Proprietary License 1.0](LICENSE.md)
