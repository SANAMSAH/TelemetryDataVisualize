
// TelemetryDataVisualizDlg.h : header file
//
/***************************************************************************************
* @ClassName	    CTelemetryDataVisualizDlg
* @Description      this Window is use for UI data like Altitude , row ,pitch , yaw etc.. , we can aslo open settigns option , sned data, discoonect our port .
* @author			SANAM SAH
* @Member			Variable: See below
*                   Function: See below
* @exception
* @see
* @version			1.0
****************************************************************************************/

#pragma once
#include "afxcmn.h"
#include "MyPort.h"
#include "SettingDlg.h"
#define _UPDATE_UI_   (WM_USER + 100)
#include <d3d11.h>
#pragma comment(lib, "d3d11.lib")
#include "ViewClass.h"
struct TelemetryPacket {
	float latitude;
	float longitude;
	float altitude;
	float pitch;
	float roll;
	float yaw;
	float battery;
};
class CSettingDlg;
// CTelemetryDataVisualizDlg dialog
class CTelemetryDataVisualizDlg : public CDialogEx
{
// Construction
public:
	CTelemetryDataVisualizDlg(CWnd* pParent = NULL);
	void updatecom(CString port, DWORD budrate);
// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_TELEMETRYDATAVISUALIZ_DIALOG };
#endif
	int sleeptime;
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	CBrush m_brushDark;
	
private:
	CMyPort m_serial;
	CStdioFile m_logFile;
	CSettingDlg* m_pSettingsDlg = nullptr;
	int m_packetLossCount = 0;
	HANDLE m_hReadThread;   // Thread handle
	static DWORD WINAPI ReadThreadProc(LPVOID lpParam);
	void HandleTelemetryPacket(const TelemetryPacket& pkt);
	void CreateListControl();
	bool OpenComPortAndLogFile(CString port = _T("COM5"), DWORD budrate = 115200);
	BOOL createLogfile();
	volatile bool m_StopThread = false;
	BOOL IS_logFileOpen = false;
	CViewClass m_directXView;
	CString Command;
	
// Implementation
protected:
	HICON m_hIcon; 

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnClose();
	afx_msg LRESULT OnTelemetryDataUpdate(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_MyList;
	afx_msg void OnBnClickedButtonSetting();
	afx_msg void OnBnClickedButtonSend();
	afx_msg void OnBnClickedButtonClsoePort();
};
