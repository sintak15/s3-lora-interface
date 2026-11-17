#pragma once
#include "../EmojiText.h"
static_assert(EmojiText::match("hello").bytes==0,"Plain text unchanged");
static_assert(EmojiText::match("\xf0\x9f\x91\x8b").bytes==4,"Wave");
static_assert(EmojiText::match("\xf0\x9f\x91\x8b\xf0\x9f\x8f\xbd").bytes==8,"Skin tone is one glyph");
static_assert(EmojiText::match("\xf0\x9f\x87\xba\xf0\x9f\x87\xb8").bytes==8,"US flag");
static_assert(EmojiText::match("5\xef\xb8\x8f\xe2\x83\xa3").bytes==7,"Keycap");
static_assert(EmojiText::match("\xe2\x9d\xa4\xef\xb8\x8e").bytes==0,"Text presentation");
static_assert(EmojiText::match("\xe2\x9d\xa4\xef\xb8\x8f").bytes==6,"Emoji presentation");
static_assert(EmojiText::match("\xf0\x9f\x91\xa8\xe2\x80\x8d\xf0\x9f\x91\xa9\xe2\x80\x8d\xf0\x9f\x91\xa7").bytes==18,"Family ZWJ is one glyph");
