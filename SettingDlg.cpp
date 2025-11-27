// SettingDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TelemetryDataVisualiz.h"
#include "SettingDlg.h"
#include "afxdialogex.h"
#include <initguid.h>
#include <devguid.h>
#include <setupapi.h>
#include <regstr.h>
#pragma comment(lib, "setupapi.lib")


IMPLEMENT_DYNAMIC(CSettingDlg, CDialogEx)

BEGIN_MESSAGE_MAP(CSettingDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDOK, &CSettingDlg::OnBnClickedOk)
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()


CSettingDlg::CSettingDlg(CTelemetryDataVisualizDlg* pParent)
	: CDialogEx(IDD_DIALOG_SETTING, pParent)
{
	m_brushDark.CreateSolidBrush(RGB(40, 40, 40));
	m_pParentDlg = pParent;
}

CSettingDlg::~CSettingDlg()
{
}

void CSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_CBString(pDX, IDC_COMBO_COM_PORT, m_selectedPort);
	DDX_CBString(pDX, IDC_COMBO_BURD, m_selectedBaud);
}

BOOL CSettingDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	initcontrols();

	return TRUE;
}

HBRUSH CSettingDlg::OnCtlColor(CDC * pDC, CWnd * pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(RGB(255, 255, 255)); 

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

void CSettingDlg::initcontrols()
{
	HDEVINFO hDevInfo = SetupDiGetClassDevs(&GUID_DEVCLASS_PORTS, NULL, NULL, DIGCF_PRESENT);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return;

	SP_DEVINFO_DATA devInfo;
	devInfo.cbSize = sizeof(SP_DEVINFO_DATA);

	for (DWORD i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &devInfo); ++i)
	{
		TCHAR friendlyName[256];
		if (SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_FRIENDLYNAME,
			NULL, (PBYTE)friendlyName, sizeof(friendlyName), NULL))
		{
			CString name(friendlyName);
			int start = name.Find(_T("(COM"));
			if (start != -1)
			{
				int end = name.Find(_T(")"), start);
				if (end != -1)
				{
					CString comPort = name.Mid(start + 1, end - start - 1);
					((CComboBox*)GetDlgItem(IDC_COMBO_COM_PORT))->AddString(comPort);
				}
			}
		}
	}

	SetupDiDestroyDeviceInfoList(hDevInfo);


	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_COM_PORT);
	int count = pCombo->GetCount();

	for (int i = 0; i < count; ++i)
	{
		CString itemText;
		pCombo->GetLBText(i, itemText);

		if (itemText.CompareNoCase(_T("COM4")) == 0)
		{
			pCombo->SetCurSel(i);
			break;
		}
	}

	CComboBox* pBaudCombo = (CComboBox*)GetDlgItem(IDC_COMBO_BURD);
	pBaudCombo->AddString(_T("9600"));
	pBaudCombo->AddString(_T("19200"));
	pBaudCombo->AddString(_T("38400"));
	pBaudCombo->AddString(_T("57600"));
	pBaudCombo->AddString(_T("115200"));
	pBaudCombo->SetCurSel(0); 

	SetDlgItemText(IDC_EDIT1_TIME, Time);
}

void CSettingDlg::OnBnClickedOk()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_COM_PORT);

	int selIndex = pCombo->GetCurSel();
	if (selIndex != CB_ERR)
	{
		pCombo->GetLBText(selIndex, m_selectedPort);
	}

	pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_BURD);

	selIndex = pCombo->GetCurSel();
	if (selIndex != CB_ERR)
	{
		pCombo->GetLBText(selIndex, m_selectedBaud);
	}

	GetDlgItemText(IDC_EDIT1_TIME, Time);

	if (m_pParentDlg)
	{
		m_pParentDlg->sleeptime = _ttoi(Time);
		((CTelemetryDataVisualizDlg*)m_pParentDlg)->updatecom(m_selectedPort, _ttoi(m_selectedBaud));
	}

	CDialogEx::OnOK();
}

void CSettingDlg::OnLButtonDown(UINT nFlags, CPoint point)
{

	ReleaseCapture();
	SendMessage(WM_NCLBUTTONDOWN, HTCAPTION, 0);

	CDialogEx::OnLButtonDown(nFlags, point);
}


