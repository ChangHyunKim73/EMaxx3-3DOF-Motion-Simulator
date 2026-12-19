// PanelLOG.cpp : implementation file
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "PanelLOG.h"
#include "afxdialogex.h"


// CPanelLOG dialog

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


// CPanelLOG message handlers


BOOL CPanelLOG::OnInitDialog()
{
	CMSPanel::OnInitDialog();

	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CPanelLOG::PostNcDestroy()
{
	// TODO: Add your specialized code here and/or call the base class
	delete this;
	CMSPanel::PostNcDestroy();
}
