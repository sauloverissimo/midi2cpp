// midi2cpp / teensy41-control-surface: Arduino IDE backend implementation

#include "teensy41_control_surface.h"
#include <usb_midi2.h>

namespace teensy41 {

void Backend::begin(uint16_t jrHeartbeatMs)
{
	dev_.setWriteFn([](const uint32_t *words, size_t count) -> size_t {
		return (size_t)usbMIDI2.write(words, (uint8_t)count);
	});
	dev_.setNowFn([]() -> uint32_t { return millis(); });
	dev_.setMounted(true); // Teensy native USB is always-on once enumerated
	dev_.begin();
	if (jrHeartbeatMs > 0) {
		dev_.enableJRHeartbeat(jrHeartbeatMs);
	}
}

void Backend::task()
{
	const uint8_t alt = usbMIDI2.altSetting();
	dev_.setAltSetting(alt);
	if (alt == 0) {
		// MIDI 1.0 host: its messages arrive in usbMIDI, read them so the queue never fills
		while (usbMIDI.read()) ;
	}
	uint32_t words[4];
	uint8_t  count;
	while (usbMIDI2.read(words, &count)) {
		dev_.feedRx(words, count);
	}
	dev_.task();
}

} // namespace teensy41
