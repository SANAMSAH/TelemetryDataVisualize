
/***************************************************************************************
* @ClassName	     CSettingDlg
* @Description      This class is used for change port and change burd rate and also we can change the time for reciving the data 
* @author			SANAM SAH
* @Member			Variable: See below
*                   Function: See below
* @exception
* @see
* @version			1.0
****************************************************************************************/
#pragma once
#include "afxwin.h"
#include "TelemetryDataVisualizDlg.h"


// CSettingDlg dialog
class CTelemetryDataVisualizDlg;
class CSettingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CSettingDlg)

public:
	CSettingDlg(CTelemetryDataVisualizDlg* pParent = nullptr);  
	virtual ~CSettingDlg();
	CBrush m_brushDark;
// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_SETTING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);   
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	DECLARE_MESSAGE_MAP()
public:
	CString m_selectedPort;
	CString m_selectedBaud;
	CString Time;
	CTelemetryDataVisualizDlg* m_pParentDlg;
private:
	void initcontrols();

public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};
