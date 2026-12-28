/* USB MIDI 2.0 rate test, receiver
 *
 * Checks the numbered messages from a second Teensy running ump_rate_send,
 * connected to the USB host port, and prints one line per second:
 *
 *   60 s, 100000 per second, missing 0 (refused by the sender 0), wrong 0
 *
 * missing: message numbers that never arrived
 * refused: the part of missing that write() on the sender could not queue
 * wrong:   messages that arrived repeated, out of order or damaged
 *
 * Teensy 4.1, or 4.0 and MicroMod with a USB host connector
 * Tools > USB Type > "Serial", then open the Serial Monitor
 * Needs https://github.com/sauloverissimo/USBHost_t36/tree/feature/midi2-host-base
 */

#include <USBHost_t36.h>

USBHost myusb;
MIDIDevice_BigBuffer midi1(myusb);

elapsedMillis sinceReport;
bool started = false;
uint32_t expected;
uint32_t seconds;
uint32_t received;  // since the last report
uint32_t missing;
uint32_t refused;
uint32_t wrong;

void setup()
{
	Serial.begin(115200);
	while (!Serial && millis() < 4000) ;
	Serial.println("Waiting for the sender");
	myusb.begin();
}

void loop()
{
	uint32_t words[4];
	uint8_t count;

	myusb.Task();
	while (midi1.readUMP(words, &count)) {
		check(words);
	}
	if (started && !midi1) {
		started = false;
		Serial.println("Sender disconnected");
	}
	if (started && sinceReport >= 1000) {
		sinceReport -= 1000;
		seconds++;
		Serial.printf("%lu s, %lu per second, missing %lu (refused by the sender %lu), wrong %lu\n",
			seconds, received, missing, refused, wrong);
		received = 0;
	}
}

void check(const uint32_t *words)
{
	if (words[0] == 0x40310000) {
		refused = words[1];
		return;
	}
	uint32_t number = words[1];
	if (!started) {
		started = true;
		expected = number;
		seconds = received = missing = refused = wrong = 0;
		sinceReport = 0;
	}
	if (words[0] != (0x40300000 | (number % 100)) || (int32_t)(number - expected) < 0) {
		wrong++;
		return;
	}
	missing += number - expected;
	expected = number + 1;
	received++;
}
