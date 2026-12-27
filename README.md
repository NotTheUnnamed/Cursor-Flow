# Cursor Flow

I made Cursor Flow because I wanted motion blur on my cursor, and seeing the default Windows arrow trail behind a completely different cursor was getting a bit annoying.

It’s a [Windhawk](https://windhawk.net/) mod for Windows. Move your mouse and you’ll see fading copies of your cursor along the path you took. Stop moving and the blur fades away. Your actual cursor stays untouched.

## Install through Windhawk (recommended)

1. [Download Windhawk](https://windhawk.net/) if you haven’t already.
2. Open **Explore** in Windhawk and search for **Cursor Flow**.
3. If you see **Cursor Flow** by **The Unnamed**, click **Details → Install**.

Can’t find it in Explore yet? You can install it from GitHub instead. You only need to use one method.

### Install from GitHub

1. Open [cursor-flow.wh.cpp](cursor-flow.wh.cpp) and click **Copy raw file** in the top right.
2. In Windhawk, click **Create a new mod**. Press **Ctrl+A** in the editor, then **Ctrl+V** to replace the template.
3. Press **Ctrl+B** to compile the mod, then enable **Cursor Flow**.

## Where do I change the settings?

Go to **Home → Cursor Flow → Details → Settings**. I’d start with **Smooth cinematic blur**. If the trail sticks around too long, lower **Persistence**.

Turn off any other cursor blur mods so you don’t get two trails. You can leave your cursor app running.

## Using Mouse X or another cursor app?

Try **Automatic** first. If you still see the wrong cursor, choose **External overlay only** and enter the app’s exact `.exe` name from **Task Manager → Details**. This lets Cursor Flow try to read the cursor from the app’s own window. Windows may show a capture border.

That part is experimental. Some apps draw their cursor directly into a game or hide it from capture. If yours does, choose **Custom image file** and use a transparent PNG or a `.cur` file that matches your cursor.

[Report a bug](https://github.com/NotTheUnnamed/Cursor-Flow/issues)

Inspired by [Pointer Afterimage Motion Blur](https://windhawk.net/mods/pointer-afterimage-motion-blur).

© 2026 The Unnamed · [The Unnamed Proprietary License 1.0](LICENSE.md)
