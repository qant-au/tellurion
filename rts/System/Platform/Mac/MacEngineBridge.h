/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef MAC_ENGINE_BRIDGE_H
#define MAC_ENGINE_BRIDGE_H

// The engine services the Objective-C++ present backend (MacPresentBackend.mm)
// uses, behind a boundary with no C++ standard-library types in it.
//
// When the engine is built with gcc, the .mm files are still compiled by clang
// (CMakeLists.txt, RecoilEngine PR #3073) against libc++, while the engine uses
// gcc's libstdc++. A std::string passed between the two has a different layout
// on each side, so the .mm files may not call ConfigHandler (its keys are
// std::string) or include engine headers that do. This file is compiled with
// the engine's own compiler and does it for them.

namespace MacEngineBridge {
	// false until the engine's config handler exists
	bool ConfigAvailable();
	float ConfigFloat(const char* key);
	int   ConfigInt(const char* key);
	bool  ConfigBool(const char* key);

	// Calls fn(key, value) whenever one of the keys changes. The callback must
	// not keep the pointers past its return.
	typedef void (*ConfigChangeFn)(const char* key, const char* value);
	void NotifyOnConfigChange(ConfigChangeFn fn, const char* const* keys, int numKeys);

	// CGlobalRendering::GPUStamp
	void GPUStamp(const char* label, bool splitPass);

	// Platform::GetProcessExecutablePath(), read once; valid for the process
	const char* ProcessExecutablePath();
}

#endif // MAC_ENGINE_BRIDGE_H
