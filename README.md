# Cursor Flow

I made Cursor Flow because I wanted motion blur on my cursor, and seeing the default Windows arrow trail behind a completely different cursor was getting a bit annoying.

It’s a [Windhawk](https://windhawk.net/) mod for Windows. Move your mouse and you’ll see fading copies of your cursor along the path you took. Stop moving and the blur fades away.

## How do I install it?

1. [Download Windhawk](https://windhawk.net/) if you haven’t already.
2. Open **Explore** in Windhawk and search for **Cursor Flow**.
3. Look for [Cursor Flow](https://windhawk.net/mods/cursor-flow) by **The Unnamed** and click **Details → Install**.

If it doesn’t show up yet, check back once it’s listed in Windhawk.

## Where do I change the settings?

Go to **Home → Cursor Flow → Details → Settings**. Pick **Motion blur** for a smooth trail, **Gaussian blur** for soft edges or **Box blur** for a more even blur. Want a smooth trail with soft edges? Try **Motion + Gaussian**.

Adjust **Blur strength** to change the effect. If your trail sticks around too long, lower **Persistence**.

Want just the blur when you flick your mouse? Turn on **Hide Windows cursor during fast movement**. It kicks in at **2,500 pixels per second** and brings the pointer back when you slow down or stop. Raise **Hide above speed** if it happens too often.

This is off by default and only works with standard Windows pointers in **Automatic** or **Live Windows cursor only**. It temporarily swaps the pointer for a blank one, so leave it off if another app swaps your pointers. It can’t hide a separate Mouse X overlay.

If Windhawk closes mid-flick and the cursor stays hidden, press **Win+R**, enter `main.cpl` and reapply your scheme under **Pointers**.

Turn off any other cursor blur mods so you don’t get two trails. You can leave your cursor app running.

## Using Mouse X or another cursor app?

Try **Automatic** first. If you still see the wrong cursor, choose **External overlay only** and enter the app’s exact `.exe` name from **Task Manager → Details**. This lets Cursor Flow try to read the cursor from the app’s own window. Windows may show a capture border.

That part is experimental. Some apps draw their cursor directly into a game or hide it from capture. If yours does, choose **Custom image file** and use a transparent PNG or a `.cur` file that matches your cursor.

[Report a bug](https://github.com/NotTheUnnamed/Cursor-Flow/issues)

Inspired by [Pointer Afterimage Motion Blur](https://windhawk.net/mods/pointer-afterimage-motion-blur).

© 2026 The Unnamed · [The Unnamed Proprietary License 1.0](LICENSE.md)
