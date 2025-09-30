#pragma once
#include "BACnet_api.h"
#include <vector>

extern "C" __declspec(dllimport) int fnBACdllGetBAC(datatransfer * mydata);
extern "C" __declspec(dllimport) int _stdcall WPCInit(void);
extern "C" __declspec(dllimport) int GetAdapterLabelLV(int i, char* label);
extern "C" __declspec(dllimport) int GetDefaultAdapter(void);
extern "C" __declspec(dllimport) int SetDefaultAdapterLV(char* id);

extern "C" __declspec(dllexport) int __cdecl writeNIvalue(char* channel, int wire, double data);

class VoltListener
{
private:
	std::vector<datatransfer>	mydt;  // data transfer array to receive BACnet traffic, use mydt.data() to get to pointer array
	std::vector<std::string>	mystat; // status strings for display
	int							prevCyclePackets;  // count to help with display

public:
	VoltListener();	// constructor
	void CheckRequests();
	int EvalWriteRequest(int packetID);
	std::string GetStatusString();
};

