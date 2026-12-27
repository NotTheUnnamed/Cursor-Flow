# Cursor Flow

I made Cursor Flow because I wanted motion blur on my cursor, and seeing the default Windows arrow trail behind a completely different cursor was getting a bit annoying.

It’s a [Windhawk](https://windhawk.net/) mod for Windows. Move your mouse and you’ll see fading copies of your cursor along the path you took. Stop moving and the blur fades away. Your actual cursor stays untouched.

**[Open the mod source](cursor-flow.wh.cpp)** · [Get Windhawk](https://windhawk.net/) · [Report a bug](https://github.com/NotTheUnnamed/Cursor-Flow/issues)

## How do I install it?

1. Install Windhawk if you haven’t already. Open it and click **Create a new mod**.
2. Open [cursor-flow.wh.cpp](cursor-flow.wh.cpp) and click **Copy raw file** in the top right.
3. In Windhawk, press **Ctrl+A**, paste the whole file and press **Ctrl+B** to compile it.
4. Enable Cursor Flow and turn off any other cursor blur mods. You can leave your cursor app running.

Already installed it? Go to **Home → Cursor Flow → Details → Settings**. I’d start with **Smooth cinematic blur**. If the trail sticks around too long, lower **Persistence**.

## Using Mouse X or another cursor app?

Try **Automatic** first. If you still see the wrong cursor, choose **External overlay only** and enter the app’s exact `.exe` name from **Task Manager → Details**. This lets Cursor Flow try to read the cursor from the app’s own window. Windows may show a capture border.

That part is experimental. Some apps draw their cursor directly into a game or hide it from capture. If yours does, choose **Custom image file** and use a transparent PNG or a `.cur` file that matches your cursor.

Inspired by [Pointer Afterimage Motion Blur](https://windhawk.net/mods/pointer-afterimage-motion-blur).

© 2026 The Unnamed · [The Unnamed Proprietary License 1.0](LICENSE.md)
