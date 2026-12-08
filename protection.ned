package iot_ids_simulation.protection;

import inet.applications.udpapp.UdpSink;

simple IoTProtection extends UdpSink
{
    parameters:
        @class(inet::IoTProtection);

        int maxPacketsPerWindow = default(5);
        double windowSize @unit(s) = default(1s);
}