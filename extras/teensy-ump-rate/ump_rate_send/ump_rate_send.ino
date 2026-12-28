/* USB MIDI 2.0 rate test, sender
 *
 * Sends numbered 64-bit messages at a fixed rate and never stops: 100
 * controllers, 1000 messages per second each. Plug this Teensy into the USB
 * host port of a second Teensy running ump_rate_receive.
 *
 * Teensy 4.0, 4.1 or MicroMod, Tools > USB Type > "MIDI 2.0"
 * Needs https://github.com/sauloverissimo/cores/tree/feature/usb-midi2-descriptors
 *
 * The LED is on while it sends.
 */

#include <usb_midi2.h>

const uint32_t interval = 10;  // microseconds per message, 10 = 100,000 per second

elapsedMillis connected;
elapsedMillis sinceReport;
elapsedMicros sinceLast;
uint32_t number = 0;
uint32_t refused = 0;

void setup()
{
	pinMode(LED_BUILTIN, OUTPUT);
}

void loop()
{
	if (usbMIDI2.altSetting() != 1) {
		// no MIDI 2.0 host yet
		while (usbMIDI.read()) ;
		digitalWrite(LED_BUILTIN, LOW);
		connected = 0;
	}
	if (connected < 1000) {
		// give the host time to get ready
		number = 0;
		refused = 0;
		sinceLast = 0;
		return;
	}
	digitalWrite(LED_BUILTIN, HIGH);

	if (sinceLast >= interval) {
		sinceLast -= interval;
		// Assignable Controller, index 0 to 99, the data is the message number
		uint32_t words[2] = {0x40300000 | (number % 100), number};
		if (usbMIDI2.write(words, 2) == 0) refused++;
		number++;
	}
	if (sinceReport >= 1000) {
		sinceReport = 0;
		// on channel 2, how many messages write() could not queue
		uint32_t words[2] = {0x40310000, refused};
		usbMIDI2.write(words, 2);
	}
}
