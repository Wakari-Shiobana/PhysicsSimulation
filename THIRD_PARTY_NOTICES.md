# Third-Party Notices

This project contains or depends on the third-party components listed below.
Each component remains under its own license; the MIT license in `LICENSE`
applies only to the code written for this project.

## Bundled source code

| Component | Version | License | Location |
|---|---|---|---|
| Dear ImGui | 1.93.2 WIP | MIT | `third_party/imgui/` |
| miniaudio | 0.11.26 | Public domain (Unlicense) / MIT No Attribution | `third_party/miniaudio/` |
| stb (bundled with Dear ImGui: imstb_rectpack.h, imstb_textedit.h, imstb_truetype.h) | — | Public domain / MIT | `third_party/imgui/` |

## Build-time dependencies (fetched by xmake, not redistributed here)

| Component | License |
|---|---|
| GLFW | zlib/libpng |
| GLAD | MIT |
| GLM | MIT |

---

## Dear ImGui — MIT License

Copyright (c) 2014-2025 Omar Cornut

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

---

## miniaudio — Public Domain (Unlicense)

This is free and unencumbered software released into the public domain.

Anyone is free to copy, modify, publish, use, compile, sell, or distribute this
software, either in source code form or as a compiled binary, for any purpose,
commercial or non-commercial, and by any means.

In jurisdictions that recognize copyright laws, the author or authors of this
software dedicate any and all copyright interest in the software to the public
domain. We make this dedication for the benefit of the public at large and to
the detriment of our heirs and successors. We intend this dedication to be an
overt act of relinquishment in perpetuity of all present and future rights to
this software under copyright law.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

For more information, please refer to <https://unlicense.org>

> miniaudio is dual-licensed and may alternatively be used under the
> MIT No Attribution (MIT-0) license. See https://github.com/mackron/miniaudio.

---

## Audio assets (`assets/music/`)

The two audio files shipped with this project are **commercial recordings**.
They are **not** covered by any license granted here, and they must not be
redistributed with this repository.

- `assets/music/half_life_gone.mp3`
- `assets/music/good_men_song.mp3`

Replace them with public-domain / CC0 music (for example FreePD or
OpenGameArt CC0 tracks) before publishing the project, and record the new
track's source and license here. Tracks released under CC BY additionally
require crediting the original author.
