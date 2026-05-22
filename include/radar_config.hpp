#ifndef RADAR_CONFIG_HPP
#define RADAR_CONFIG_HPP

#include <iostream>
#include <cstddef>
#include <cstdlib>
#include <memory>

namespace Radar {
    // Hardware-aware alignment boundaries (64-byte matching typical cache lines)
    constexpr std::size_t CACHE_LINE_ALIGNMENT = 64;

    // Fixed Global Radar Parameters 
    constexpr double SAMPLE_RATE_HZ = 40.0e6;  // 40 MHz
    constexpr double PRF_HZ = 2000.0;          // Pulse Repetition Frequency
    constexpr double PRI_SEC = 1.0 / PRF_HZ;   // Pulse Repetition Interval
    constexpr double CARRIER_FREQ_HZ = 10.0e9; // 10 GHz (X-band)
    constexpr double SPEED_OF_LIGHT_MPS = 299792458.0;

    // Deleter to handle platform-specific aligned allocations
    struct AlignedDeleter {
        void operator()(float* ptr) const;
    };

    // Type Alias for safe tracking
    using AlignedFloatPtr = std::unique_ptr<float[], AlignedDeleter>;

    // Struct representing a Radar Data Cube arranged in a Structure of Arrays (SoA) layout.
    // This design separates real and imaginary components into parallel memory arrays 
    // to improve cache utilization during vector processing.
    struct RadarDataCubeSoA {
        std::size_t numPulses;      // Total number of radar pulses (slow-time dimension)
        std::size_t numSamples;     // Number of data samples per single pulse (fast-time dimension)

        // Independent pointers holding the start of each data type
        AlignedFloatPtr real;
        AlignedFloatPtr imaginary;

        RadarDataCubeSoA(std::size_t pulses, std::size_t samples);

        // Map a 2D coordinate system (pulse index, sample index) to a flat 1D array index.
        // Relies on a Row-Major layout where elements of the same pulse sit contiguously.
        std::size_t getIdx (std::size_t pulseIdx, std::size_t sampleIdx) {
            std::size_t idx = (pulseIdx * numSamples) + sampleIdx;
            return idx;
        }
    };
}

#endif // RADAR_CONFIG_HPP