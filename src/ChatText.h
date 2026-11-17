#pragma once
#include <stddef.h>

namespace ChatText {
enum class Direction { Continuation, Mine, Other };

constexpr Direction direction(const char* line) {
  if (!line || *line != '[') return Direction::Continuation;
  size_t i = 1;
  while (line[i] && line[i] != '\n' && line[i] != ']') ++i;
  if (line[i] != ']' || line[i + 1] != ' ' || line[i + 2] != '[') return Direction::Continuation;
  i += 3;
  const size_t sender = i;
  while (line[i] && line[i] != '\n' && line[i] != ']') ++i;
  if (line[i] != ']' || line[i + 1] != ' ') return Direction::Continuation;
  return i - sender == 2 && line[sender] == 'm' && line[sender + 1] == 'e' ? Direction::Mine : Direction::Other;
}

// Escape data before adding LVGL recolor commands. Continuation lines inherit
// their message's direction; literal '#' can never inject a color command.
constexpr bool format(char* out, size_t capacity, const char* input) {
  if (!out || !capacity) return false;
  out[0] = 0;
  if (!input) return true;
  size_t used = 0;
  const char* color = nullptr;
  bool colored = false;
  auto append = [&](const char* value) constexpr {
    for(size_t j=0;value[j];++j) {
      if(used+1>=capacity) return false;
      out[used++]=value[j];out[used]=0;
    }
    return true;
  };
  for(size_t i=0;input[i];++i) {
    if(i==0 || input[i-1]=='\n') {
      const Direction kind=direction(input+i);
      if(kind!=Direction::Continuation) color=kind==Direction::Mine ? "#85BFFF " : "#F4F8FF ";
      if(color) { if(!append(color)) return false;colored=true; }
    }
    if(input[i]=='\n') {
      // End the command BEFORE the line break. Adjacent closing/opening '#'
      // are LVGL's literal-hash escape, not two independent commands.
      if(colored && !append("#")) return false;
      colored=false;
      if(!append("\n")) return false;
    } else if(input[i]=='#') {
      // Escape literal hashes outside any active recolor command, then resume.
      if(colored && !append("#")) return false;
      if(!append("##")) return false;
      if(color) { if(!append(color)) return false;colored=true; }
    } else {
      if(used+1>=capacity) return false;
      out[used++]=input[i];out[used]=0;
    }
  }
  if(colored && !append("#")) return false;
  return true;
}
} // namespace ChatText
