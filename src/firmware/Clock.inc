#include <time.h>
#include <sys/time.h>
#include "../CentralTime.h"
static void initCentralClock() {
  configTzTime(CentralTime::TZ,"pool.ntp.org","time.nist.gov");
}
static uint32_t currentUtcEpoch() {
  const time_t now=time(nullptr);
  if(now>=1577836800LL && now<4102444800LL)return uint32_t(now);
  if(!localGps.date.isValid()||!localGps.time.isValid()||localGps.date.age()>30000||localGps.time.age()>30000)return 0;
  return CentralTime::epoch(localGps.date.year(),localGps.date.month(),localGps.date.day(),localGps.time.hour(),localGps.time.minute(),localGps.time.second());
}
static void serviceCentralClock() {
  if(time(nullptr)>=1577836800LL)return;
  const uint32_t utc=currentUtcEpoch();if(!utc)return;
  timeval value{};value.tv_sec=utc;settimeofday(&value,nullptr);
}
static void appendClockStatusJson(String& json) {
  const uint32_t utc=currentUtcEpoch();char text[40]="Not synchronized";
  if(utc) {
    const auto p=CentralTime::local(utc);
    snprintf(text,sizeof(text),"%04u-%02u-%02u %02u:%02u:%02u %s",p.year,p.month,p.day,p.hour,p.minute,p.second,CentralTime::zone(utc));
  }
  json+="\"timeZone\":\"America/Chicago\",\"clockUtcEpoch\":"+String(utc)+
    ",\"timeSynced\":"+String(utc?"true":"false")+",\"localTime\":\""+String(text)+"\",";
}
