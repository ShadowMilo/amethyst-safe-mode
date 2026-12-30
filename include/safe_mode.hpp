#pragma once

namespace safemode {
	void setSafeModeFor(const char* caller, bool enabled = true); // track safe mode per mod

	bool isSafeMode(); // true if any mod has safe mode
}

// safeMode() -> enable
// safeMode(true) -> enable
// safeMode(false) -> disable
#define safeMode(...) safemode::setSafeModeFor(__FILE__, ##__VA_ARGS__)