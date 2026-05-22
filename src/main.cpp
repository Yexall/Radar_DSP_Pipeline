#include <iostream>
#include "radar_config.hpp"

using namespace std;

int main() {
    Radar::RadarDataCubeSoA dataCube(1024, 128);

    std::cout << "Pulses: " << dataCube.numPulses << " Samples: " << dataCube.numSamples << std::endl;
    return 0;
}