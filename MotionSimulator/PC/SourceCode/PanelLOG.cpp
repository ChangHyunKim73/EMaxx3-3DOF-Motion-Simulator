// PanelLOG.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "PanelLOG.h"
#include "afxdialogex.h"


// CPanelLOG 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPanelLOG, CMSPanel)

CPanelLOG::CPanelLOG(CWnd* pParent /*=NULL*/)
	: CMSPanel(IDC_PANEL_LOG, pParent)
{

}

CPanelLOG::~CPanelLOG()
{
}

void CPanelLOG::DoDataExchange(CDataExchange* pDX)
{
	CMSPanel::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GROUPBOX1, m_GroupBox1);
	DDX_Control(pDX, IDC_LABEL1, m_Label1);
	DDX_Control(pDX, IDC_LABEL2, m_Label2);
}


BEGIN_MESSAGE_MAP(CPanelLOG, CMSPanel)
END_MESSAGE_MAP()


// CPanelLOG 메시지 처리기입니다.


BOOL CPanelLOG::OnInitDialog()
{
	CMSPanel::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CPanelLOG::PostNcDestroy()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	delete this;
	CMSPanel::PostNcDestroy();
}
