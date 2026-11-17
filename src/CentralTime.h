#ifndef CYD_CENTRAL_TIME_H
#define CYD_CENTRAL_TIME_H
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
namespace CentralTime {
constexpr const char* TZ="CST6CDT,M3.2.0/2,M11.1.0/2";
constexpr bool leap(unsigned y) {return y%4==0 && (y%100!=0 || y%400==0);}
constexpr unsigned monthDays(unsigned y,unsigned m) {
  const unsigned lengths[]={31,28,31,30,31,30,31,31,30,31,30,31};
  return m>=1 && m<=12 ? lengths[m-1]+(m==2 && leap(y)) : 0;
}
constexpr uint32_t epoch(unsigned y,unsigned m,unsigned d,unsigned h=0,unsigned min=0,unsigned sec=0) {
  if(y<2020 || y>2099 || !m || m>12 || !d || d>monthDays(y,m) || h>23 || min>59 || sec>59) return 0;
  uint32_t days=0;for(unsigned n=1970;n<y;++n)days+=leap(n)?366:365;
  for(unsigned n=1;n<m;++n)days+=monthDays(y,n);
  return ((days+d-1)*24+h)*3600+min*60+sec;
}
struct Parts {unsigned year,month,day,hour,minute,second;};
constexpr Parts parts(uint32_t value) {
  unsigned days=value/86400,y=1970,m=1;
  while(days>=(leap(y)?366U:365U)) {days-=leap(y)?366:365;++y;}
  while(days>=monthDays(y,m)) {days-=monthDays(y,m);++m;}
  return {y,m,days+1,(value/3600)%24,(value/60)%60,value%60};
}
constexpr unsigned firstSunday(unsigned y,unsigned m) {return 1+(7-((epoch(y,m,1)/86400+4)%7))%7;}
constexpr bool daylight(uint32_t utc) {
  unsigned y=parts(utc).year;
  return utc>=epoch(y,3,firstSunday(y,3)+7,8) && utc<epoch(y,11,firstSunday(y,11),7);
}
constexpr int32_t offset(uint32_t utc) {return daylight(utc) ? -5*3600 : -6*3600;}
constexpr Parts local(uint32_t utc) {return parts(uint32_t(int64_t(utc)+offset(utc)));}
constexpr const char* zone(uint32_t utc) {return daylight(utc)?"CDT":"CST";}
constexpr int digits(const char* p,unsigned count) {
  int value=0;for(unsigned i=0;i<count;++i) {if(p[i]<'0'||p[i]>'9')return -1;value=value*10+p[i]-'0';}return value;
}
// Returns a valid UTC log header's timestamp; never guesses invalid dates.
inline uint32_t headerEpoch(const char* p) {
  size_t n=0;while(p[n] && n<22)++n;if(n<22) return 0;
  if(p[0]!='['||p[5]!='-'||p[8]!='-'||p[11]!=' '||p[14]!=':'||p[17]!=':'||p[20]!='Z'||p[21]!=']')return 0;
  int y=digits(p+1,4),m=digits(p+6,2),d=digits(p+9,2),h=digits(p+12,2),min=digits(p+15,2),sec=digits(p+18,2);
  if(y<0||m<0||d<0||h<0||min<0||sec<0)return 0;
  return epoch(y,m,d,h,min,sec);
}
inline bool displayLog(char* out,size_t capacity,const char* input) {
  if(!out||!capacity)return false;size_t used=0;out[0]=0;
  for(size_t i=0;input && input[i];) {
    uint32_t utc=(i==0||input[i-1]=='\n') ? headerEpoch(input+i) : 0;
    if(utc) {
      auto p=local(utc);char header[40];
      int count=snprintf(header,sizeof(header),"[%04u-%02u-%02u %02u:%02u:%02u %s]",p.year,p.month,p.day,p.hour,p.minute,p.second,zone(utc));
      if(count<=0 || used+size_t(count)>=capacity)return false;
      for(int j=0;j<count;++j)out[used++]=header[j];i+=22;
    } else {if(used+1>=capacity)return false;out[used++]=input[i++];}
  }
  out[used]=0;return true;
}
}
#endif
