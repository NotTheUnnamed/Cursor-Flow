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

**Hide Windows cursor during fast movement** is on by default in 1.0.3. With **Automatic** or **Live Windows cursor only**, your Windows pointer hides above **2,500 pixels per second** while the trail is visible. Raise **Hide above speed** if it happens too often.

When you slow down or stop, Cursor Flow reloads your saved Windows pointer scheme. Turn hiding off if another app replaces your Windows pointers. It can’t hide a separate Mouse X overlay.

If the cursor stays hidden after a crash, restart the mod. You can also press **Win+R**, enter `main.cpl` and reapply your scheme under **Pointers**.

Turn off any other cursor blur mods so you don’t get two trails. You can leave your cursor app running.

## Using Mouse X or another cursor app?

In **Automatic**, enter the app’s exact `.exe` name from **Task Manager → Details**. Cursor Flow will try that app first and fall back to the Windows pointer. Leave the name blank to skip overlay capture, or pick **External overlay only** to skip the Windows pointer.

Overlay capture is experimental. If Windows requires a border, turn on **Allow Windows capture border if required** to let it start. If your app draws directly into a game or blocks capture, choose **Custom image file** and use a matching transparent PNG or CUR file.

[Report a bug](https://github.com/NotTheUnnamed/Cursor-Flow/issues)

Inspired by [Pointer Afterimage Motion Blur](https://windhawk.net/mods/pointer-afterimage-motion-blur).

© 2026 The Unnamed · [The Unnamed Proprietary License 1.0](LICENSE.md)
