#include "radar_config.hpp"

namespace Radar {
    
    // Custom function call operator designed to interface std::unique_ptr with system-level 
    // aligned allocation models. It ensures memory requested via custom alignment parameters
    // is safely recycled back to the operating system using standard library memory free routines.
    void AlignedDeleter::operator()(float* ptr) const {
        if (ptr != nullptr) {
            std::free(ptr);
        }
    }

    // Constructor responsible for establishing the cube's multi-dimensional bounds and 
    // reserving independent, parallel 64-byte aligned hardware blocks for real and imaginary data values.
    RadarDataCubeSoA::RadarDataCubeSoA(std::size_t pulses, std::size_t samples) : 
        numPulses(pulses), numSamples(samples), real(nullptr), imaginary(nullptr) {
            
            // Calculate absolute dimensional scaling factors for a single 1D vector track
            std::size_t totElements = numPulses * numSamples;
            std::size_t totBytes = totElements * sizeof(float);

            // --- Allocation for real data values ---
            {
                float* tempPtr = nullptr;

                 // Request a 64-byte aligned block of memory from the OS
                int retVal = posix_memalign(reinterpret_cast<void**>(&tempPtr), 
                             CACHE_LINE_ALIGNMENT, totBytes);
                if (retVal != 0) {
                    std::cerr << "ERROR: memalign unsuccessful." << std::endl;
                    std::exit(1);
                }

                real = AlignedFloatPtr(tempPtr);
            }

            // --- Allocation for imaginary data values ---
            {
                float* tempPtr = nullptr; 

                 // Request a 64-byte aligned block of memory from the OS
                int retVal = posix_memalign(reinterpret_cast<void**>(&tempPtr), 
                             CACHE_LINE_ALIGNMENT, totBytes);
                if (retVal != 0) {
                    std::cerr << "ERROR: memalign unsuccessful." << std::endl;
                    std::exit(1);
                }
                imaginary = AlignedFloatPtr(tempPtr);
            }
    }
}