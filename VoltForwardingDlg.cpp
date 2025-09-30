
// VoltForwardingDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "VoltForwarding.h"
#include "VoltForwardingDlg.h"
#include "afxdialogex.h"
#include "VoltListener.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

VoltListener myvl;

// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CVoltForwardingDlg dialog



CVoltForwardingDlg::CVoltForwardingDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_VOLTFORWARDING_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CVoltForwardingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATUS, m_status);
	DDX_Control(pDX, IDC_WRITE_VOLTS, m_write_volts);
	DDX_Control(pDX, IDC_WRITE_AI, m_write_ai);
	DDX_Control(pDX, IDC_WRITE_ADDR, m_write_addr);
}

BEGIN_MESSAGE_MAP(CVoltForwardingDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_SEND_VOLTAGE, &CVoltForwardingDlg::OnBnClickedSendVoltage)
	ON_BN_CLICKED(IDC_CLEAR_STATUS, &CVoltForwardingDlg::OnBnClickedClearStatus)
END_MESSAGE_MAP()


// CVoltForwardingDlg message handlers

BOOL CVoltForwardingDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	CTime	tnow = CTime::GetCurrentTime();
	CString cs1;

	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here
	SetTimer(1, 1000, NULL); // MAG 270722

	cs1.Format(L"%02d/%02d/%02d-%02d:%02d:%02d- ", tnow.GetMonth(), tnow.GetDay(), tnow.GetYear() - 2000, tnow.GetHour(), tnow.GetMinute(), tnow.GetSecond());

	m_status.AddString(cs1 + L"BACtoDAQ v1.0 by Mike Galler");
	m_status.AddString(cs1 + L"This utility listens for BACnet messages addressed to specific addresses");
	m_status.AddString(cs1 + L"and maps them to output channels on a NI DAQ connected to the inputs");
	m_status.AddString(cs1 + L"on the controllers the BACnet messages are directed to.");
	m_status.AddString(cs1 + L"Starting to listen for BACnet commands...");

	m_write_addr.SetWindowText(L"1");
	m_write_volts.SetWindowText(L"2.5");
	m_write_ai.SetWindowText(L"1");


	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CVoltForwardingDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CVoltForwardingDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CVoltForwardingDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CVoltForwardingDlg::OnTimer(UINT_PTR nIDEvent)
{
	std::string crString;
	CString cs1;
	CString cs2;

	// TODO: Add your message handler code here and/or call default
	switch (nIDEvent)
	{
	case 1: // default 1 second timer
		myvl.CheckRequests();
		do {
			// NOTE time is embedded in saved status strings
			crString = myvl.GetStatusString();
			cs2 = crString.c_str();
			if (crString.size() > 0) m_status.AddString(cs2);
		} while (crString.size() > 0);

		break;
	default:
		break;
	}

	m_status.SetCurSel(m_status.GetCount() - 1);
	CDialogEx::OnTimer(nIDEvent);
}


void CVoltForwardingDlg::OnBnClickedSendVoltage()
{
	// TODO: Add your control notification handler code here
	CString cs1;
	CString wraddr;
	CString wrvolts;
	CString wrid;
	char slotName[] = "DAC2A";
	int wireID = 0;
	int i = 0;
	int objInst = 0;
	double writeVolts = 0;

	m_write_addr.GetWindowText(wraddr);
	m_write_volts.GetWindowText(wrvolts);
	m_write_ai.GetWindowText(wrid);

	writeVolts = std::stod(wrvolts.GetString());
	wireID = std::stoi(wrid.GetString());
	wireID -= 1;  // ZERO INDEX for wires, they start at 0 not 1
	if ((wraddr.Compare(L"B") == 0) || (wraddr.Compare(L"0B") == 0)) wireID += 8;

	writeNIvalue(slotName, wireID, writeVolts);

}


void CVoltForwardingDlg::OnBnClickedClearStatus()
{
	// TODO: Add your control notification handler code here
	m_status.ResetContent();
}
