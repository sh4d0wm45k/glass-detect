/*
Meta Ray-Ban glasses detector

Created by sh4d0wm45k of THE NEW RADICALS
*/

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

#define LED_PIN 2
#define SCAN_TIME 5   // Seconds per scan cycle

BLEScan* pBLEScan;

volatile bool foundGlasses = false;

// --- Meta/Facebook MAC prefixes ---
// Add more!
const char* metaPrefixes[] = {
	"7C:2A:9E",
	"CC:66:0A",
	"F4:03:43",
	"5C:E9:1E"
};
const int prefixCount = sizeof(metaPrefixes) / sizeof(metaPrefixes[0]);

bool macStartsWithMetaPrefix(const String &mac) {
	for (int i = 0; i < prefixCount; i++) {
		if (mac.startsWith(metaPrefixes[i])) {
			return true;
		}
	}
	return false;
}

class MyAdvertisedDeviceCallbacks : public BLEAdvertisedDeviceCallbacks {
	void onResult(BLEAdvertisedDevice advertisedDevice) {

		Serial.print("Device: ");
		Serial.println(advertisedDevice.toString().c_str());

		String name = advertisedDevice.getName().c_str();
		String mac  = advertisedDevice.getAddress().toString().c_str();

		bool detectedByName =
			(name.indexOf("Ray-Ban") != -1 ||
			 name.indexOf("Meta")    != -1);

		bool detectedByPrefix = macStartsWithMetaPrefix(mac);

		if (detectedByName || detectedByPrefix) {
			Serial.print(">>> Meta Ray-Ban glasses detected (");
			if (detectedByPrefix) Serial.print("MAC prefix match");
			else Serial.print("Name match");
			Serial.println(")!");
			foundGlasses = true;
		}
	}
};

void flashLEDNTimes(int n, int interval_ms) {
	for (int i = 0; i < n; i++) {
		digitalWrite(LED_PIN, HIGH);
		delay(interval_ms);
		digitalWrite(LED_PIN, LOW);
		delay(interval_ms);
	}
}

void setup() {
	Serial.begin(115200);
	delay(500);

	pinMode(LED_PIN, OUTPUT);

	// Boot flash
	flashLEDNTimes(2, 250);

	Serial.println("Initializing BLE...");

	BLEDevice::init("");
	pBLEScan = BLEDevice::getScan();
	pBLEScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks());
	pBLEScan->setActiveScan(true);
	pBLEScan->setInterval(100);
	pBLEScan->setWindow(80);
}

void loop() {
	Serial.println("Scanning...");

	pBLEScan->start(SCAN_TIME, false);

	if (foundGlasses) {
		flashLEDNTimes(4, 500);
		foundGlasses = false;
	}

	pBLEScan->clearResults();
}

/* You get what you give */