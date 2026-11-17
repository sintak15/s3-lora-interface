#pragma once
#include "../CentralTime.h"
static_assert(!CentralTime::daylight(CentralTime::epoch(2026,3,8,7,59,59)),"Before spring transition");
static_assert(CentralTime::local(CentralTime::epoch(2026,3,8,8)).hour==3,"Spring skips to 03:00 CDT");
static_assert(CentralTime::daylight(CentralTime::epoch(2026,11,1,6,59,59)),"Before fall transition");
static_assert(!CentralTime::daylight(CentralTime::epoch(2026,11,1,7)),"Fall switches to CST");
static_assert(CentralTime::local(CentralTime::epoch(2026,11,1,7)).hour==1,"Fall repeats 01:00 CST");
static_assert(CentralTime::offset(CentralTime::epoch(2026,11,16,20))==-21600,"November CST UTC-6");
static_assert(CentralTime::local(CentralTime::epoch(2027,1,1,3)).year==2026,"Local date rolls back across new year");
static_assert(CentralTime::local(CentralTime::epoch(2028,2,29,12)).day==29,"Leap day");
static_assert(CentralTime::epoch(2026,2,29)==0 && CentralTime::epoch(2000,0,0)==0,"Reject bad GPS dates");
