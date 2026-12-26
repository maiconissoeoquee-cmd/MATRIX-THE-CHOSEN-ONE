#pragma once
#include <cstdint>

namespace matrix {

enum class GraphicsPreset : std::uint8_t { Medium, High, Extreme };

struct GraphicsSettings {
    GraphicsPreset preset;
    float renderScale;
    int shadowMapSize;
    int effectQuality;       // 0=low, 1=medium, 2=high
    int textureBudgetMiB;
    float maxDrawDistance;
    int targetFrameRate;
};

inline GraphicsSettings settingsFor(GraphicsPreset preset) {
    switch (preset) {
        case GraphicsPreset::Medium:
            return {preset, 0.75f, 512, 0, 256, 90.0f, 30};
        case GraphicsPreset::Extreme:
            return {preset, 1.0f, 2048, 2, 1024, 300.0f, 60};
        case GraphicsPreset::High:
        default:
            return {GraphicsPreset::High, 0.90f, 1024, 1, 512, 180.0f, 45};
    }
}

} // namespace matrix
