/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#include "MacEngineBridge.h"

#include "Rendering/GlobalRendering.h"
#include "System/Config/ConfigHandler.h"
#include "System/Platform/Misc.h"

#include <string>
#include <vector>

// Declared here rather than in MacPresentBackend.mm, which reads them: CONFIG
// registers through std::string (MacEngineBridge.h explains why that matters).
CONFIG(int, MacPresentDirect).defaultValue(1).minimumValue(0).maximumValue(1).description("macOS: present shader reads the readback ring directly from unified memory (0 = IOSurface staging path). Runtime-changeable so perf A/B legs can share one seeked process.");
CONFIG(float, MacRenderScale).defaultValue(1.0f).minimumValue(0.5f).maximumValue(1.0f).description("macOS: fraction of the window's pixel resolution the game renders at (0.5-1.0). Below 1.0 the frame is upscaled to the window at present time (see MacUpscaler). Lower = faster readback and rendering. Applied at startup and on window resize.");
CONFIG(bool, MacCrispInterface).defaultValue(false).description("macOS: with MacRenderScale below 1, draw the interface and text at the window's full resolution; only the 3D world renders at MacRenderScale and is stretched to the window (plain smooth scaling, no MetalFX). Requires restart.");
CONFIG(int, MacUpscaler).defaultValue(1).minimumValue(0).maximumValue(1).description("macOS: how a frame rendered below window resolution is upscaled. 0 = plain stretch, 1 = MetalFX spatial upscaler (falls back to plain stretch if unavailable). Runtime-changeable.");

namespace {
	// One observer per registration; they live as long as the process, as the
	// present backend's own observer always has.
	struct ConfigChangeForwarder {
		MacEngineBridge::ConfigChangeFn fn;
		void ConfigNotify(const std::string& key, const std::string& value) { fn(key.c_str(), value.c_str()); }
	};
}

namespace MacEngineBridge {
	bool ConfigAvailable() { return configHandler != nullptr; }
	float ConfigFloat(const char* key) { return configHandler->GetFloat(key); }
	int   ConfigInt(const char* key)   { return configHandler->GetInt(key); }
	bool  ConfigBool(const char* key)  { return configHandler->GetBool(key); }

	void NotifyOnConfigChange(ConfigChangeFn fn, const char* const* keys, int numKeys)
	{
		std::vector<std::string> names(keys, keys + numKeys);
		configHandler->NotifyOnChange(new ConfigChangeForwarder{fn}, names);
	}

	void GPUStamp(const char* label, bool splitPass) { globalRendering->GPUStamp(label, splitPass); }

	const char* ProcessExecutablePath()
	{
		static const std::string path = Platform::GetProcessExecutablePath();
		return path.c_str();
	}
}
