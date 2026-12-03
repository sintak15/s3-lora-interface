#pragma once
#include "../GpsUart.h"
namespace GpsUartTests {
static_assert(GpsUart::validTestRxPin(3,3,21,2) && GpsUart::validTestRxPin(21,3,21,2) &&
              GpsUart::validTestRxPin(2,3,21,2) && !GpsUart::validTestRxPin(44,3,21,2) &&
              !GpsUart::validTestRxPin(-1,3,21,-1),
              "RX test is restricted to existing UART pins");
static_assert(!GpsUart::validTxForRx(2,2,true) && GpsUart::validTxForRx(2,2,false) &&
              GpsUart::validTxForRx(3,2,true) && !GpsUart::validTxForRx(3,-1,true),
              "Never drive the GPS receive pin as a transmitter");
static_assert(GpsUart::validTestRxPin(2,2,21,-1) && GpsUart::validTestRxPin(21,2,21,-1) &&
              !GpsUart::validTestRxPin(3,2,21,-1) && !GpsUart::validTxForRx(2,-1,true),
              "Permanent RX2 wiring leaves IO3 unused and has no transmit pin");
static_assert(!GpsUart::receiverControlAvailable(true,-1,false) &&
              !GpsUart::receiverControlAvailable(true,-1,true) &&
              !GpsUart::receiverControlAvailable(true,3,false) &&
              !GpsUart::receiverControlAvailable(false,3,true) &&
              GpsUart::receiverControlAvailable(true,3,true),
              "Receiver identity alone cannot enable commands on a receive-only UART");
constexpr bool boundedCapture() {
  GpsUart::Capture capture;
  capture.add('$'); capture.add('\n'); capture.add(0); capture.add(0xff);
  if (capture.size != 4 || capture.printable != 2 || capture.zero != 1) return false;
  capture.clear();
  if (capture.size || capture.total || capture.printable || capture.zero) return false;
  for (size_t i = 0; i < 300; ++i) capture.add((uint8_t)i);
  if (capture.total != 300 || capture.size != 256) return false;
  for (size_t i = 0; i < 256; ++i) if (capture.at(i) != (uint8_t)(i + 44)) return false;
  return capture.at(256) == 0;
}
static_assert(boundedCapture(), "Raw GPS sample remains bounded, ordered and resettable");
constexpr bool pulseTimingWrap() {
  GpsUart::LineSample s;
  s.begin(0xfffffff0U, true);
  s.observe(0xfffffff8U, true);
  s.observe(4, false);
  s.observe(14, true);
  s.observe(34, true);
  return s.highUs == 40 && s.lowUs == 10 && s.edges == 2 &&
         s.widthCount == 1 && s.widths[0] == 10 && s.minPulseUs == 10 && s.maxPulseUs == 10;
}
static_assert(pulseTimingWrap(), "Pulse timing excludes partial first pulse and survives timer wrap");
static_assert(GpsUart::validBaud(460800) && GpsUart::validBaud(921600), "High baud diagnostic choices");
static_assert(GpsUart::validBaud(9600) && GpsUart::validBaud(115200) &&
              !GpsUart::validBaud(0) && !GpsUart::validBaud(9601), "Supported GPS UART speeds only");
} // namespace GpsUartTests
