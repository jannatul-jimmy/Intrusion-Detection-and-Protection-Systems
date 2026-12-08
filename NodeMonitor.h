
#ifndef __IOT_IDS_NODE_MONITOR_H
#define __IOT_IDS_NODE_MONITOR_H

#include <omnetpp.h>

using namespace omnetpp;

class NodeMonitor : public cSimpleModule
{
  private:
    long packetsSent = 0;
    long packetsReceived = 0;

    simsignal_t packetSentSignal;
    simsignal_t packetReceivedSignal;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;

    virtual void receiveSignal(
        cComponent *source,
        simsignal_t signalID,
        cObject *obj,
        cObject *details
    ) override;
};

#endif
