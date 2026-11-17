#pragma once
#include "../ChatText.h"

static_assert(ChatText::direction("[03:00] [me] hi") == ChatText::Direction::Mine, "Own direction marker");
static_assert(ChatText::direction("[03:00] [from me] hi") == ChatText::Direction::Other, "Remote name cannot become own direction");
static_assert(ChatText::direction("[03:00] [someone] hi") == ChatText::Direction::Other, "Legacy incoming history");
static_assert(ChatText::direction("  [03:00] [me] quoted") == ChatText::Direction::Continuation, "Indented message content");
static_assert(ChatText::direction("[") == ChatText::Direction::Continuation, "Truncated history prefix");
constexpr bool chatColorChecks() {
  char out[128] = {};
  if (!ChatText::format(out, sizeof(out), "[03:00] [me] #FF0000 hi")) return false;
  if (out[0] != '#' || out[1] != '8' || out[2] != '5') return false;
  bool escaped = false;
  for (size_t i = 1; out[i]; ++i) if (out[i] == '#' && out[i + 1] == '#') escaped = true;
  char small[12] = {};
  return escaped && !ChatText::format(small, sizeof(small), "[03:00] [me] long text");
}
static_assert(chatColorChecks(), "Direction colors, literal markup escaping and bounded output");

// Model LVGL 8's WAIT/PAR/IN recolor-command states: displayed characters must
// reproduce the original message exactly, including newlines and literal '#'.
constexpr bool chatMarkupRoundTrip(const char* input) {
  char formatted[512]={};
  if(!ChatText::format(formatted,sizeof(formatted),input)) return false;
  unsigned state=0;size_t visible=0;
  for(size_t i=0;formatted[i];++i) {
    char c=formatted[i];bool command=false;
    if(c=='#') {
      if(state==0) {state=1;command=true;}
      else if(state==1) state=0;
      else {state=0;command=true;}
    }
    if(state==1) {if(c==' ') state=2;command=true;}
    if(!command && c!=input[visible++]) return false;
  }
  return !input[visible] && state==0;
}
static_assert(chatMarkupRoundTrip("[12:00] [from other] hi\n[12:01] [me] hello\n"),"No visible color tags between messages");
static_assert(chatMarkupRoundTrip("[12:00] [me] first\n  second\n[12:01] [from other] third"),"Continuation lines retain direction without swallowing newlines");
static_assert(chatMarkupRoundTrip("[12:00] [me] #FF0000 literal ## ###\n[12:01] [from other] #"),"Hashes cannot escape into recolor commands");
