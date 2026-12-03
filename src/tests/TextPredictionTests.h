#ifndef CYD_TEXT_PREDICTION_TESTS_H
#define CYD_TEXT_PREDICTION_TESTS_H
#include "../PredictionDictionary.h"
namespace TextPredictionTests {
using namespace TextPrediction;
constexpr Result query(const char* text) { return suggest(PredictionDictionary::english, text, length(text)); }
constexpr bool contains(const Result& result, const char* word) {
  for (size_t i = 0; i < result.count; ++i) if (same(result.words[i], word)) return true;
  return false;
}
constexpr bool edit(const char* text, size_t cursor, const char* word, const char* expected, size_t expectedCursor) {
  const auto result = suggest(PredictionDictionary::english, text, cursor);
  for (size_t i = 0; i < result.count; ++i) if (same(result.words[i], word)) {
    char output[234] = {}; size_t next = 0;
    return apply(text, cursor, result, i, output, sizeof(output), next) && same(output, expected) && next == expectedCursor;
  }
  return false;
}
constexpr bool dictionaryValid() {
  if (PredictionDictionary::count < 6000) return false;
  for (size_t i = 0; i < PredictionDictionary::count; ++i) {
    const auto entry = PredictionDictionary::index[i];
    if (entry.offset >= sizeof(PredictionDictionary::words) || entry.rank >= PredictionDictionary::count) return false;
    const char* word = PredictionDictionary::words + entry.offset;
    const size_t n = length(word, wordBytes - 1);
    if (!n || n == invalid) return false;
    if (i) {
      const char* before = PredictionDictionary::words + PredictionDictionary::index[i - 1].offset;
      size_t at = 0;
      while (before[at] && before[at] == word[at]) ++at;
      if (uint8_t(before[at]) >= uint8_t(word[at])) return false;
    }
  }
  return true;
}
static_assert(dictionaryValid(), "Flash dictionary has sorted bounded offsets and frequency ranks");
static_assert(query("").count == 3 && same(query("").words[0], "I") && contains(query(""), "We"), "Blank message offers individual starting words");
constexpr bool singleWordsOnly() {
  for (const auto& context : contexts) for (const auto* word : context.after)
    for (size_t i = 0; word[i]; ++i) if (!wordChar(word[i])) return false;
  return true;
}
static_assert(singleWordsOnly(), "Next-word suggestions never insert quick phrases");
static_assert(contains(query("mee"), "meet") && contains(query("mee"), "meeting"), "Common word completions are available");
static_assert(same(query("mee").words[0], "meet") && same(query("MEE").words[0], "MEET") && same(query("Mee").words[0], "Meet"), "Frequency priority and typed capitalization are preserved");
static_assert(contains(query("i"), "I") && contains(query("i'"), "I'm"), "English pronoun and contractions retain capitalization");
static_assert(same(query("on my ").words[0], "way") && same(query("on my w").words[0], "way"), "Two-word context works before and during completion");
static_assert(same(query("see you ").words[0], "soon") && same(query("I'm ").words[0], "here"), "Common next-word contexts and contractions work");
static_assert(same(query("see you. ").words[0], "I"), "Sentence punctuation clears the old context");
static_assert(edit("mee", 3, "meet", "meet ", 5), "Completion adds a single space at end of input");
static_assert(edit("", 0, "I", "I ", 2), "A single starting word is inserted as a draft");
static_assert(edit("on my ", 6, "way", "on my way ", 10), "Next word appends at a word boundary");
static_assert(edit("meeZZ later", 3, "meet", "meet later", 5), "Mid-word edit replaces the suffix and preserves later text");
static_assert(edit("mee, later", 3, "meet", "meet, later", 4), "Punctuation stays attached");
static_assert(edit("mee   later", 3, "meet", "meet   later", 5), "Existing spaces are not duplicated or removed");
static_assert(edit("\xf0\x9f\x98\x80 mee", 8, "meet", "\xf0\x9f\x98\x80 meet ", 10), "UTF-8 emoji bytes survive completion");
static_assert(byteCursor("\xf0\x9f\x98\x80 mee", 5) == 8 && characterCursor("\xf0\x9f\x98\x80 meet ", 10) == 7, "LVGL character cursor converts correctly to byte edits");
static_assert(edit("caf\xc3\xa9 mee", 9, "meet", "caf\xc3\xa9 meet ", 11), "Accented earlier text is preserved");
static_assert(byteCursor("\xf0\x9f\x91\xa9\xe2\x80\x8d\xf0\x9f\x92\xbb mee", 7) == 15, "ZWJ sequences use Unicode character positions rather than byte positions");
static_assert(query("N0ABC").count == 0 && query("my_name").count == 0 && query("user@example").count == 0 && query("https://mee").count == 0, "Mixed callsigns, identifiers and URLs are not completed");
static_assert(query("zzqxy").count == 0, "Unknown words remain freely editable");
static_assert(suggest(PredictionDictionary::english, "\xf0\x9f\x98\x80 mee", 1).count == 0, "Never split an emoji at an invalid byte cursor");
static_assert(query("\xc0\xaf mee").count == 0 && query("\xed\xa0\x80 mee").count == 0 && query("\xf4\x90\x80\x80 mee").count == 0, "Malformed UTF-8 is never rewritten");
constexpr bool rejectsStale() {
  const auto result = query("mee"); char output[234] = {'x'}; size_t next = 0;
  return !apply("met", 3, result, 0, output, sizeof(output), next) &&
         !apply("mee", 2, result, 0, output, sizeof(output), next) &&
         !apply("mee", 3, result, 3, output, sizeof(output), next) &&
         !apply("mee", 3, result, 0, output, 4, next) && output[0] == 'x';
}
static_assert(rejectsStale(), "Stale text/cursor, invalid choices and short buffers cannot edit a draft");
constexpr bool byteLimit() {
  char input[235] = {}, output[234] = {}; size_t next = 0;
  for (size_t i = 0; i < 229; ++i) input[i] = ' ';
  input[229] = 'm'; input[230] = input[231] = 'e';
  auto result = query(input);
  if (result.count != 1 || !same(result.words[0], "meet") || !apply(input, 232, result, 0, output, sizeof(output), next)) return false;
  if (length(output) != 233 || next != 233 || output[232] != 't') return false;
  for (size_t i = 0; i < 232; ++i) input[i] = ' ';
  input[232] = 'i'; input[233] = 0;
  result = query(input);
  if (result.count != 1 || !apply(input, 233, result, 0, output, sizeof(output), next) || output[232] != 'I') return false;
  input[233] = 'x'; input[234] = 0;
  return query(input).count == 0;
}
static_assert(byteLimit(), "233-byte cap filters expansions but permits exact fits without trailing space");
constexpr bool emojiLimit() {
  char input[234] = {}, output[234] = {}; size_t next = 0;
  for (size_t i = 0; i < 57; ++i) { input[i * 4] = char(0xf0); input[i * 4 + 1] = char(0x9f); input[i * 4 + 2] = char(0x98); input[i * 4 + 3] = char(0x80); }
  input[228] = ' '; input[229] = 'm'; input[230] = input[231] = 'e';
  const auto result = query(input);
  return result.count == 1 && apply(input, 232, result, 0, output, sizeof(output), next) && length(output) == 233 && characterCursor(output, next) == 62;
}
static_assert(emojiLimit(), "Radio limit counts UTF-8 bytes, not visible characters");
}
#endif
