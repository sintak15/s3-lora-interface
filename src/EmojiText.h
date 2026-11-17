#ifndef CYD_EMOJI_TEXT_H
#define CYD_EMOJI_TEXT_H
#include <stddef.h>
#include <stdint.h>
#include "EmojiData.h"

// Display-only shaping. Stored/transmitted UTF-8 and browser output stay intact.
namespace EmojiText {
constexpr uint32_t FIRST = 0xf0000;
struct Match { uint16_t id; size_t bytes; };
constexpr int find(uint64_t hash) {
  size_t lo=0, hi=EmojiData::COUNT;
  while(lo<hi) { size_t mid=(lo+hi)/2;
    if(EmojiData::INDEX[mid].hash<hash) lo=mid+1; else hi=mid;
  }
  return lo<EmojiData::COUNT && EmojiData::INDEX[lo].hash==hash ? EmojiData::INDEX[lo].id : -1;
}
constexpr Match match(const char* text) {
  Match best{0,0}; if(!text) return best;
  const uint8_t first=uint8_t(*text);
  if(first<0x80 && first!='#' && first!='*' && (first<'0' || first>'9')) return best;
  uint64_t hash=14695981039346656037ULL;
  for(size_t offset=0, count=0; text[offset] && count<16 && offset<64; ++count) {
    const uint8_t c=uint8_t(text[offset]);
    if(offset && c<0x80) break;
    size_t n=c<0x80 ? 1 : c>=0xc2 && c<=0xdf ? 2 : c>=0xe0 && c<=0xef ? 3 : c>=0xf0 && c<=0xf4 ? 4 : 0;
    if(!n) break;
    for(size_t j=1;j<n;++j) if(!text[offset+j] || (uint8_t(text[offset+j])&0xc0)!=0x80) return best;
    // Text presentation explicitly opts out of color presentation.
    if(n==3 && c==0xef && uint8_t(text[offset+1])==0xb8 && uint8_t(text[offset+2])==0x8e)
      return best.bytes==offset ? Match{0,0} : best;
    const bool vs=n==3 && c==0xef && uint8_t(text[offset+1])==0xb8 && uint8_t(text[offset+2])==0x8f;
    if(!vs) for(size_t j=0;j<n;++j) { hash^=uint8_t(text[offset+j]);hash*=1099511628211ULL; }
    offset+=n;
    int id=find(hash); if(id>=0) best={uint16_t(id),offset};
  }
  return best;
}
inline bool shape(char* out,size_t capacity,const char* text) {
  if(!out || !capacity) return false;
  out[0]=0; if(!text) return true;
  size_t used=0;
  while(*text) {
    const Match found=match(text);
    if(found.bytes) {
      if(used+4>=capacity) return false;
      uint32_t cp=FIRST+found.id;
      out[used++]=char(0xf0|(cp>>18)); out[used++]=char(0x80|((cp>>12)&63));
      out[used++]=char(0x80|((cp>>6)&63)); out[used++]=char(0x80|(cp&63));
      text+=found.bytes;
    } else {
      if(used+1>=capacity) return false;
      out[used++]=*text++;
    }
  }
  out[used]=0;return true;
}
constexpr bool isGlyph(uint32_t cp) { return cp>=FIRST && cp<FIRST+EmojiData::COUNT; }
}
#endif
