
// TelemetryDataVisualizDlg.cpp : implementation file
//
/***************************************************************************************/
/*@FunctionName	    
* @Description      
* @author           Sanam Sah
* @param
* @return		
* @exception
* @see
* @version			1.0
***************************************************************************************/


#include "stdafx.h"
#include "TelemetryDataVisualiz.h"
#include "TelemetryDataVisualizDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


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


// CTelemetryDataVisualizDlg dialog



CTelemetryDataVisualizDlg::CTelemetryDataVisualizDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_TELEMETRYDATAVISUALIZ_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	IS_logFileOpen = false;
	sleeptime = 1;
	Command = "";
}

void CTelemetryDataVisualizDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_TELEMETRY_DATA, m_MyList);
}

BEGIN_MESSAGE_MAP(CTelemetryDataVisualizDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_CLOSE()
	ON_WM_CTLCOLOR()
	ON_WM_QUERYDRAGICON()
	ON_MESSAGE(_UPDATE_UI_, &CTelemetryDataVisualizDlg::OnTelemetryDataUpdate)
	ON_BN_CLICKED(IDC_BUTTON_SETTING, &CTelemetryDataVisualizDlg::OnBnClickedButtonSetting)
	ON_BN_CLICKED(IDC_BUTTON_SEND, &CTelemetryDataVisualizDlg::OnBnClickedButtonSend)
	ON_BN_CLICKED(IDC_BUTTON_CLSOE_PORT, &CTelemetryDataVisualizDlg::OnBnClickedButtonClsoePort)
END_MESSAGE_MAP()


// CTelemetryDataVisualizDlg message handlers


BOOL CTelemetryDataVisualizDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.
	m_brushDark.CreateSolidBrush(RGB(40, 40, 40));
	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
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

	CreateListControl();
	
	CRect rect;
	GetDlgItem(IDC_OBJECT_VIEW)->GetWindowRect(&rect);
	ScreenToClient(&rect);
	m_directXView.Create(NULL, NULL, WS_CHILD | WS_VISIBLE, rect, this, 1234);

	bool confirm = OpenComPortAndLogFile();

	if (confirm)
	{
		m_hReadThread = CreateThread(NULL, 0, ReadThreadProc, this, 0, NULL);
	}
	return TRUE; 
}


void CTelemetryDataVisualizDlg::OnSysCommand(UINT nID, LPARAM lParam)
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
void CTelemetryDataVisualizDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this);

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

HBRUSH CTelemetryDataVisualizDlg::OnCtlColor(CDC * pDC, CWnd * pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(RGB(200, 200, 200));

	switch (nCtlColor)
	{
	case CTLCOLOR_DLG:
		return m_brushDark;
	case CTLCOLOR_STATIC:
	case CTLCOLOR_BTN:
	case CTLCOLOR_EDIT:
	case CTLCOLOR_LISTBOX:
		pDC->SetBkColor(RGB(30, 30, 30));
		return m_brushDark;
	default:
		return hbr;
	}
}
HCURSOR CTelemetryDataVisualizDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CTelemetryDataVisualizDlg::OnClose()
{
	m_StopThread = true;  // signal thread to exit
	WaitForSingleObject(m_hReadThread, INFINITE);
	CloseHandle(m_hReadThread);
	if (m_logFile.m_hFile != NULL)
		m_logFile.Close();

	CDialogEx::OnClose();
}

LRESULT CTelemetryDataVisualizDlg::OnTelemetryDataUpdate(WPARAM wParam, LPARAM lParam)
{
	TelemetryPacket* pkt = reinterpret_cast<TelemetryPacket*>(lParam);

	HandleTelemetryPacket(*pkt);

	delete pkt;

	return 0;
}

DWORD WINAPI CTelemetryDataVisualizDlg::ReadThreadProc(LPVOID lpParam)
{
	CTelemetryDataVisualizDlg* pDlg = (CTelemetryDataVisualizDlg*)lpParam;

	BYTE buffer[sizeof(TelemetryPacket)];
	DWORD bytesRead = 0;

	while (!pDlg->m_StopThread)
	{
		if (pDlg->m_serial.ReadData(buffer, sizeof(buffer), bytesRead) &&
			bytesRead == sizeof(TelemetryPacket))
		{
			TelemetryPacket pkt;
			memcpy(&pkt, buffer, sizeof(pkt));
			pDlg->PostMessage(_UPDATE_UI_, 0, (LPARAM)new TelemetryPacket(pkt));

		}
		else
		{
			pDlg->m_packetLossCount++;
		}

		DWORD t = pDlg->sleeptime * 1000;
		Sleep(t); 
	}

	return 0;
}

void CTelemetryDataVisualizDlg::HandleTelemetryPacket(const TelemetryPacket & pkt)
{

	CString str;

	CTime logTime = CTime::GetCurrentTime();
	CString strLogTime;
	strLogTime.Format(_T("%02d:%02d:%02d"), logTime.GetHour(), logTime.GetMinute(), logTime.GetSecond());
	GetDlgItem(IDC_STATIC15)->SetWindowText(strLogTime);
	int nItem = m_MyList.InsertItem(m_MyList.GetItemCount(), strLogTime);

	str.Format(_T("%.1f"), pkt.battery);
	GetDlgItem(IDC_STATIC_BATTERY)->SetWindowText(str);
	m_MyList.SetItemText(nItem, 1, str);

	str.Format(_T("%.2f"), pkt.altitude);
	GetDlgItem(IDC_STATIC_ALTITUDE)->SetWindowText(str);
	m_MyList.SetItemText(nItem, 2, str);

	str.Format(_T("%.4f"), pkt.latitude);
	GetDlgItem(IDC_STATIC_LATITUDE)->SetWindowText(str);
	m_MyList.SetItemText(nItem, 3, str);

	str.Format(_T("%.4f"), pkt.longitude);
	GetDlgItem(IDC_STATIC_LONGITUDE)->SetWindowText(str);
	m_MyList.SetItemText(nItem, 4, str);

	str.Format(_T("%.2f"), pkt.pitch);
	GetDlgItem(IDC_STATIC_PITCH)->SetWindowText(str);
	m_MyList.SetItemText(nItem, 5, str);

	str.Format(_T("%.2f"), pkt.yaw);
	GetDlgItem(IDC_STATIC_YAW)->SetWindowText(str);
	m_MyList.SetItemText(nItem, 6, str);

	str.Format(_T("%.2f"), pkt.roll);
	GetDlgItem(IDC_STATIC_ROLL)->SetWindowText(str);
	m_MyList.SetItemText(nItem, 7, str);
	
	CString logLine;
	logLine.Format(_T("%s, %.4f, %.4f, %.2f, %.2f, %.2f, %.2f, %.1f,%s\n"),
		strLogTime,
		pkt.latitude, pkt.longitude, pkt.altitude,
		pkt.pitch, pkt.roll, pkt.yaw, pkt.battery, Command);

	Command = "";

	m_logFile.WriteString(logLine);

	str.Format(_T("%d"), m_packetLossCount);
	GetDlgItem(IDC_STATIC_DATALOSS)->SetWindowText(str);
	

	m_directXView.m_pitch = pkt.pitch * XM_PI / 180.0f;
	m_directXView.m_yaw = pkt.yaw   * XM_PI / 180.0f;
	m_directXView.m_roll = pkt.roll  * XM_PI / 180.0f;

	if (::IsWindow(m_directXView.m_hWnd))  
		m_directXView.Invalidate(FALSE);
}

void CTelemetryDataVisualizDlg::CreateListControl()
{

	m_MyList.ModifyStyle(0, LVS_REPORT | LVS_SHOWSELALWAYS);
	m_MyList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);


	m_MyList.InsertColumn(0, _T("Time"), LVCFMT_LEFT, 100);
	m_MyList.InsertColumn(1, _T("Battery"), LVCFMT_LEFT, 100);
	m_MyList.InsertColumn(2, _T("Altitude"), LVCFMT_LEFT, 100);
	m_MyList.InsertColumn(3, _T("Latitude"), LVCFMT_LEFT, 120);
	m_MyList.InsertColumn(4, _T("Longitude"), LVCFMT_LEFT, 120);
	m_MyList.InsertColumn(5, _T("pitch"), LVCFMT_LEFT, 100);
	m_MyList.InsertColumn(6, _T("Roll"), LVCFMT_LEFT, 100);
	m_MyList.InsertColumn(6, _T("Yaw"), LVCFMT_LEFT, 100);
}

bool CTelemetryDataVisualizDlg::OpenComPortAndLogFile(CString port, DWORD budrate)
{
	m_serial.ClosePort();
	bool flag = true;
	if (!m_serial.OpenPort(port, budrate))
	{
		CString msg;
		msg.Format(_T("Faild to open %s connect new port from Setting button"), port);
		AfxMessageBox(msg);
		flag = false;
	}

	if (!createLogfile())
	{
		AfxMessageBox(_T("Faild to create csv file"));
	}
	else
		IS_logFileOpen = true;

	if(flag)
		 SetDlgItemText(IDC_STATIC_PORT_NAME, port);

	return flag;

}

BOOL CTelemetryDataVisualizDlg::createLogfile()
{
	if (!IS_logFileOpen)
	{
		TCHAR exePath[MAX_PATH] = { 0 };
		GetModuleFileName(NULL, exePath, MAX_PATH);

		CString exeFolder = exePath;
		int lastSlash = exeFolder.ReverseFind('\\');
		if (lastSlash != -1)
			exeFolder = exeFolder.Left(lastSlash + 1);

		CString logFilePath = exeFolder + _T("telemetry_log.csv");
		SetDlgItemText(IDC_STATIC_CSV_PATH, logFilePath);
		BOOL bFileExists = PathFileExists(logFilePath);

		if (!m_logFile.Open(logFilePath,
			CFile::modeCreate | CFile::modeWrite | CFile::modeNoTruncate))
		{
			CString msg;
			msg.Format(_T("Failed to open or create log file:\n%s"), logFilePath);
			AfxMessageBox(msg);
			return FALSE;
		}

		m_logFile.SeekToEnd();

		if (!bFileExists)
		{
			m_logFile.WriteString(_T("Time,Latitude,Longitude,Altitude,Pitch,Roll,Yaw,Battery,commands\n"));
		}
	}

	return TRUE;
}

void CTelemetryDataVisualizDlg::updatecom(CString port, DWORD budrate)
{
	bool confirm = OpenComPortAndLogFile(port, budrate);

	if (confirm && m_hReadThread == nullptr)
	{
		m_hReadThread = CreateThread(NULL, 0, ReadThreadProc, this, 0, NULL);
	}
}



void CTelemetryDataVisualizDlg::OnBnClickedButtonSetting()
{
	if (m_pSettingsDlg == nullptr)
	{
		m_pSettingsDlg = new CSettingDlg(this);
		m_pSettingsDlg->Time.Format(_T("%d"), sleeptime);
		m_pSettingsDlg->Create(IDD_DIALOG_SETTING, this); 
		m_pSettingsDlg->ShowWindow(SW_SHOW);

	}
	else
	{
		m_pSettingsDlg->ShowWindow(SW_SHOW);
	}
}


void CTelemetryDataVisualizDlg::OnBnClickedButtonSend()
{
	CString str;
	GetDlgItem(IDC_EDIT_VALUE)->GetWindowText(str);
	float value = static_cast<float>(_tstof(str));
	if (m_serial.IsOpen())
	{
		m_serial.WriteData((BYTE*)&value, sizeof(float));
		Command = str;
	}
	else
	{
		AfxMessageBox(_T("COM port not open!"));
	}
}


void CTelemetryDataVisualizDlg::OnBnClickedButtonClsoePort()
{
	m_serial.ClosePort();
	SetDlgItemText(IDC_STATIC_PORT_NAME, _T("NA"));
}
