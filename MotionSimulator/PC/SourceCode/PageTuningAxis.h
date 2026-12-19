#pragma once

// CPageTuningAxis dialog

class CPageTuningAxis : public CMSTabPage
{
	DECLARE_DYNAMIC(CPageTuningAxis)

public:
	CPageTuningAxis(CWnd* pParent = NULL);   // Standard constructor
	virtual ~CPageTuningAxis();

	void OnMouseUpGrid();
	void OnDblClickGrid();

	void ListupParameter();
	void UpdateParameter();
	void SetGridCellData(long Col, long Row, long Data);
	void SetGridCellData(long Col, long Row, double Data);
	void SetGridCellData(long Col, long Row, int Data);

	static int GridHookFunction(CMSVirtualGrid *pControl, CMSVirtualGrid::_GRID_MSG Message, int x, int y, LPARAM Para1, LPARAM Para2);

	bool	m_bModify;
	int		m_nCurrentUserMode;

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDC_PAGE_TUNING_AXIS };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CMSGroupBox m_GroupBox1;
	CMSVirtualGrid m_Grid;
	CMSCheckBox m_chkMasterPID;
	CMSLabel m_Label1;
	CMSLabel m_Label2;
	CMSLabel m_Label3;
	CMSLabel m_Label4;
	CMSLabel m_Label5;
	CMSLabel m_Label6;
	CMSLabel m_Label7;

	CMSEditBox m_edtGainP_Up;
	CMSEditBox m_edtGainI_Up;
	CMSEditBox m_edtGainD_Up;
	CMSEditBox m_edtGainP_Down;
	CMSEditBox m_edtGainI_Down;
	CMSEditBox m_edtGainD_Down;
	CMSEditBox m_edtPowerLimit;
};
