
#include "NodeMonitor.h"
#include "inet/common/packet/Packet.h"

Define_Module(NodeMonitor);

void NodeMonitor::initialize()
{
    packetsSent = 0;
    packetsReceived = 0;

    packetSentSignal = registerSignal("packetSent");
    packetReceivedSignal = registerSignal("packetReceived");

    cModule *network = getParentModule();

    int numSensors = network->par("numSensors");

    for (int i = 0; i < numSensors; i++)
    {
        cModule *sensor = network->getSubmodule("sensor", i);

        cModule *app = sensor->getSubmodule("app", 0);

        app->subscribe("packetSent", this);
        app->subscribe("packetReceived", this);
    }

    WATCH(packetsSent);
    WATCH(packetsReceived);
}

void NodeMonitor::handleMessage(cMessage *msg)
{
    delete msg;
}

void NodeMonitor::receiveSignal(
    cComponent *source,
    simsignal_t signalID,
    cObject *obj,
    cObject *details)
{
    if (signalID == packetSentSignal)
        packetsSent++;

    else if (signalID == packetReceivedSignal)
        packetsReceived++;
}

void NodeMonitor::finish()
{
    recordScalar("total packets sent", packetsSent);
    recordScalar("total packets received", packetsReceived);
}
