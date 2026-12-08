
package iot_ids_simulation.ned;

import inet.node.inet.StandardHost;
import inet.node.ethernet.EthernetSwitch;
import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import ned.DatarateChannel;


network IoTNetwork
{
    parameters:
        int numSensors = default(3);
        bool compromisedScenario = default(false);

    types:
        channel EthLink extends DatarateChannel
        {
            datarate = 100Mbps;
            delay = 1ms;
        }

    submodules:
        configurator: Ipv4NetworkConfigurator {
            @display("p=400,80");
        }

sensor[numSensors]: StandardHost {
    @display("is=s;p=100,150,m,10,55,55;t=S${index+1},t,black");
}

      gateway: EthernetSwitch {
            @display("i=device/switch;p=850,400");
        }

        server: StandardHost {
            @display("i=device/server;p=1050,400");
        }

    connections:
        for i=0..numSensors-1 {
            sensor[i].ethg++ <--> EthLink <--> gateway.ethg++;
        }

        gateway.ethg++ <--> EthLink <--> server.ethg++;
}
