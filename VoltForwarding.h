
// VoltForwarding.h : main header file for the BACtoDAQ application
// Mike Galler- developer (mikeg@nist.gov)
// MAG BACtoDAQ utility program
// Purpose: Listens for BACnet messages (write-property) addressed to host machine as router. When one is received
//			the packet is examined for destination device. If it is one that is in the mapping data, the BACnet
//			message write-property value is converted to a voltage/value to be sent to the DAQ output channel mapped
//			to the BACnet input channel the original message was intended for.
//	Dependencies:
//			The BACtoDAQ program requires the BACdll2012 and NIACC DLLS. Both are also developed by MAG.
// Note:	Version 1 is designed to run on the VCBT Center/DAQ computer. If needed a more generalized version could
//			easily be produced. Contact Mike.

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CVoltForwardingApp:
// See VoltForwarding.cpp for the implementation of this class
//

class CVoltForwardingApp : public CWinApp
{
public:
	CVoltForwardingApp();

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
};

extern CVoltForwardingApp theApp;
