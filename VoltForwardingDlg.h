
// VoltForwardingDlg.h : header file
//
#include <iostream>
#include <string>
#pragma once


// CVoltForwardingDlg dialog
class CVoltForwardingDlg : public CDialogEx
{
// Construction
public:
	CVoltForwardingDlg(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_VOLTFORWARDING_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CListBox m_status;
	CEdit m_write_volts;
	CEdit m_write_ai;
	CEdit m_write_addr;
	afx_msg void OnBnClickedSendVoltage();
	afx_msg void OnBnClickedClearStatus();
};
