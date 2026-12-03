#ifndef CYD_TEXT_PREDICTION_H
#define CYD_TEXT_PREDICTION_H
#include <stddef.h>
#include <stdint.h>

// Bounded, allocation-free English completion. All edits are explicit; this
// module has no storage, networking, learning or message-transmission hooks.
namespace TextPrediction {
constexpr size_t choices = 3, wordBytes = 32, messageBytes = 233, inputBytes = 1024;
constexpr size_t invalid = size_t(-1);
struct IndexedWord { uint16_t offset, rank; };
struct Dictionary { const char* words; const IndexedWord* index; size_t count; };
struct Result {
  char words[choices][wordBytes] = {};
  int32_t scores[choices] = {};
  size_t count = 0, start = 0, end = 0, cursor = 0, bytes = 0, limit = messageBytes;
  uint32_t hash = 0;
};
constexpr char lower(char c) { return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c; }
constexpr char upper(char c) { return c >= 'a' && c <= 'z' ? c - ('a' - 'A') : c; }
constexpr bool letter(char c) { return lower(c) >= 'a' && lower(c) <= 'z'; }
constexpr bool wordChar(char c) { return letter(c) || c == '\''; }
constexpr bool space(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }
constexpr bool attached(char c) { return (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '@' || c == '/' || c == '\\' || c == '.' || c == ':'; }
constexpr size_t length(const char* s, size_t bound = inputBytes) {
  if (!s) return invalid;
  for (size_t i = 0; i <= bound; ++i) if (!s[i]) return i;
  return invalid;
}
constexpr bool same(const char* a, const char* b) {
  for (size_t i = 0;; ++i) { if (a[i] != b[i]) return false; if (!a[i]) return true; }
}
constexpr uint32_t textHash(const char* text, size_t bytes) {
  uint32_t h = 2166136261U;
  for (size_t i = 0; i < bytes; ++i) { h ^= uint8_t(text[i]); h *= 16777619U; }
  return h;
}
constexpr size_t utf8Step(const char* s, size_t pos, size_t bytes) {
  const uint8_t c = uint8_t(s[pos]);
  if (c < 0x80) return 1;
  const size_t n = c >= 0xc2 && c <= 0xdf ? 2 : c >= 0xe0 && c <= 0xef ? 3 : c >= 0xf0 && c <= 0xf4 ? 4 : 0;
  if (!n || n > bytes - pos) return 0;
  for (size_t i = 1; i < n; ++i) if ((uint8_t(s[pos + i]) & 0xc0) != 0x80) return 0;
  const uint8_t second = uint8_t(s[pos + 1]);
  if ((c == 0xe0 && second < 0xa0) || (c == 0xed && second >= 0xa0) || (c == 0xf0 && second < 0x90) || (c == 0xf4 && second >= 0x90)) return 0;
  return n;
}
constexpr size_t byteCursor(const char* text, size_t characters) {
  const size_t bytes = length(text);
  if (bytes == invalid) return invalid;
  size_t pos = 0;
  for (size_t i = 0; i < characters; ++i) {
    if (pos == bytes) return invalid;
    const size_t n = utf8Step(text, pos, bytes); if (!n) return invalid;
    pos += n;
  }
  return pos;
}
constexpr size_t characterCursor(const char* text, size_t byte) {
  const size_t bytes = length(text);
  if (bytes == invalid || byte > bytes) return invalid;
  size_t pos = 0, chars = 0;
  while (pos < byte) {
    const size_t n = utf8Step(text, pos, bytes); if (!n || n > byte - pos) return invalid;
    pos += n; ++chars;
  }
  return chars;
}
enum class Case { Lower, Title, Upper };
constexpr Case prefixCase(const char* text, size_t start, size_t cursor) {
  size_t letters = 0; bool capitals = true;
  for (size_t i = start; i < cursor; ++i) if (letter(text[i])) { ++letters; capitals &= text[i] == upper(text[i]); }
  if (letters >= 2 && capitals) return Case::Upper;
  return start < cursor && text[start] >= 'A' && text[start] <= 'Z' ? Case::Title : Case::Lower;
}
constexpr int prefixCompare(const char* word, const char* prefix, size_t size) {
  for (size_t i = 0; i < size; ++i) {
    const int difference = int(uint8_t(lower(word[i]))) - int(uint8_t(lower(prefix[i])));
    if (difference) return difference;
    if (!word[i]) return -1;
  }
  return 0;
}
constexpr void offer(Result& result, const char* word, int32_t score, Case mode) {
  const size_t n = length(word, wordBytes - 1);
  if (!n || n == invalid || result.bytes - (result.end - result.start) + n > result.limit) return;
  char value[wordBytes] = {};
  for (size_t i = 0; i < n; ++i) value[i] = mode == Case::Upper ? upper(word[i]) : lower(word[i]);
  if (mode == Case::Title) value[0] = upper(value[0]);
  if (value[0] == 'i' && (value[1] == 0 || value[1] == '\'')) value[0] = 'I';
  for (size_t i = 0; i < result.count; ++i) if (same(result.words[i], value)) return;
  size_t at = 0;
  while (at < result.count && result.scores[at] >= score) ++at;
  if (at == choices) return;
  if (result.count < choices) ++result.count;
  for (size_t i = result.count - 1; i > at; --i) {
    for (size_t j = 0; j < wordBytes; ++j) result.words[i][j] = result.words[i - 1][j];
    result.scores[i] = result.scores[i - 1];
  }
  for (size_t j = 0; j < wordBytes; ++j) result.words[at][j] = value[j];
  result.scores[at] = score;
}
constexpr bool previousWord(const char* text, size_t& pos, char* word) {
  while (pos && (text[pos - 1] == ' ' || text[pos - 1] == '\t')) --pos;
  const size_t end = pos;
  while (pos && wordChar(text[pos - 1])) --pos;
  if (end == pos || end - pos >= wordBytes || (pos && attached(text[pos - 1]))) return false;
  for (size_t i = pos; i < end; ++i) word[i - pos] = lower(text[i]);
  word[end - pos] = 0;
  return true;
}
struct Context { const char* before; const char* after[choices]; };
inline constexpr Context contexts[] = {
  {"on my", {"way", "phone", "own"}}, {"on the", {"way", "road", "trail"}},
  {"i am", {"here", "ready", "okay"}}, {"i'm", {"here", "ready", "okay"}},
  {"i will", {"be", "call", "send"}}, {"i'll", {"be", "call", "send"}},
  {"i", {"am", "have", "will"}}, {"we", {"are", "will", "can"}},
  {"are", {"you", "we", "they"}}, {"you", {"are", "can", "have"}},
  {"see you", {"soon", "there", "later"}}, {"see", {"you", "it", "the"}},
  {"thank", {"you", "everyone", "them"}}, {"thanks", {"for", "again", "everyone"}},
  {"need", {"help", "to", "a"}}, {"need help", {"please", "here", "now"}},
  {"can you", {"send", "help", "call"}}, {"can", {"you", "we", "someone"}},
  {"where are", {"you", "we", "they"}}, {"where", {"are", "is", "should"}},
  {"meet at", {"the", "home", "camp"}}, {"meet", {"at", "me", "you"}},
  {"at the", {"house", "park", "trailhead"}}, {"at", {"the", "home", "camp"}},
  {"heading to", {"the", "camp", "town"}}, {"heading", {"home", "out", "to"}},
  {"going to", {"the", "be", "camp"}}, {"going", {"to", "home", "out"}},
  {"be there", {"soon", "in", "at"}}, {"be", {"there", "home", "ready"}},
  {"there in", {"a", "five", "ten"}}, {"running low", {"on", "but", "now"}},
  {"running", {"late", "out", "low"}}, {"low on", {"battery", "water", "fuel"}},
  {"how long", {"until", "will", "does"}}, {"how far", {"is", "are", "away"}},
  {"how", {"are", "long", "far"}}, {"arrived", {"at", "safely", "here"}},
  {"help", {"me", "needed", "please"}}, {"send me", {"your", "the", "a"}},
  {"send", {"me", "your", "a"}}, {"your", {"location", "message", "name"}},
  {"radio check", {"please", "received", "okay"}}, {"radio", {"check", "is", "signal"}},
  {"battery", {"is", "low", "at"}}, {"signal", {"is", "good", "weak"}},
  {"please", {"send", "call", "wait"}}, {"yes", {"please", "thanks", "we"}},
  {"no", {"problem", "thanks", "signal"}}, {"good", {"morning", "night", "signal"}},
  {"all", {"good", "clear", "set"}}, {"my", {"location", "way", "phone"}},
  {"the", {"radio", "weather", "plan"}}, {"to", {"the", "you", "be"}}
};
constexpr Result suggest(const Dictionary& dictionary, const char* text, size_t cursor, size_t limit = messageBytes) {
  Result result;
  const size_t bytes = length(text);
  if (bytes == invalid || cursor > bytes || bytes > limit || characterCursor(text, bytes) == invalid || characterCursor(text, cursor) == invalid) return result;
  result.bytes = bytes; result.cursor = cursor; result.start = result.end = cursor;
  result.hash = textHash(text, bytes); result.limit = limit;
  while (result.start && wordChar(text[result.start - 1])) --result.start;
  while (result.end < bytes && wordChar(text[result.end])) ++result.end;
  const size_t prefix = cursor - result.start;
  if ((result.start && attached(text[result.start - 1])) || (result.end < bytes && attached(text[result.end]))) return result;
  if (!prefix && (result.end != cursor || (cursor && !space(text[cursor - 1])))) return result;
  char last[wordBytes] = {}, prior[wordBytes] = {}, pair[wordBytes * 2] = {};
  size_t pos = result.start;
  const bool haveLast = previousWord(text, pos, last);
  if (haveLast && previousWord(text, pos, prior)) {
    size_t at = 0;
    for (size_t i = 0; prior[i]; ++i) pair[at++] = prior[i];
    pair[at++] = ' ';
    for (size_t i = 0; last[i]; ++i) pair[at++] = last[i];
  }
  const Case mode = prefix ? prefixCase(text, result.start, cursor) : haveLast ? Case::Lower : Case::Title;
  for (const auto& context : contexts) {
    const bool two = pair[0] && same(context.before, pair);
    if (!two && (!haveLast || !same(context.before, last))) continue;
    for (size_t i = 0; i < choices; ++i) if (!prefix || prefixCompare(context.after[i], text + result.start, prefix) == 0)
      offer(result, context.after[i], (two ? 300000 : 200000) - int32_t(i), mode);
  }
  if (!prefix) {
    const char* defaults[] = {haveLast ? "the" : "I", haveLast ? "to" : "We", haveLast ? "and" : "The"};
    for (size_t i = 0; i < choices; ++i) offer(result, defaults[i], 3 - int32_t(i), mode);
    return result;
  }
  if (!dictionary.words || !dictionary.index) return result;
  size_t low = 0, high = dictionary.count;
  while (low < high) {
    const size_t mid = low + (high - low) / 2;
    if (prefixCompare(dictionary.words + dictionary.index[mid].offset, text + result.start, prefix) < 0) low = mid + 1;
    else high = mid;
  }
  for (size_t i = low; i < dictionary.count; ++i) {
    const char* word = dictionary.words + dictionary.index[i].offset;
    if (prefixCompare(word, text + result.start, prefix)) break;
    offer(result, word, 100000 - int32_t(dictionary.index[i].rank), mode);
  }
  return result;
}
constexpr bool apply(const char* text, size_t cursor, const Result& result, size_t choice, char* output, size_t capacity, size_t& newCursor) {
  const size_t bytes = length(text);
  if (!output || output == text || !capacity || choice >= result.count || bytes == invalid || bytes != result.bytes || cursor != result.cursor ||
      textHash(text, bytes) != result.hash || result.start > cursor || result.end < cursor || result.end > bytes) return false;
  const size_t n = length(result.words[choice], wordBytes - 1);
  if (!n || n == invalid) return false;
  const size_t base = bytes - (result.end - result.start) + n;
  if (base > result.limit || base >= capacity) return false;
  const bool addSpace = result.end == bytes && base < result.limit && base + 1 < capacity;
  size_t used = 0;
  for (size_t i = 0; i < result.start; ++i) output[used++] = text[i];
  for (size_t i = 0; i < n; ++i) output[used++] = result.words[choice][i];
  if (addSpace) output[used++] = ' ';
  newCursor = used;
  if (!addSpace && result.end < bytes && text[result.end] == ' ') ++newCursor;
  for (size_t i = result.end; i < bytes; ++i) output[used++] = text[i];
  output[used] = 0;
  return true;
}
}
#endif
