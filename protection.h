#ifndef __IOT_IDS_PROTECTION_H
#define __IOT_IDS_PROTECTION_H

#include <map>
#include <string>

#include "inet/applications/udpapp/UdpSink.h"

namespace inet {

class IoTProtection : public UdpSink
{
  private:
    struct SourceWindow
    {
        simtime_t windowStart = SIMTIME_ZERO;
        int packetCount = 0;
    };

    std::map<std::string, SourceWindow> sourceWindows;

    long totalPackets = 0;
    long acceptedPackets = 0;
    long droppedPackets = 0;

  protected:
    virtual void processPacket(Packet *pk) override;
    virtual void finish() override;
};

}

#endif
