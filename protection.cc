#include "protection.h"



#include "inet/networklayer/common/L3AddressTag_m.h"

namespace inet {

Define_Module(IoTProtection);

void IoTProtection::processPacket(Packet *pk)
{
    totalPackets++;

    // Get the source IP address
    const auto& sourceAddress =
        pk->getTag<L3AddressInd>()->getSrcAddress();

    std::string sourceIP = sourceAddress.str();

    // Get this source's rate-limit information
    SourceWindow& state = sourceWindows[sourceIP];

    int maxPackets = par("maxPacketsPerWindow").intValue();
    simtime_t windowSize = par("windowSize");

    // Reset the window after the configured time
    if (simTime() - state.windowStart >= windowSize)
    {
        state.windowStart = simTime();
        state.packetCount = 0;
    }

    // Accept packets within the limit
    if (state.packetCount < maxPackets)
    {
        state.packetCount++;
        acceptedPackets++;

        EV_INFO << "PROTECTION: Accepted packet from "
                << sourceIP << endl;

        UdpSink::processPacket(pk);
    }
    else
    {
        droppedPackets++;

        EV_WARN << "PROTECTION: Dropped excess packet from "
                << sourceIP << endl;

        delete pk;
    }
}

void IoTProtection::finish()
{
    UdpSink::finish();

    recordScalar("Total Packets Seen", totalPackets);
    recordScalar("Accepted Packets", acceptedPackets);
    recordScalar("Dropped Packets", droppedPackets);
}

}



