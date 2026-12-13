# Third-party notices

PocketOBI-BSL itself is licensed under the PolyForm Noncommercial License 1.0.0 (see
[LICENSE](LICENSE)). The following third-party components are bundled in PocketOBI-BSL and
remain under their own licenses. PolyForm Noncommercial does **not** apply to them.

Libraries the build downloads (Adafruit GFX, Adafruit ST7735 and ST7789, RotaryEncoder,
XPT2046_Touchscreen, see `platformio.ini`) are not bundled here; they keep their own licenses.

--------------------------------------------------------------------------------

## Noto Sans CJK JP / KR / SC / TC and Fusion Pixel (glyph bitmaps in `glyphs_ja.h`, `glyphs_ko.h`, `glyphs_zh.h` and `glyphs_zh_tw.h`, Asia build only)

The Japanese, Korean and Chinese characters of the `ENABLE_CJK` (Asia) build are 1-bit bitmaps: the
16 px cell from Noto Sans JP Medium, Noto Sans KR Medium, Noto Sans SC Medium and Noto Sans TC Medium (Noto Sans CJK, version 2.004),
the 12 px cell from Fusion Pixel 12px monospaced, Japanese, Korean, Simplified Chinese and Traditional Chinese (Taiwan) variants (release
2026.09.25; its Hangul comes from Galmuri). They are a modified form of the fonts and stay
under the SIL Open Font License 1.1, reproduced below. The standard build contains none of them.

  https://github.com/notofonts/noto-cjk
  Copyright 2014-2021 Adobe (http://www.adobe.com/). Noto is a trademark of Google Inc.

  https://github.com/TakWolf/fusion-pixel-font
  Copyright (c) 2022, TakWolf (https://takwolf.com).
  Fusion Pixel merges glyphs from Ark Pixel Font (Copyright (c) 2021, TakWolf), Cubic 11
  (Copyright (c) 2005 M+ FONTS PROJECT, (C) 2002-2004 COZ) and Galmuri (Copyright (c)
  2019-2025 Lee Minseo), all under the SIL Open Font License 1.1.

--------------------------------------------------------------------------------

## SIL Open Font License 1.1 (applies to the Noto Sans CJK JP / KR / SC / TC and Fusion Pixel glyphs above)

This Font Software is licensed under the SIL Open Font License,
Version 1.1.

This license is copied below, and is also available with a FAQ at:
http://scripts.sil.org/OFL

-----------------------------------------------------------
SIL OPEN FONT LICENSE Version 1.1 - 26 February 2007
-----------------------------------------------------------

PREAMBLE
The goals of the Open Font License (OFL) are to stimulate worldwide
development of collaborative font projects, to support the font
creation efforts of academic and linguistic communities, and to
provide a free and open framework in which fonts may be shared and
improved in partnership with others.

The OFL allows the licensed fonts to be used, studied, modified and
redistributed freely as long as they are not sold by themselves. The
fonts, including any derivative works, can be bundled, embedded,
redistributed and/or sold with any software provided that any reserved
names are not used by derivative works. The fonts and derivatives,
however, cannot be released under any other type of license. The
requirement for fonts to remain under this license does not apply to
any document created using the fonts or their derivatives.

DEFINITIONS
"Font Software" refers to the set of files released by the Copyright
Holder(s) under this license and clearly marked as such. This may
include source files, build scripts and documentation.

"Reserved Font Name" refers to any names specified as such after the
copyright statement(s).

"Original Version" refers to the collection of Font Software
components as distributed by the Copyright Holder(s).

"Modified Version" refers to any derivative made by adding to,
deleting, or substituting -- in part or in whole -- any of the
components of the Original Version, by changing formats or by porting
the Font Software to a new environment.

"Author" refers to any designer, engineer, programmer, technical
writer or other person who contributed to the Font Software.

PERMISSION & CONDITIONS
Permission is hereby granted, free of charge, to any person obtaining
a copy of the Font Software, to use, study, copy, merge, embed,
modify, redistribute, and sell modified and unmodified copies of the
Font Software, subject to the following conditions:

1) Neither the Font Software nor any of its individual components, in
Original or Modified Versions, may be sold by itself.

2) Original or Modified Versions of the Font Software may be bundled,
redistributed and/or sold with any software, provided that each copy
contains the above copyright notice and this license. These can be
included either as stand-alone text files, human-readable headers or
in the appropriate machine-readable metadata fields within text or
binary files as long as those fields can be easily viewed by the user.

3) No Modified Version of the Font Software may use the Reserved Font
Name(s) unless explicit written permission is granted by the
corresponding Copyright Holder. This restriction only applies to the
primary font name as presented to the users.

4) The name(s) of the Copyright Holder(s) or the Author(s) of the Font
Software shall not be used to promote, endorse or advertise any
Modified Version, except to acknowledge the contribution(s) of the
Copyright Holder(s) and the Author(s) or with their explicit written
permission.

5) The Font Software, modified or unmodified, in part or in whole,
must be distributed entirely under this license, and must not be
distributed under any other license. The requirement for fonts to
remain under this license does not apply to any document created using
the Font Software.

TERMINATION
This license becomes null and void if any of the above conditions are
not met.

DISCLAIMER
THE FONT SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO ANY WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT
OF COPYRIGHT, PATENT, TRADEMARK, OR OTHER RIGHT. IN NO EVENT SHALL THE
COPYRIGHT HOLDER BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
INCLUDING ANY GENERAL, SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL
DAMAGES, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF THE USE OR INABILITY TO USE THE FONT SOFTWARE OR FROM
OTHER DEALINGS IN THE FONT SOFTWARE.

--------------------------------------------------------------------------------

## Fritzing parts (the wiring drawings in `docs/img/`: `bsl_carrier_wiring.png`, `cyd_npn_wiring.png`, `cyd_npn_perfboard.png`)

The board and component graphics in these drawings come from the Fritzing parts library, under the Creative
Commons Attribution-ShareAlike 3.0 license (CC BY-SA 3.0); the drawings that use them are shared under the same
license. The battery drawing and the wire layout are ours.

  https://github.com/fritzing/fritzing-parts
  https://creativecommons.org/licenses/by-sa/3.0/
