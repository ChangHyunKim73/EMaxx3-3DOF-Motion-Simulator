// PageTunningAxis.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "PageTunningAxis.h"
#include "afxdialogex.h"


// CPageTunningAxis 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPageTunningAxis, CMSTabPage)

CPageTunningAxis::CPageTunningAxis(CWnd* pParent /*=NULL*/)
	: CMSTabPage(IDC_PAGE_TUNNING_AXIS, pParent)
{
	m_nCurrentUserMode = 1;//standard
	m_bModify = false;
}

CPageTunningAxis::~CPageTunningAxis()
{
}

void CPageTunningAxis::DoDataExchange(CDataExchange* pDX)
{
	CMSTabPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GROUPBOX1, m_GroupBox1);
	DDX_Control(pDX, IDC_GRID, m_Grid);
	DDX_Control(pDX, IDC_CHECK_MASTER_PID, m_chkMasterPID);
	DDX_Control(pDX, IDC_LABEL1, m_Label1);
	DDX_Control(pDX, IDC_LABEL2, m_Label2);
	DDX_Control(pDX, IDC_LABEL3, m_Label3);
	DDX_Control(pDX, IDC_LABEL4, m_Label4);
	DDX_Control(pDX, IDC_LABEL5, m_Label5);
	DDX_Control(pDX, IDC_LABEL6, m_Label6);
	DDX_Control(pDX, IDC_LABEL7, m_Label7);
	DDX_Control(pDX, IDC_EDIT1, m_edtGainP_Up);
	DDX_Control(pDX, IDC_EDIT2, m_edtGainI_Up);
	DDX_Control(pDX, IDC_EDIT3, m_edtGainD_Up);
	DDX_Control(pDX, IDC_EDIT4, m_edtGainP_Down);
	DDX_Control(pDX, IDC_EDIT5, m_edtGainI_Down);
	DDX_Control(pDX, IDC_EDIT6, m_edtGainD_Down);
	DDX_Control(pDX, IDC_EDIT7, m_edtPowerLimit);
}


BEGIN_MESSAGE_MAP(CPageTunningAxis, CMSTabPage)
END_MESSAGE_MAP()


// CPageTunningAxis 메시지 처리기입니다.


BOOL CPageTunningAxis::OnInitDialog()
{
	CMSTabPage::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_edtPowerLimit.SetRange(1, 128);
	m_edtGainP_Up.SetRange(0.0, 9.99);
	m_edtGainP_Down.SetRange(0.0, 9.99);
	m_edtGainI_Up.SetRange(0.0, 9.99);
	m_edtGainI_Down.SetRange(0.0, 9.99);
	m_edtGainD_Up.SetRange(0.0, 9.99);
	m_edtGainD_Down.SetRange(0.0, 9.99);

	ListupParameter();
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CPageTunningAxis::ListupParameter()
{
	int Index, Col;

	m_chkMasterPID.SetCheck(gINI.m_GameData[m_nCurrentUserMode].bIndividualPID ? false : true);
	m_edtGainP_Up.SetData(gINI.m_GameData[m_nCurrentUserMode].P[0]);
	m_edtGainI_Up.SetData(gINI.m_GameData[m_nCurrentUserMode].I[0]);
	m_edtGainD_Up.SetData(gINI.m_GameData[m_nCurrentUserMode].D[0]);

	m_edtGainP_Down.SetData(gINI.m_GameData[m_nCurrentUserMode].P[1]);
	m_edtGainI_Down.SetData(gINI.m_GameData[m_nCurrentUserMode].I[1]);
	m_edtGainD_Down.SetData(gINI.m_GameData[m_nCurrentUserMode].D[1]);

	m_edtPowerLimit.SetData(gINI.m_GameData[m_nCurrentUserMode].PowerLimit);
	
	// Grid configuration
	m_Grid.SetHookFunction(GridHookFunction);
	m_Grid.SetRedraw(false);
	m_Grid.SetVirtualMode(false);
	m_Grid.SetRowAutoLabeling(false);

	CString tmpstr;
	tmpstr.Format(_T("Parameter                                  |Axis#1        |Axis#2        |Axis#3        "));
	m_Grid.SetFormatString(tmpstr);
	m_Grid.SetColAlignment(0, CMSVirtualGrid::ALIGN_LEFTCENTER);
	m_Grid.SetRows(13);

	m_Grid.SetTextMatrix(0, 1, _T("PID-P Up"));
	m_Grid.SetTextMatrix(0, 2, _T("PID-P Down"));
	m_Grid.SetTextMatrix(0, 3, _T("PID-I Up"));
	m_Grid.SetTextMatrix(0, 4, _T("PID-I Down"));
	m_Grid.SetTextMatrix(0, 5, _T("PID-D Up"));
	m_Grid.SetTextMatrix(0, 6, _T("PID-D Down"));
	m_Grid.SetTextMatrix(0, 7, _T("Power Limit"));
	m_Grid.SetTextMatrix(0, 8, _T("Lowpass Filter"));

	m_Grid.SetTextMatrix(0, 9, _T("Negative Limit"));
	m_Grid.SetTextMatrix(0, 10, _T("Positive Limit"));
	m_Grid.SetTextMatrix(0, 11, _T("Origin Offset"));
	m_Grid.SetTextMatrix(0, 12, _T("Motor Direction"));

	
	for (Index = 0; Index < 3; Index++) {
		Col = Index + 1;
		SetGridCellData(Col, 1, gINI.m_GameData[m_nCurrentUserMode].Axis[Index].P[0]);
		SetGridCellData(Col, 2, gINI.m_GameData[m_nCurrentUserMode].Axis[Index].P[1]);
		SetGridCellData(Col, 3, gINI.m_GameData[m_nCurrentUserMode].Axis[Index].I[0]);
		SetGridCellData(Col, 4, gINI.m_GameData[m_nCurrentUserMode].Axis[Index].I[1]);
		SetGridCellData(Col, 5, gINI.m_GameData[m_nCurrentUserMode].Axis[Index].D[0]);
		SetGridCellData(Col, 6, gINI.m_GameData[m_nCurrentUserMode].Axis[Index].D[1]);
		SetGridCellData(Col, 7, gINI.m_GameData[m_nCurrentUserMode].Axis[Index].PowerLimit);
		//SetGridCellData(Col, 8, gINI.m_GameData[m_nCurrentUserMode].Lo);
		SetGridCellData(Col, 9, gINI.m_GameData[m_nCurrentUserMode].Axis[Index].NegativeLimit);
		SetGridCellData(Col, 10, gINI.m_GameData[m_nCurrentUserMode].Axis[Index].PositiveLimit);
		SetGridCellData(Col, 11, gINI.m_GameData[m_nCurrentUserMode].Axis[Index].OriginOffset);
		m_Grid.SetTextMatrix(Col, 12, gINI.m_GameData[m_nCurrentUserMode].Axis[Index].MotorDirection ? _T("Normal") : _T("Reverse"));
	}
	m_Grid.SetRedraw(true);
	m_bModify = false;
}

void CPageTunningAxis::UpdateParameter()
{
	int Index, Col, Mode;

	gINI.m_GameData[m_nCurrentUserMode].bIndividualPID = m_chkMasterPID.GetCheck() ? false : true;
	m_edtGainP_Up.GetData(gINI.m_GameData[m_nCurrentUserMode].P[0]);
	m_edtGainI_Up.GetData(gINI.m_GameData[m_nCurrentUserMode].I[0]);
	m_edtGainD_Up.GetData(gINI.m_GameData[m_nCurrentUserMode].D[0]);

	m_edtGainP_Down.GetData(gINI.m_GameData[m_nCurrentUserMode].P[1]);
	m_edtGainI_Down.GetData(gINI.m_GameData[m_nCurrentUserMode].I[1]);
	m_edtGainD_Down.GetData(gINI.m_GameData[m_nCurrentUserMode].D[1]);

	m_edtPowerLimit.GetData(gINI.m_GameData[m_nCurrentUserMode].PowerLimit);

	for (Index = 0; Index < 3; Index++) {
		Col = Index + 1;
		gINI.m_GameData[m_nCurrentUserMode].Axis[Index].P[0] = _ttof(m_Grid.GetTextMatrix(Col, 1));
		gINI.m_GameData[m_nCurrentUserMode].Axis[Index].P[1] = _ttof(m_Grid.GetTextMatrix(Col, 2));
		gINI.m_GameData[m_nCurrentUserMode].Axis[Index].I[0] = _ttof(m_Grid.GetTextMatrix(Col, 3));
		gINI.m_GameData[m_nCurrentUserMode].Axis[Index].I[1] = _ttof(m_Grid.GetTextMatrix(Col, 4));
		gINI.m_GameData[m_nCurrentUserMode].Axis[Index].D[0] = _ttof(m_Grid.GetTextMatrix(Col, 5));
		gINI.m_GameData[m_nCurrentUserMode].Axis[Index].D[1] = _ttof(m_Grid.GetTextMatrix(Col, 6));
		gINI.m_GameData[m_nCurrentUserMode].Axis[Index].PowerLimit = _ttof(m_Grid.GetTextMatrix(Col, 7));
		//
		gINI.m_GameData[m_nCurrentUserMode].Axis[Index].NegativeLimit = _ttol(m_Grid.GetTextMatrix(Col, 9));
		gINI.m_GameData[m_nCurrentUserMode].Axis[Index].PositiveLimit = _ttol(m_Grid.GetTextMatrix(Col, 10));
		gINI.m_GameData[m_nCurrentUserMode].Axis[Index].OriginOffset = _ttol(m_Grid.GetTextMatrix(Col, 11));
		gINI.m_GameData[m_nCurrentUserMode].Axis[Index].MotorDirection = m_Grid.GetTextMatrix(Col, 12) == _T("Normal") ? 1 : 0;
	}
	
	for (Mode = 0; Mode < 3; Mode++) {
		if (Index != m_nCurrentUserMode) {
			for (Index = 0; Index < 3; Index++) {
				gINI.m_GameData[Mode].Axis[Index].NegativeLimit = gINI.m_GameData[m_nCurrentUserMode].Axis[Index].NegativeLimit;
				gINI.m_GameData[Mode].Axis[Index].PositiveLimit = gINI.m_GameData[m_nCurrentUserMode].Axis[Index].PositiveLimit;
				gINI.m_GameData[Mode].Axis[Index].OriginOffset = gINI.m_GameData[m_nCurrentUserMode].Axis[Index].OriginOffset;
				gINI.m_GameData[Mode].Axis[Index].MotorDirection = gINI.m_GameData[m_nCurrentUserMode].Axis[Index].MotorDirection;
			}
		}
	}
	m_bModify = false;
}


void CPageTunningAxis::SetGridCellData(long Col, long Row, long Data)
{
	CString tbuff;
	tbuff.Format(_T("%lu"), Data);
	m_Grid.SetTextMatrix(Col, Row, tbuff);
}

void CPageTunningAxis::SetGridCellData(long Col, long Row, double Data)
{
	CString tbuff;
	tbuff.Format(_T("%0.3f"), Data);
	m_Grid.SetTextMatrix(Col, Row, tbuff);
}

void CPageTunningAxis::SetGridCellData(long Col, long Row, int Data)
{
	CString tbuff;
	tbuff.Format(_T("%d"), Data);
	m_Grid.SetTextMatrix(Col, Row, tbuff);
}


void CPageTunningAxis::OnMouseUpGrid()
{
	// TODO: Add your control notification handler code here
	long Col, Col2, Row, Row2, swap;

	Col = m_Grid.GetCol();
	Row = m_Grid.GetRow();
	Col2 = m_Grid.GetColSel();
	Row2 = m_Grid.GetRowSel();
	if (Col > Col2) {
		swap = Col;
		Col = Col2;
		Col2 = swap;
	}
	if (Row > Row2) {
		swap = Row;
		Row = Row2;
		Row2 = swap;
	}

	if (Col == Col2 && Row == 1 && Row2 == m_Grid.GetRows() - 1) {
		/*
		CMenu menu;
		CPoint pt;
		VERIFY(menu.LoadMenu(IDR_POPUP_MENU1));
		CMenu* popup = menu.GetSubMenu(4);
		ASSERT(popup);
		UINT nState;
		nState = popup->GetMenuState(0, MF_BYPOSITION);
		popup->ModifyMenu(0, MF_BYPOSITION | nState, popup->GetMenuItemID(0), gLang.GetString(1501) + _T("\tCtrl+C"));
		nState = popup->GetMenuState(1, MF_BYPOSITION);
		popup->ModifyMenu(1, MF_BYPOSITION | nState, popup->GetMenuItemID(1), gLang.GetString(1502) + _T("\tCtrl+V"));
		GetCursorPos(&pt);
		popup->EnableMenuItem(IDM_PASTE, m_bCopy == true ? MF_ENABLED : MF_GRAYED);
		popup->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, pt.x, pt.y, this);
		*/
	}
	else {
		if (Row == 12) {
			//m_Grid.SetTextMatrix(Col, Row ,m_Grid.GetTextMatrix(Col, Row) == _T("Normal") ? _T("Reverse") : _T("Normal"));
			return;
		}
		CMSTenKey tkey;
		CString tmpValue, Value;
		tkey.m_strTitle = _T("Entering Value");
		if (tkey.GetValue(Value) == true) {
			long lValue;
			double dValue;
			m_bModify = true;
			for (int iy = Row; iy <= Row2; iy++) {
				for (int ix = Col; ix <= Col2; ix++) {
					tmpValue = Value;
					switch (iy) {
						case 1:case 2://PID Up/Down
						case 3:case 4:
						case 5:case 6:
							dValue = _ttof(tmpValue);
							if (dValue < 0) dValue = 0;
							if (dValue > 9.99) dValue = 9.99;
							break;
						case 7://PowerLimit
							lValue = _ttol(tmpValue);
							if (lValue < 0) lValue = 0;
							if (lValue > 128) lValue = 128;
							break;
						case 9://Negative Limit
							lValue = _ttol(tmpValue);
							if (lValue < 0) lValue = 0;
							if (lValue > 40) lValue = 40;
							break;
						case 10://Positive Limit
							lValue = _ttol(tmpValue);
							if (lValue > 255) lValue = 255;
							if (lValue < 200) lValue = 200;
							break;
						case 11://Origin Offset
							lValue = _ttol(tmpValue);
							if (lValue < 0) lValue = 0;
							if (lValue > 40) lValue = 40;
							break;
						case 12://motor direction
							lValue = _ttol(tmpValue);
							if (lValue < 0) lValue = 0;
							if (lValue > 1) lValue = 1;
							break;
						default:
							dValue = _ttof(tmpValue);
							break;
					}


					switch (iy) {
						case 1:case 2://PID
						case 3:case 4:
						case 5:case 6:
							tmpValue.Format(_T("%0.2f"), dValue);
							break;
						case 7://Power Limit
						case 9:
						case 10:
						case 11:
						case 12:
							tmpValue.Format(_T("%lu"), lValue);
							break;
					}
					m_Grid.SetTextMatrix(ix, iy, tmpValue);
				}
			}
		}
	}
}

void CPageTunningAxis::OnDblClickGrid()
{
	// TODO: Add your control notification handler code here
	long Col, Col2, Row, Row2;
	Col = m_Grid.GetCol();
	Row = m_Grid.GetRow();
	Col2 = m_Grid.GetColSel();
	Row2 = m_Grid.GetRowSel();
	if (Col == Col2 && Row == Row2) {
		if (Row == 12) {
			m_Grid.SetTextMatrix(Col, Row, m_Grid.GetTextMatrix(Col, Row) == _T("Normal") ? _T("Reverse") : _T("Normal"));
			return;
		}
		CMSTenKey tk;
		CString tValue;
		double dValue;
		long lValue;

		tk.m_strTitle = m_Grid.GetTextMatrix(0, Row);
		tValue = m_Grid.GetTextMatrix(Col, Row);
		if (tk.GetValue(tValue) == false) return;

		switch (Row) {
			case 1:case 2://PID Up/Down
			case 3:case 4:
			case 5:case 6:
				dValue = _ttof(tValue);
				if (dValue < 0) dValue = 0;
				if (dValue > 9.99) dValue = 9.99;
				break;
			case 7://PowerLimit
				lValue = _ttol(tValue);
				if (lValue < 0) lValue = 0;
				if (lValue > 128) lValue = 128;
				break;
			case 9://Negative Limit
				lValue = _ttol(tValue);
				if (lValue < 0) lValue = 0;
				if (lValue > 40) lValue = 40;
				break;
			case 10://Positive Limit
				lValue = _ttol(tValue);
				if (lValue > 255) lValue = 255;
				if (lValue < 200) lValue = 200;
				break;
			case 11://Origin Offset
				lValue = _ttol(tValue);
				if (lValue < 0) lValue = 0;
				if (lValue > 40) lValue = 40;
				break;
			case 12://motor direction
				lValue = _ttol(tValue);
				if (lValue < 0) lValue = 0;
				if (lValue > 1) lValue = 1;
				break;
			default:
				dValue = _ttof(tValue);
				break;
		}

		switch (Row) {
			case 1:case 2://PID
			case 3:case 4:
			case 5:case 6:
				tValue.Format(_T("%0.2f"), dValue);
				break;
			case 7://Power Limit
			case 9:
			case 10:
			case 11:
			case 12:
				tValue.Format(_T("%lu"), lValue);
				break;
		}
		
		m_Grid.SetTextMatrix(Col, Row, tValue);
	}
	m_bModify = true;
}


int CPageTunningAxis::GridHookFunction(CMSVirtualGrid *pControl, CMSVirtualGrid::_GRID_MSG Message, int x, int y, LPARAM Para1, LPARAM Para2)
{
	CPageTunningAxis *pParent = (CPageTunningAxis *)pControl->GetParent();
	ASSERT(pParent);
	switch (Message) {
		case CMSVirtualGrid::GM_ENTERCELL:
		case CMSVirtualGrid::GM_LBUTTONDOWN:
		case CMSVirtualGrid::GM_RBUTTONDOWN:
			break;

		case CMSVirtualGrid::GM_RBUTTONUP:
			pParent->OnMouseUpGrid();
			return TRUE;

		case CMSVirtualGrid::GM_KEYDOWN:
			switch (Para1) {
				case 13:
				case 32:
					pParent->OnDblClickGrid();
					return TRUE;
				//case 67:pParent->OnCopyParameter(); break;//COPY
				//case 86:pParent->OnPasteParameter(); break;//COPY
			}
			break;

		case CMSVirtualGrid::GM_LBUTTONDBLCLK:
			pParent->OnDblClickGrid();
			return TRUE;
	}
	return FALSE;
}
