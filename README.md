# Wireless Sensor Network — Environmental Fire Alert Prototype

A collaborative Wireless Sensor Networks final project at Universitat Pompeu Fabra (UPF), combining embedded sensing, low-power wireless communication, local alert logic and a web monitoring dashboard.

This academic proof-of-concept explores environmental monitoring with an Arduino UNO and two Zolertia RE-Mote devices. It demonstrates how local sensor readings and application-level commands can be exchanged over a low-power wireless network.

## Project architecture

```mermaid
flowchart LR
    S["Temperature, humidity and gas sensors"] --> A["Arduino UNO"]
    A --> L["Local LCD, buzzer and fan"]
    A <-->|UART| Z1["Zolertia sender"]
    Z1 <-->|IEEE 802.15.4 / 6LoWPAN / RPL / UDP| Z2["Zolertia receiver / RPL root"]
    Z2 <-->|USB serial| D["Python web dashboard"]
    D --> C["CSV logs and live plots"]
```

The Arduino reads an environmental sensor and an analog gas sensor, evaluates the local thresholds, and serializes sensor readings as JSON. The sender Zolertia forwards the payload to the receiver using Contiki-NG; the receiver exposes the received data to the dashboard. The bidirectional link also supports dashboard commands and application-level acknowledgements.

## Features

- Local temperature, humidity and analog gas-sensor monitoring.
- Threshold-based visual and acoustic alert logic and a fan actuator.
- UART communication between Arduino and Zolertia.
- IEEE 802.15.4 wireless networking with 6LoWPAN, RPL and UDP.
- Bidirectional command forwarding between the dashboard and sensor node.
- Python dashboard with live readings, historical plots, CSV logging and a simulated-data demo mode.
- Electrical schematic, hardware documentation and an energy-consumption estimation.

## Repository layout

| Path | Purpose |
| --- | --- |
| [arduino/fire_alarm](arduino/fire_alarm/) | Arduino firmware used for the physical prototype |
| [contiki/uart_udp_client](contiki/uart_udp_client/) | Sender mote firmware |
| [contiki/udp_dashboard_receiver](contiki/udp_dashboard_receiver/) | Receiver/RPL root firmware |
| [dashboard](dashboard/) | Python monitoring dashboard |
| [wokwi](wokwi/) | Separate Arduino-based simulation files |
| [Project report](docs/project-report.pdf) | Hardware design, communication architecture, energy analysis and proof-of-operation photographs |
| [Sensor node schematic](docs/sensor-node-schematic.drawio) | Editable electrical schematic |
| [Original team README](docs/original-project-readme.md) | Detailed project setup and original documentation |

## Demo dashboard

The original dashboard provides a simulated-data mode that does not require the physical hardware. Install the Python serial dependency (the original script imports it even in demo mode) and run from the project root:

```bash
python3 -m pip install pyserial
python3 dashboard/fire_alarm_dashboard.py --demo
```

Open `http://127.0.0.1:8080` to view the dashboard. CSV logs are created locally during a run. For physical hardware deployment, refer to the original team documentation and required Arduino/Contiki-NG toolchains.

## Wokwi simulation

[Open the original Wokwi project](https://wokwi.com/projects/463468804611511297).

The Wokwi files are a separate simulation of the sensing and local visual-feedback concept. Its Arduino sketch uses a DHT22, an analog potentiometer as a gas-level proxy, and an LED matrix. The sketch also references an I2C LCD, which is not listed in the supplied Wokwi diagram. It is not the final physical Arduino firmware or a simulation of the complete Zolertia network.

## Technical scope

The report documents prototype-level tests and nominal energy estimates; these are not independently validated safety or battery-life guarantees. This is an educational proof-of-concept, not a certified fire or gas detection, suppression, or life-safety system. It should not be relied on in an emergency. The prototype's direct 5 V to 3.3 V interface is a documented hardware limitation requiring electrical review before hardware reuse.

## Academic context

This project was developed collaboratively as a free-choice final project for the Wireless Sensor Networks course. The original software is from the team's public repository, [FireAlarmSys](https://github.com/u236098/FireAlarmSys), with original code and documentation preserved. The report and Wokwi resources are included as complementary project evidence. The supplied source files have not been edited.

Python syntax was checked, but the dashboard was not run to completion in the preparation environment because pyserial was unavailable. The Arduino and Contiki-NG firmware, Wokwi simulation and physical system have not been independently retested.
