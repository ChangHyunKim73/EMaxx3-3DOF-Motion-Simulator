// PageTunningGraph.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "PageTunningGraph.h"
#include "afxdialogex.h"


// CPageTunningGraph 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPageTunningGraph, CMSTabPage)

CPageTunningGraph::CPageTunningGraph(CWnd* pParent /*=NULL*/)
	: CMSTabPage(IDC_PAGE_TUNNING_GRAPH, pParent)
{
	m_bStartMonitor = false;
	m_bMotionPlay = false;
	m_bMotionRunning = false;
	m_MotionStep = 0;
	m_MotionDataIndex = 0;

	for (int Index = 0; Index < 4; Index++) m_SamplingTime[Index] = 0;
	m_SamplingIndex = 0;
}

CPageTunningGraph::~CPageTunningGraph()
{
	gpWndTelemetryLog = NULL;
}

void CPageTunningGraph::DoDataExchange(CDataExchange* pDX)
{
	CMSTabPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GROUPBOX1, m_GroupBox1);
	DDX_Control(pDX, IDC_LABEL1, m_Label1);
	DDX_Control(pDX, IDC_GRAPH1, m_Graph1);
	DDX_Control(pDX, IDC_BUTTON_START, m_btnStart);
	DDX_Control(pDX, IDC_LABEL2, m_Label2);
	DDX_Control(pDX, IDC_LABEL3, m_Label3);
	DDX_Control(pDX, IDC_LABEL4, m_Label4);
	DDX_Control(pDX, IDC_LABEL5, m_Label5);
	DDX_Control(pDX, IDC_LABEL6, m_Label6);
	DDX_Control(pDX, IDC_LABEL7, m_Label7);
	DDX_Control(pDX, IDC_GROUPBOX2, m_GroupBox2);
	DDX_Control(pDX, IDC_LEGEND1, m_Legend1);
	DDX_Control(pDX, IDC_LEGEND2, m_Legend2);
	DDX_Control(pDX, IDC_LEGEND3, m_Legend3);
	DDX_Control(pDX, IDC_LEGEND4, m_Legend4);
	DDX_Control(pDX, IDC_LEGEND5, m_Legend5);
	DDX_Control(pDX, IDC_LEGEND6, m_Legend6);
	DDX_Control(pDX, IDC_CHECK_LEGEND1, m_chkLegend1);
	DDX_Control(pDX, IDC_CHECK_LEGEND2, m_chkLegend2);
	DDX_Control(pDX, IDC_CHECK_LEGEND3, m_chkLegend3);
	DDX_Control(pDX, IDC_CHECK_LEGEND4, m_chkLegend4);
	DDX_Control(pDX, IDC_CHECK_LEGEND5, m_chkLegend5);
	DDX_Control(pDX, IDC_CHECK_LEGEND6, m_chkLegend6);
	DDX_Control(pDX, IDC_BUTTON_ZOOMIN, m_btnZoomIn);
	DDX_Control(pDX, IDC_BUTTON_ZOOMOUT, m_btnZoomOut);
	DDX_Control(pDX, IDC_BUTTON_ZOOMALL, m_btnZoomAll);
	DDX_Control(pDX, IDC_BUTTON_LOAD_MOTION, m_btnLoadMotion);
	DDX_Control(pDX, IDC_BUTTON_SAVE_MOTION, m_btnSaveMotion);
	DDX_Control(pDX, IDC_BUTTON_MOTION_PLAY, m_btnMotionPlay);
	DDX_Control(pDX, IDC_BUTTON_CLEAR_MOTION, m_btnMotionClear);
	DDX_Control(pDX, IDC_groupbox3, m_GroupBox3);
	DDX_Control(pDX, IDC_CHECK_LOG, m_chkEnableMotionLog);
	DDX_Control(pDX, IDC_LABEL_MOTIONDATA_NAME, m_lblMotionDataName);
	DDX_Control(pDX, IDC_SLIDER_PLAYSPEED, m_Slider_PlaySpeed);
	DDX_Control(pDX, IDC_BUTTON_MOTION_RESET, m_btnMotionReset);
	DDX_Control(pDX, IDC_LABEL_SAMPLINGTIME, m_lblSamplingTime);
	DDX_Control(pDX, IDC_GROUPBOX4, m_GroupBox4);
	DDX_Control(pDX, IDC_LABEL10, m_Label10);
	DDX_Control(pDX, IDC_LABEL11, m_Label11);
	DDX_Control(pDX, IDC_LABEL12, m_Label12);
	DDX_Control(pDX, IDC_LABEL13, m_Label13);
	DDX_Control(pDX, IDC_LABEL14, m_Label14);
	DDX_Control(pDX, IDC_LABEL15, m_Label15);
	DDX_Control(pDX, IDC_SLIDER1, m_Slider_Roll);
	DDX_Control(pDX, IDC_SLIDER2, m_Slider_Pitch);
	DDX_Control(pDX, IDC_SLIDER3, m_Slider_Yaw);
	DDX_Control(pDX, IDC_SLIDER4, m_Slider_Surge);
	DDX_Control(pDX, IDC_SLIDER5, m_Slider_Sway);
	DDX_Control(pDX, IDC_SLIDER6, m_Slider_Heave);
	DDX_Control(pDX, IDC_CHECK_LEGEND7, m_chkLegend7);
	DDX_Control(pDX, IDC_LABEL40, m_Label40);
	DDX_Control(pDX, IDC_LEGEND7, m_Legend7);
	DDX_Control(pDX, IDC_SLIDER16, m_Slider_TractionLoss);
}


BEGIN_MESSAGE_MAP(CPageTunningGraph, CMSTabPage)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_START, &CPageTunningGraph::OnBnClickedButtonStart)
	ON_MESSAGE(WM_TELEMETRYDATA, OnTelemetryData)
	ON_BN_CLICKED(IDC_CHECK_LEGEND1, &CPageTunningGraph::OnBnClickedCheckLegend1)
	ON_BN_CLICKED(IDC_CHECK_LEGEND2, &CPageTunningGraph::OnBnClickedCheckLegend2)
	ON_BN_CLICKED(IDC_CHECK_LEGEND3, &CPageTunningGraph::OnBnClickedCheckLegend3)
	ON_BN_CLICKED(IDC_CHECK_LEGEND4, &CPageTunningGraph::OnBnClickedCheckLegend4)
	ON_BN_CLICKED(IDC_CHECK_LEGEND5, &CPageTunningGraph::OnBnClickedCheckLegend5)
	ON_BN_CLICKED(IDC_CHECK_LEGEND6, &CPageTunningGraph::OnBnClickedCheckLegend6)
	ON_BN_CLICKED(IDC_BUTTON_ZOOMIN, &CPageTunningGraph::OnBnClickedButtonZoomin)
	ON_BN_CLICKED(IDC_BUTTON_ZOOMOUT, &CPageTunningGraph::OnBnClickedButtonZoomout)
	ON_BN_CLICKED(IDC_BUTTON_ZOOMALL, &CPageTunningGraph::OnBnClickedButtonZoomall)
	ON_BN_CLICKED(IDC_CHECK_LOG, &CPageTunningGraph::OnBnClickedCheckLog)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_MOTION, &CPageTunningGraph::OnBnClickedButtonLoadMotion)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_MOTION, &CPageTunningGraph::OnBnClickedButtonClearMotion)
	ON_BN_CLICKED(IDC_BUTTON_MOTION_PLAY, &CPageTunningGraph::OnBnClickedButtonMotionPlay)
	ON_BN_CLICKED(IDC_BUTTON_SAVE_MOTION, &CPageTunningGraph::OnBnClickedButtonSaveMotion)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BUTTON_MOTION_RESET, &CPageTunningGraph::OnBnClickedButtonMotionReset)
	ON_BN_CLICKED(IDC_CHECK_LEGEND7, &CPageTunningGraph::OnBnClickedCheckLegend7)
END_MESSAGE_MAP()


// CPageTunningGraph 메시지 처리기입니다.


BOOL CPageTunningGraph::OnInitDialog()
{
	CMSTabPage::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	int Index;
	CRect rect,rect2;

	m_pLegends[0] = &m_Legend1;
	m_pLegends[1] = &m_Legend2;
	m_pLegends[2] = &m_Legend3;
	m_pLegends[3] = &m_Legend4;
	m_pLegends[4] = &m_Legend5;
	m_pLegends[5] = &m_Legend6;
	m_pLegends[6] = &m_Legend7;

	m_pchkLegends[0] = &m_chkLegend1;
	m_pchkLegends[1] = &m_chkLegend2;
	m_pchkLegends[2] = &m_chkLegend3;
	m_pchkLegends[3] = &m_chkLegend4;
	m_pchkLegends[4] = &m_chkLegend5;
	m_pchkLegends[5] = &m_chkLegend6;
	m_pchkLegends[6] = &m_chkLegend7;

	m_GroupBox2.SetFontSize(90);
	m_GroupBox2.SetTitleHeight(20);
	m_GroupBox3.SetFontSize(90);
	m_GroupBox3.SetTitleHeight(20);

	m_Legend1.GetWindowRect(rect);
	ScreenToClient(rect);
	rect.OffsetRect(0, rect.Height() + 2);

	m_chkLegend1.GetWindowRect(rect2);
	ScreenToClient(rect2);
	rect2.OffsetRect(0, 1);

	for (Index = 0; Index < 7; Index++) {
		m_pLegends[Index]->SetTransparent(FALSE);
		if (Index > 0) {
			m_pLegends[Index]->MoveWindow(rect, FALSE);
			rect.OffsetRect(0, rect.Height() + 2);
		}
		m_pchkLegends[Index]->MoveWindow(rect2, FALSE);
		rect2.OffsetRect(0, rect.Height() + 2);
		m_pchkLegends[Index]->SetCheck(true);
		m_bCheckLegends[Index] = true;
	}
	m_Legend1.SetBkColor(_GRAPH_LINE_COLOR_DOF1);
	m_Legend2.SetBkColor(_GRAPH_LINE_COLOR_DOF2);
	m_Legend3.SetBkColor(_GRAPH_LINE_COLOR_DOF3);
	m_Legend4.SetBkColor(_GRAPH_LINE_COLOR_DOF4);
	m_Legend5.SetBkColor(_GRAPH_LINE_COLOR_DOF5);
	m_Legend6.SetBkColor(_GRAPH_LINE_COLOR_DOF6);
	m_Legend7.SetBkColor(_GRAPH_LINE_COLOR_DOF7);

	m_btnLoadMotion.SetIcon(IDI_ICONOPEN);
	m_btnSaveMotion.SetIcon(IDI_ICONSAVE);
	m_btnMotionPlay.SetIcon(IDI_ICONSTART); m_btnMotionPlay.SetIconPosition(CMSButton8::ICONPOS_LEFT);
	m_btnMotionReset.SetIcon(IDI_ICONRESET);
	m_btnStart.SetIcon(IDI_ICONSTART); m_btnStart.SetIconPosition(CMSButton8::ICONPOS_LEFT);
	m_btnZoomIn.SetIcon(IDI_ICON_ZOOMIN);
	m_btnZoomOut.SetIcon(IDI_ICON_ZOOMOUT);
	m_btnZoomAll.SetIcon(IDI_ICON_ZOOMALL);

	m_Slider_PlaySpeed.SetRange(0, 10);
	m_Slider_PlaySpeed.SetPos(5);
	m_PlaySpeed = 1.0;

	m_Slider_Roll.SetRange(0, 255);
	m_Slider_Roll.SetPos(128);
	m_Slider_Pitch.SetRange(0, 255);
	m_Slider_Pitch.SetPos(128);
	m_Slider_Yaw.SetRange(0, 255);
	m_Slider_Yaw.SetPos(128);
	m_Slider_Surge.SetRange(0, 255);
	m_Slider_Surge.SetPos(128);
	m_Slider_Sway.SetRange(0, 255);
	m_Slider_Sway.SetPos(128);
	m_Slider_Heave.SetRange(0, 255);
	m_Slider_Heave.SetPos(128);
	m_Slider_TractionLoss.SetRange(0, 255);
	m_Slider_TractionLoss.SetPos(128);

	m_lblSamplingTime.SetTextColor(RGB(150, 150, 255));
	m_lblSamplingTime.SetFontBold(TRUE);

	m_dGraphScale = 1.0;
	UpdateGraphPropertys();

	m_Graph1.AddLine(_GRAPH_LINE_DOF1, _GRAPH_LINE_COLOR_DOF1);
	m_Graph1.AddLine(_GRAPH_LINE_DOF2, _GRAPH_LINE_COLOR_DOF2);
	m_Graph1.AddLine(_GRAPH_LINE_DOF3, _GRAPH_LINE_COLOR_DOF3);
	m_Graph1.AddLine(_GRAPH_LINE_DOF4, _GRAPH_LINE_COLOR_DOF4);
	m_Graph1.AddLine(_GRAPH_LINE_DOF5, _GRAPH_LINE_COLOR_DOF5);
	m_Graph1.AddLine(_GRAPH_LINE_DOF6, _GRAPH_LINE_COLOR_DOF6);
	m_Graph1.AddLine(_GRAPH_LINE_DOF7, _GRAPH_LINE_COLOR_DOF7); 
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CPageTunningGraph::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 0) {
		LPARAM lParam = (int)(sin((rand() % 360) * _PI / 180.0) * 100 + 128);
		lParam |= ((int)(cos((rand() % 360) * _PI / 180.0) * 50 + 128)) << 8;
		lParam |= ((int)((rand() % 50) + 103)) << 16;
		OnTelemetryData(0, lParam);
	}
	else {//motion play
		switch (m_MotionStep) {
			case 0:
				m_pMotionPlayData[0] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF1);
				m_pMotionPlayData[1] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF2);
				m_pMotionPlayData[2] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF3);
				m_pMotionPlayData[3] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF4);
				m_pMotionPlayData[4] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF5);
				m_pMotionPlayData[5] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF6);
				m_pMotionPlayData[6] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF7);

				m_MotionDataIndex = 0;

				m_TimeStampOffset = clock() - m_TimeStamp[0];

				m_MotionStep++;
				break;
			case 1:
				// 절대시각으로 시간을 체크하므로 누적되어 모션동기가 게임과 맞지 않을 가능성이 없다.
				// 단, 재생배속을 1로 밖에 할 수 없다.
				if (m_PlaySpeed == 1.0) {
					if (m_MotionDataIndex > 0) {
						if (clock() < (m_TimeStamp[m_MotionDataIndex] + m_TimeStampOffset)) goto extTimer;
					}
				}
				else {
					// 매 샘플링시간을 비교하므로 재생배속비율에 따라 누적오차가 발생된다.
					if (m_MotionDataIndex > 0) {
						if (_GetTimer(m_PlayTimer) < m_PlayWaitTime) goto extTimer;
					}
				}
				_TimerReset(m_PlayTimer);
				if (m_MotionDataIndex < m_TimeStamp.GetSize() - 1) {
					m_PlayWaitTime = (long)((double)(m_TimeStamp[m_MotionDataIndex + 1] - m_TimeStamp[m_MotionDataIndex]) * m_PlaySpeed);
					//TRACE(_T("%d - %lu , %lu\n"), m_MotionDataIndex, m_TimeStamp[m_MotionDataIndex + 1], m_TimeStamp[m_MotionDataIndex]);
					//ASSERT(m_PlayWaitTime > 10);
					m_lblSamplingTime.SetText(_T("%lu msec"), m_PlayWaitTime);
				}
				if (m_MotionDataIndex < m_TimeStamp.GetSize()) {
					switch (gMotion->m_MotionBaseName) {
						case CMotionBase::_MOTIONBASE_VMAXX3:
						case CMotionBase::_MOTIONBASE_EMAXX3:
						case CMotionBase::_MOTIONBASE_EMAXX3_2:
							((CArduinoMotionBase *)gMotion)->SetMotionPosition(
								(double)m_pMotionPlayData[0]->aMagnitudes[m_MotionDataIndex], 
								(double)m_pMotionPlayData[1]->aMagnitudes[m_MotionDataIndex],
								(double)m_pMotionPlayData[5]->aMagnitudes[m_MotionDataIndex],0
							);
							break;
					}
					m_Slider_Roll.SetPos(m_pMotionPlayData[0]->aMagnitudes[m_MotionDataIndex]);
					m_Slider_Pitch.SetPos(m_pMotionPlayData[1]->aMagnitudes[m_MotionDataIndex]);
					m_Slider_Yaw.SetPos(m_pMotionPlayData[2]->aMagnitudes[m_MotionDataIndex]);
					m_Slider_Surge.SetPos(m_pMotionPlayData[3]->aMagnitudes[m_MotionDataIndex]);
					m_Slider_Sway.SetPos(m_pMotionPlayData[4]->aMagnitudes[m_MotionDataIndex]);
					m_Slider_Heave.SetPos(m_pMotionPlayData[5]->aMagnitudes[m_MotionDataIndex]);
					m_Slider_TractionLoss.SetPos(m_pMotionPlayData[6]->aMagnitudes[m_MotionDataIndex]);

					int MaxGridX = m_Graph1.GetMaxGridX();
					if (MaxGridX <= m_TimeStamp.GetSize()) {
						if (MaxGridX / 2 > m_MotionDataIndex) {
							m_Graph1.SetGuideLinePosition(m_MotionDataIndex);
							m_Graph1.RedrawGraph();
						}
						else if ((m_TimeStamp.GetSize() - (MaxGridX / 2)) < m_MotionDataIndex) {
							m_Graph1.SetGuideLinePosition(m_MotionDataIndex - (m_TimeStamp.GetSize() - MaxGridX));
							m_Graph1.RedrawGraph();
						}
						else {
							m_Graph1.SetGuideLinePosition(MaxGridX / 2 + 3);
							m_Graph1.SetScrollPos(m_MotionDataIndex - m_Graph1.GetMaxGridX() / 2);
						}
					}
					//m_Graph1.SetGuideLinePosition(m_MotionDataIndex);
					//m_Graph1.SetScrollPos(m_MotionDataIndex);
					m_MotionDataIndex++;
				}
				else {
					//KillTimer(1);
					//OnBnClickedButtonMotionPlay();
					OnBnClickedButtonMotionReset();
				}
				break;
		}
	}
extTimer:;
	CMSTabPage::OnTimer(nIDEvent);
}


void CPageTunningGraph::OnBnClickedButtonStart()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bStartMonitor = !m_bStartMonitor;

	if (m_bStartMonitor == true) {
		OnBnClickedButtonClearMotion();
		for (int Index = 0; Index < 4; Index++) m_SamplingTime[Index] = 0;
		m_SamplingIndex = 0;
		_TimerReset(m_TimeStampBase);//m_TimeStampBase = clock();
		m_SamplingTime[0] = 0;

		m_btnStart.SetIcon(IDI_ICONSTOP);
		gpWndTelemetryLog = this;
		m_btnStart.SetWindowText(_T("Stop Monitoring"));
		m_GroupBox3.SetEnableGroupBox(false);

		m_Graph1.ShowGuideLine(false);
		m_Graph1.SetGuideLinePosition(0);
		//SetTimer(0, 1, NULL);
	}
	else {
		if (gGame->m_bGameStart == false) {
			m_btnStart.SetIcon(IDI_ICONSTART);
			gpWndTelemetryLog = NULL;
			m_btnStart.SetWindowText(_T("Start Monitoring"));
			m_GroupBox3.SetEnableGroupBox(true);
			//KillTimer(0);
		}
		else {
			gMsgBox.MsgBox(_T("Error"), _T("Please stop the game before."));
		}
	}
}

LRESULT CPageTunningGraph::OnTelemetryData(WPARAM wParam, LPARAM lParam)
{
	int Index;
	m_TimeStamp.Add((m_SamplingTime[m_SamplingIndex++] = _GetTimer(m_TimeStampBase)));	// (clock() - m_TimeStampBase)));

	m_SamplingIndex %= 4;
	if (m_SamplingIndex == 0) {
		long sumtime = 0;
		for (Index = 0; Index < 3; Index++) {
			sumtime += abs(m_SamplingTime[Index + 1] - m_SamplingTime[Index]);
		}
		sumtime /= 3;
		m_lblSamplingTime.SetText(_T("%d msec"), (int)sumtime);
	}

	double *DOF = (double *)lParam;
	for (Index = 0; Index < 7; Index++) DOF[Index] += 128;

	if (m_bCheckLegends[0]) m_Graph1.Push((int)DOF[0], _GRAPH_LINE_DOF1);//roll
	if (m_bCheckLegends[1]) m_Graph1.Push((int)DOF[1], _GRAPH_LINE_DOF2);//pitch
	if (m_bCheckLegends[2]) m_Graph1.Push((int)DOF[2], _GRAPH_LINE_DOF3);//yaw
	if (m_bCheckLegends[3]) m_Graph1.Push((int)DOF[4], _GRAPH_LINE_DOF4);//sway
	if (m_bCheckLegends[4]) m_Graph1.Push((int)DOF[3], _GRAPH_LINE_DOF5);//surge
	if (m_bCheckLegends[5]) m_Graph1.Push((int)DOF[5], _GRAPH_LINE_DOF6);//heave
	if (m_bCheckLegends[6]) m_Graph1.Push((int)DOF[6], _GRAPH_LINE_DOF7);//tractionloss

	m_Slider_Roll.SetPos((int)DOF[0]);
	m_Slider_Pitch.SetPos((int)DOF[1]);
	m_Slider_Yaw.SetPos((int)DOF[2]);
	m_Slider_Sway.SetPos((int)DOF[3]);
	m_Slider_Surge.SetPos((int)DOF[4]);
	m_Slider_Heave.SetPos((int)DOF[5]);
	m_Slider_TractionLoss.SetPos((int)DOF[6]);

	m_Graph1.Update();
	return NULL;
}

void CPageTunningGraph::OnBnClickedCheckLegend1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bCheckLegends[0] = m_chkLegend1.GetCheck();
}


void CPageTunningGraph::OnBnClickedCheckLegend2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bCheckLegends[1] = m_chkLegend2.GetCheck();
}


void CPageTunningGraph::OnBnClickedCheckLegend3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bCheckLegends[2] = m_chkLegend3.GetCheck();
}


void CPageTunningGraph::OnBnClickedCheckLegend4()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bCheckLegends[3] = m_chkLegend4.GetCheck();
}


void CPageTunningGraph::OnBnClickedCheckLegend5()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bCheckLegends[4] = m_chkLegend5.GetCheck();
}


void CPageTunningGraph::OnBnClickedCheckLegend6()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bCheckLegends[5] = m_chkLegend6.GetCheck();
}


void CPageTunningGraph::OnBnClickedCheckLegend7()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bCheckLegends[6] = m_chkLegend7.GetCheck();
}

void CPageTunningGraph::OnBnClickedButtonZoomin()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_dGraphScale >= 1) {
		if (m_dGraphScale < 1.999) m_dGraphScale += 0.2;
	}
	else
		m_dGraphScale += 0.1;
	UpdateGraphPropertys();
}


void CPageTunningGraph::OnBnClickedButtonZoomout()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_dGraphScale > 1)  m_dGraphScale -= 0.2;
	else {
		if (m_dGraphScale > 0.599) m_dGraphScale -= 0.1;
	}
	UpdateGraphPropertys();
}


void CPageTunningGraph::OnBnClickedButtonZoomall()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_dGraphScale = 1.0;
	UpdateGraphPropertys();
}

void CPageTunningGraph::UpdateGraphPropertys()
{
	double Max, Min, Scale;
	CString tmpstr;
	Scale = 128 / m_dGraphScale;
	Max = 128 + Scale + 0.0001;
	Min = 128 - Scale - 0.0001;

	m_Graph1.ShowGrid(false);
	m_Graph1.SetBGColor(RGB(0, 0, 0));
	tmpstr.Format(_T("%d"), (int)Max);
	m_Graph1.SetLabelForMax(tmpstr);
	m_Graph1.SetMaxPeek((int)Max);
	tmpstr.Format(_T("%d"), (int)Min);
	m_Graph1.SetLabelForMin(tmpstr);
	m_Graph1.SetMinPeek((int)Min);
	m_Graph1.SetInterval((int)(2.0 * m_dGraphScale));
	m_Graph1.SetGridColor(RGB(50, 50, 50));
	m_Graph1.SetGridSize((int)(16 * m_dGraphScale));
	m_Graph1.ShowGrid(true);
	m_Graph1.Update();
}

void CPageTunningGraph::OnBnClickedCheckLog()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_Graph1.SetDataLog(m_chkEnableMotionLog.GetCheck());
}

void CPageTunningGraph::OnBnClickedButtonLoadMotion()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	// load motion data
	CFileDialog dlg(TRUE, _T("mld"), NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Motion Log Data (*.mld)||"), NULL);
	CString sPath = gINI.m_strPath + _T("\\MotionLogData");
	dlg.m_ofn.lpstrInitialDir = sPath;

	if (dlg.DoModal() == IDOK) {
		CWaitCursor cur;
		m_lblMotionDataName.SetText(dlg.GetFileName());
		
		CINIManager fMotion;
		if (fMotion.Open(dlg.GetPathName()) == true) {
			C2DPushGraph::PushGraphLine *pData[7];
			CString sSection;
			int Index;
			m_chkEnableMotionLog.SetCheck(1);
			m_Graph1.SetDataLog(true);
			pData[0] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF1);
			pData[1] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF2);
			pData[2] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF3);
			pData[3] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF4);
			pData[4] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF5);
			pData[5] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF6);
			pData[6] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF7);
			OnBnClickedButtonClearMotion();//clear motion data
			while (!fMotion.EOF_Data()) {
				sSection = fMotion.GetSection();
				if (sSection == _T("DATA")) {
					m_TimeStamp.Add(fMotion.GetData_long());
					for(Index = 0;Index < 7;Index++)
						pData[Index]->aMagnitudes.Add(fMotion.GetData_int());
				}
			}		
			m_Graph1.ShowGuideLine(false);
			m_Graph1.SetGuideLinePosition(0);
			m_Graph1.UpdateScrollBar();
			m_Graph1.Update();
			OnBnClickedButtonMotionReset();
		}
		fMotion.Close();
	}
}


void CPageTunningGraph::OnBnClickedButtonClearMotion()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	// clear motion data
	m_Graph1.DeleteGraphData(_GRAPH_LINE_DOF1);
	m_Graph1.DeleteGraphData(_GRAPH_LINE_DOF2);
	m_Graph1.DeleteGraphData(_GRAPH_LINE_DOF3);
	m_Graph1.DeleteGraphData(_GRAPH_LINE_DOF4);
	m_Graph1.DeleteGraphData(_GRAPH_LINE_DOF5);
	m_Graph1.DeleteGraphData(_GRAPH_LINE_DOF6);
	m_Graph1.DeleteGraphData(_GRAPH_LINE_DOF7);

	m_TimeStamp.RemoveAll();

	m_Graph1.UpdateScrollBar();
	m_Graph1.Update();
}


void CPageTunningGraph::OnBnClickedButtonMotionPlay()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	// motion play
	if (m_bMotionPlay == false) {
		if (gGame->m_bGameStart == true) {
			gMsgBox.MsgBox(_T("Play"), _T("Game running now. please stop the game before"));
			return;
		}
		m_btnMotionPlay.SetIcon(IDI_ICONSTOP);
		m_btnMotionPlay.SetWindowText(_T("Stop"));

		m_MotionDataIndex = m_Graph1.GetScrollPos() + m_Graph1.GetGuideLinePosition() - 1;

		m_Graph1.ShowGuideLine(true);
		m_chkEnableMotionLog.EnableWindow(FALSE);
		m_btnLoadMotion.EnableWindow(FALSE);
		m_btnSaveMotion.EnableWindow(FALSE);
		m_btnMotionReset.EnableWindow(FALSE);
		m_btnMotionClear.EnableWindow(FALSE);
		m_Graph1.SetScrollBarEnable(false);
		//SetTimer(1, 1, NULL);
		gMotion->MoveIdle();
		gMotion->WaitResponse();
		Sleep(3000);
		Start();
	}
	else {
		m_btnMotionPlay.SetIcon(IDI_ICONSTART);
		m_btnMotionPlay.SetWindowText(_T("Play"));
		m_chkEnableMotionLog.EnableWindow(TRUE);
		m_btnLoadMotion.EnableWindow(TRUE);
		m_btnSaveMotion.EnableWindow(TRUE);
		m_btnMotionReset.EnableWindow(TRUE);
		m_btnMotionClear.EnableWindow(TRUE);
		m_Graph1.SetScrollBarEnable(true);
		//KillTimer(1);
		Stop();
		long timer;
		_TimerReset(timer);
		while (IsStopped() == FALSE && _GetTimer(timer) > 2000) Sleep(100);
		gMotion->MoveHome();
		gMotion->WaitResponse();
	}
	m_bMotionPlay = !m_bMotionPlay;
}


void CPageTunningGraph::OnBnClickedButtonSaveMotion()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	// save motion data
	CFileDialog dlg(FALSE, _T("mld"), NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Motion Log Data (*.mld)||"), NULL);
	CString sPath = gINI.m_strPath + _T("\\MotionLogData");
	dlg.m_ofn.lpstrInitialDir = sPath;

	if (dlg.DoModal() == IDOK) {
		m_lblMotionDataName.SetText(dlg.GetFileName());
		CINIManager fMotion;
		if (fMotion.Open(dlg.GetPathName(), true) == true) {
			C2DPushGraph::PushGraphLine *pData[7];
			CString sSection, sBuff, sBuff2;
			int Index, nMaxSize = 0, nSize[7], idof;
			pData[0] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF1);
			pData[1] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF2);
			pData[2] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF3);
			pData[3] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF4);
			pData[4] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF5);
			pData[5] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF6);
			pData[6] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF7);

			for (Index = 0; Index < 7; Index++) {
				nSize[Index] = pData[Index]->aMagnitudes.GetSize();
				if (nMaxSize < nSize[Index]) nMaxSize = nSize[Index];
			}
			if (nMaxSize > m_TimeStamp.GetSize()) nMaxSize = m_TimeStamp.GetSize();

			fMotion.WriteData(_T("//"));
			fMotion.WriteData(_T("// Motion Log Data"));
			fMotion.WriteData(_T("// MAEUL SOFT Inc."));
			fMotion.WriteData(_T("//"));
			fMotion.WriteData(_T("VER:1.0"));
			fMotion.WriteData(_T("DATA_LENGTH:%d"), nMaxSize);

			for (Index = 0; Index < nMaxSize; Index++) {
				sBuff.Format(_T("DATA:%lu,"),m_TimeStamp[Index]);
				for (idof = 0; idof < 7; idof++) {
					if (nMaxSize <= nSize[idof]) sBuff2.Format(_T("%d,"), pData[idof]->aMagnitudes[Index]);
					else sBuff2 = _T("0,");
					sBuff += sBuff2;
				}
				fMotion.WriteData(sBuff);
			}
		}
		fMotion.Close();
	}
}


void CPageTunningGraph::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (pScrollBar->m_hWnd == m_Slider_PlaySpeed.m_hWnd) {
		int nPos = m_Slider_PlaySpeed.GetPos() - 5;
		m_PlaySpeed = (double)nPos * 0.2;
		if (nPos < 0) m_PlaySpeed = -1.0 / (m_PlaySpeed - 1.0);
		else m_PlaySpeed += 1.0;
	}
	CMSTabPage::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CPageTunningGraph::OnBnClickedButtonMotionReset()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_MotionStep = 0;
	m_MotionDataIndex = 0;
	m_Graph1.SetScrollPos(1);
	m_Graph1.SetGuideLinePosition(0);
	m_Graph1.ShowGuideLine(false);
	gMotion->MoveHome();
	gMotion->WaitResponse();
}

unsigned CPageTunningGraph::ThreadFunction()
{
	m_bMotionRunning = true;
	while (!IsStopped()) {
		Sleep(1);
		switch (m_MotionStep) {
			case 0:
				m_pMotionPlayData[0] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF1);
				m_pMotionPlayData[1] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF2);
				m_pMotionPlayData[2] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF3);
				m_pMotionPlayData[3] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF4);
				m_pMotionPlayData[4] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF5);
				m_pMotionPlayData[5] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF6);
				m_pMotionPlayData[6] = m_Graph1.GetGraphDataPointer(_GRAPH_LINE_DOF7);

				m_MotionDataIndex = 0;

				m_TimeStampOffset = clock() - m_TimeStamp[0];

				m_MotionStep++;
				break;
			case 1:
				// 절대시각으로 시간을 체크하므로 누적되어 모션동기가 게임과 맞지 않을 가능성이 없다.
				// 단, 재생배속을 1로 밖에 할 수 없다.
				/*if (m_PlaySpeed == 1.0) {
					if (m_MotionDataIndex > 0) {
						if (clock() < (m_TimeStamp[m_MotionDataIndex] + m_TimeStampOffset)) continue;
					}
				}
				else {
					// 매 샘플링시간을 비교하므로 재생배속비율에 따라 누적오차가 발생된다.
					if (m_MotionDataIndex > 0) {
						if (_GetTimer(m_PlayTimer) < m_PlayWaitTime) continue;
					}
				}*/

				// 매 샘플링시간을 비교하므로 재생배속비율에 따라 누적오차가 발생된다.
				if (m_MotionDataIndex > 0) {
					if (_GetTimer(m_PlayTimer) < m_PlayWaitTime) continue;
				}
				_TimerReset(m_PlayTimer);
				if (m_MotionDataIndex < m_TimeStamp.GetSize() - 1) {
					m_PlayWaitTime = (long)((double)(m_TimeStamp[m_MotionDataIndex + 1] - m_TimeStamp[m_MotionDataIndex]) * m_PlaySpeed);
					//TRACE(_T("%d - %lu , %lu\n"), m_MotionDataIndex, m_TimeStamp[m_MotionDataIndex + 1], m_TimeStamp[m_MotionDataIndex]);
					//ASSERT(m_PlayWaitTime > 10);
					m_lblSamplingTime.SetText(_T("%lu msec"), m_PlayWaitTime);
				}
				if (m_MotionDataIndex < m_TimeStamp.GetSize()) {
					switch (gMotion->m_MotionBaseName) {
					case CMotionBase::_MOTIONBASE_VMAXX3:
					case CMotionBase::_MOTIONBASE_EMAXX3:
					case CMotionBase::_MOTIONBASE_EMAXX3_2:
						((CArduinoMotionBase *)gMotion)->SetMotionPosition(
							(double)m_pMotionPlayData[0]->aMagnitudes[m_MotionDataIndex],
							(double)m_pMotionPlayData[1]->aMagnitudes[m_MotionDataIndex],
							(double)m_pMotionPlayData[5]->aMagnitudes[m_MotionDataIndex],0
						);
						break;
					}
					m_Slider_Roll.SetPos(m_pMotionPlayData[0]->aMagnitudes[m_MotionDataIndex]);
					m_Slider_Pitch.SetPos(m_pMotionPlayData[1]->aMagnitudes[m_MotionDataIndex]);
					m_Slider_Yaw.SetPos(m_pMotionPlayData[2]->aMagnitudes[m_MotionDataIndex]);
					m_Slider_Surge.SetPos(m_pMotionPlayData[3]->aMagnitudes[m_MotionDataIndex]);
					m_Slider_Sway.SetPos(m_pMotionPlayData[4]->aMagnitudes[m_MotionDataIndex]);
					m_Slider_Heave.SetPos(m_pMotionPlayData[5]->aMagnitudes[m_MotionDataIndex]);
					m_Slider_TractionLoss.SetPos(m_pMotionPlayData[6]->aMagnitudes[m_MotionDataIndex]);

					int MaxGridX = m_Graph1.GetMaxGridX();
					if (MaxGridX <= m_TimeStamp.GetSize()) {
						if (MaxGridX / 2 > m_MotionDataIndex) {
							m_Graph1.SetGuideLinePosition(m_MotionDataIndex);
							m_Graph1.RedrawGraph();
						}
						else if ((m_TimeStamp.GetSize() - (MaxGridX / 2)) < m_MotionDataIndex) {
							m_Graph1.SetGuideLinePosition(m_MotionDataIndex - (m_TimeStamp.GetSize() - MaxGridX));
							m_Graph1.RedrawGraph();
						}
						else {
							m_Graph1.SetGuideLinePosition(MaxGridX / 2 + 3);
							m_Graph1.SetScrollPos(m_MotionDataIndex - m_Graph1.GetMaxGridX() / 2);
						}
					}
					//m_Graph1.SetGuideLinePosition(m_MotionDataIndex);
					//m_Graph1.SetScrollPos(m_MotionDataIndex);
					m_MotionDataIndex++;
				}
				else {
					//Stop();
					//OnBnClickedButtonMotionPlay();
					m_MotionStep = 0;
					m_MotionDataIndex = 0;
					m_Graph1.SetScrollPos(1);
					m_Graph1.SetGuideLinePosition(0);

					m_MotionDataIndex = m_Graph1.GetScrollPos() + m_Graph1.GetGuideLinePosition() - 1;
					m_Graph1.ShowGuideLine(true);
				}
				break;
			default:
				//TRACE(_T("De\n"));
				m_MotionStep = 1;
				break;
		}
	}
	m_bMotionRunning = false;
	return TRUE;
}
