#include "pch.h"
#include "VoltListener.h"

//extern 

VoltListener::VoltListener()
{
	int i = 0;
	int ac = 0;
	int da = 0; // default adapter
	char mylabel[100] = {};


	mydt.resize(250);

	prevCyclePackets = -1;

	ac = WPCInit();
	da = GetDefaultAdapter();
	SetDefaultAdapterLV("0");
	for (i = 0; i < ac; i++) {
		GetAdapterLabelLV(i, &mylabel[0]);
	}

}

void
VoltListener::CheckRequests()
{
	int i = 0;
	int rc = 0;
	int sentSum = 0;
	std::stringstream ss;
	std::string	myst;
	char  chs[50] = {};
	int sentPacketID = -1;

	rc = fnBACdllGetBAC(mydt.data());  // MAG note runs init on first call

	for (i = 0; i < rc; i++){  // loop through responses, search for write requests to this IP
		switch (mydt[i].choice){
			case 0: 
				switch (mydt[i].packet.confREQ.choice) {
					case 12: // read property (TODO for future use)
						//EvalReadRequest () function does not exist yet...
						break;
					case 15: // write property
						sentSum += EvalWriteRequest(i);
						if (sentPacketID == -1) sentPacketID = i;	// MAG save packet ID for first packet sent- used for printout
						//if(mydt[i].dest.devAddr.net == 31)
						break;
					default: break;
				}
				break;
			default:// Must be confirmed-request
				break;
		}
		// packet has been evaluated, move to next		
	}

	// don't print out if just repeating no packets sent
	if (!((prevCyclePackets == 0) && (sentSum == 0))) {
		CTime tnow = CTime::GetCurrentTime();
		CString cs1;
		//cs1.Format( L"%02d/%02d/%02d-%02d:%02d:%02d- ", tnow.GetMonth(), tnow.GetDay(), tnow.GetYear() - 2000, tnow.GetHour(), tnow.GetMinute(), tnow.GetSecond());
		sprintf_s(chs, "%02d/%02d/%02d-%02d:%02d:%02d- ", tnow.GetMonth(), tnow.GetDay(), tnow.GetYear() - 2000, tnow.GetHour(), tnow.GetMinute(), tnow.GetSecond());

		prevCyclePackets = sentSum;
		ss << chs << "Send " << sentSum << "/" << rc << " packets ";
		if (sentPacketID > -1) {  // MAG show IP address of sender if available TODO add for routed/MAC address senders
			if (mydt[sentPacketID].source.devAddr.ip_or_eth == 1) {
				ss << (int)mydt[sentPacketID].source.devAddr.ip[0] << "." << (int)mydt[sentPacketID].source.devAddr.ip[1] << "." <<
					(int)mydt[sentPacketID].source.devAddr.ip[2] << "." << (int)mydt[sentPacketID].source.devAddr.ip[3];
			}
		}
		ss << ".";
		myst = ss.str();
		mystat.push_back(myst);
	}

	return;
}


// MAG 250722
// Determines if packet (ID) has an actionable request
// Returns 1 if a packet was sent, 0 if not
int
VoltListener::EvalWriteRequest(int packetID)
{
	datatransfer* mp; // convenience pointer
	char slotName[] = "DAC2A";
	int wireID = 0;
	int i = 0;
	int objInst = 0;
	double inValue = 0;;
	double writeVolts = 0;
	CString cs1;
	CString cs2;
	CString outdev;
	CTime tnow = CTime::GetCurrentTime();
	
	cs2.Format(L"%02d/%02d/%02d-%02d:%02d:%02d- ", tnow.GetMonth(), tnow.GetDay(), tnow.GetYear() - 2000, tnow.GetHour(), tnow.GetMinute(), tnow.GetSecond());

	// check bounds
	if (packetID < 0) return 0;
	if (packetID >= mydt.size()) return 0;

	// assign mp 
	mp = mydt.data() + packetID; // MAG this should work...
	
	// check for network
	if (mp->dest.devAddr.net != 31) return 0;

	// check for BACnet object type, must be AI
	if (mp->packet.confREQ.service.writeProp.objid.object != 0) return 0;

	// check for present-value
	if (mp->packet.confREQ.service.writeProp.prop != 85) return 0;  // only present-value is accepted

	objInst = mp->packet.confREQ.service.writeProp.objid.id;

	// check that value type is double or real, can't send other types to AI
	switch (mp->packet.confREQ.service.writeProp.value.type) {
		case 4: inValue = mp->packet.confREQ.service.writeProp.value.value.r;  break;	// real
		case 5: inValue = mp->packet.confREQ.service.writeProp.value.value.d;  break;	// double
		default: return 0;
	}

	// check for device address, route to correct wire
	switch (mp->dest.devAddr.mac_device[0]){
		case 0x0A:	// G36 VAV 1
			wireID = mp->packet.confREQ.service.writeProp.objid.id;			// wire 1, no offset
			//outdev = "0x0A";
			break;
		case 0x0B:	// G36 VAV 2
			wireID = mp->packet.confREQ.service.writeProp.objid.id + 8;		// wire 2, offset 8
			//outdev = "0x0B";
			break;
		case 0x0E:	// Pre36 VAV 1
			wireID = mp->packet.confREQ.service.writeProp.objid.id + 32;	// wire 1, no offset
			break;
		case 0x0F:	// Pre36 VAV 2
			wireID = mp->packet.confREQ.service.writeProp.objid.id + 40;	// wire 2, offset 8
			break;
		default:
			//wireID = 1; // for testing !!!
			return 0;
	}
	outdev.Format(L"0x%02X", mp->dest.devAddr.mac_device[0]);

	wireID -= 1;  // ZERO INDEX for wires, they start at 0 not 1. AI1 (BACnet) -> ao0 (NI input)

	switch (wireID%8){
		case 0:
			writeVolts = inValue * 5.0 / 1500.0; // scale from 0-1500 CFM to 0-5 V
			break;
		case 1: 
		case 2:
			writeVolts = inValue * 5.0 / 120.0; // scale from 0-120 F to 0-5 V
			break;
		default:
			writeVolts = inValue * 5.0 / 3.0; // scale from 0-2 PSI to 0-5 V (low value for unknown range)
			break;
	}

	// Range check
	if(writeVolts < 0) writeVolts = 0;
	if(writeVolts > 5) writeVolts = 5;

	cs1.Format(L"Send voltage to DNET 31 MAC %s Value %5.2f Voltage %5.2f", outdev.GetString(), inValue, writeVolts);
	std::string ss1 = CStringA(cs2 + cs1);
	mystat.push_back(ss1);
	// GOAL:
	writeNIvalue(slotName, wireID, writeVolts);

	return 1;
}

std::string
VoltListener::GetStatusString()
{
	std::string temps = "";

	if (mystat.size() == 0) return temps;
	temps = mystat[0];
	mystat.erase(mystat.begin());

	return temps;
}