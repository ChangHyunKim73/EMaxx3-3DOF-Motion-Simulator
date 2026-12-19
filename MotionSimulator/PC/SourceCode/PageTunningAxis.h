#pragma once

// CPageTunningAxis 대화 상자입니다.

class CPageTunningAxis : public CMSTabPage
{
	DECLARE_DYNAMIC(CPageTunningAxis)

public:
	CPageTunningAxis(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CPageTunningAxis();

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

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDC_PAGE_TUNNING_AXIS };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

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
