# C/C++ AUTOSAR Project and Python Autotest Framework for Embedded Linux SmartTV

This AUTOSAR Embedded project consist of : LIN, CAN, ETHERNET Stack;
Python LDF , DBC parser; CANoe (configuration for LIN, CAN, Scritp CAPL); Excerise and Practise 

- AUTOSAR_CAN_Stack: Full CAN stack for transmission and reception simple CAN message : 
SWC <-> RTE <-> COM <-> PduR <-> CanIf <-> Can

- AUTOSAR_Eth_Stack : Full Ethernet stack for transmission and reception Ethernet Frame using UDP and Ipv4 : SWC <-> RTE <-> COM <-> PDuR <-> SoAd <-> TcpIp <-> EthIf <-> Eth, EthTrcv

- AUTOSAR_LIN_Stack : Full LIN stack for transmission and reception LIN Frame with a schedule table included Uncoditional Frame and Sporadic Frame.
SWC <-> RTE <-> COM <-> PduR <-> LinIf <-> Lin

- CANoe : Configuration in CANoe and CAPL script

- Bidirectional_Tracebility : An documentation folder follow ASPICE (SWE.1 to SWE.6). Have Including Bidirectional Traceability Report 

- python : + Python Artifact for CAN, LIN , LDF , DBC parser and Python Practice 
           + Autotest Framework build on Python (serial, pytest)
- SEGGER_JLINK : Tool SEGGER JLINK via SWD ; nRF52840 Dongle Sniffer and Wireshark 

- MAKE file : Automatically compiler, linking, building to ELF, HEX file 

- src : source code 
- test : code test case 
- excercise : Excercise and practice 
    + bai01_types.c: type stdint
    + bai02_bitwise.c:  bitwise (set/clear/toggle/check)
    + bai03_can_signal.c: package and unpackage signal CAN
    + learn.c : For practical everyday


