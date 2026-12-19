#pragma once

// CPageTuningGraph dialog
#include "CbyThread.h"

class CPageTuningGraph : public CMSTabPage , public CbyThread
{
	DECLARE_DYNAMIC(CPageTuningGraph)

public:
	enum _GRAPH_LINE_DOF_NO {
		_GRAPH_LINE_DOF1,
		_GRAPH_LINE_DOF2,
		_GRAPH_LINE_DOF3,
		_GRAPH_LINE_DOF4,
		_GRAPH_LINE_DOF5,
		_GRAPH_LINE_DOF6,
		_GRAPH_LINE_DOF7,
	};
	enum _GRAPH_LINE_COLOR {
		_GRAPH_LINE_COLOR_DOF1 = RGB(200,50,50),
		_GRAPH_LINE_COLOR_DOF2 = RGB(200, 200, 50),
		_GRAPH_LINE_COLOR_DOF3 = RGB(200, 100, 50),
		_GRAPH_LINE_COLOR_DOF4 = RGB(50, 50, 200),
		_GRAPH_LINE_COLOR_DOF5 = RGB(200, 50, 200),
		_GRAPH_LINE_COLOR_DOF6 = RGB(50, 200, 50),
		_GRAPH_LINE_COLOR_DOF7 = RGB(200, 50, 100)
	};

	CPageTuningGraph(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPageTuningGraph();

	void UpdateGraphPropertys();

	unsigned ThreadFunction();
	
	bool m_bStartMonitor;
	CMSLabel *m_pLegends[7];
	CMSCheckBox *m_pchkLegends[7];
	bool m_bCheckLegends[7];

	double m_dGraphScale;

	bool m_bMotionPlay;
	bool m_bMotionRunning;
	int	m_MotionStep;
	int m_MotionDataIndex;
	double m_PlaySpeed;

	C2DPushGraph::PushGraphLine* m_pMotionPlayData[7];

	long	m_SamplingTime[4];
	int		m_SamplingIndex;
	
	CArray<long, long> m_TimeStamp;
	unsigned long	m_PlayTimer;
	unsigned long	m_PlayWaitTime;
	long	m_TimeStampBase;
	long	m_TimeStampOffset;

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDC_PAGE_TUNING_GRAPH };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CMSGroupBox m_GroupBox1;
	CMSLabel m_Label1;
	C2DPushGraph m_Graph1;
	CMSButton8 m_btnStart;
	afx_msg void OnBnClickedButtonStart();
	CMSLabel m_Label2;
	CMSLabel m_Label3;
	CMSLabel m_Label4;
	CMSLabel m_Label5;
	CMSLabel m_Label6;
	CMSLabel m_Label7;
	CMSGroupBox m_GroupBox2;
	CMSLabel m_Legend1;
	CMSLabel m_Legend2;
	CMSLabel m_Legend3;
	CMSLabel m_Legend4;
	CMSLabel m_Legend5;
	CMSLabel m_Legend6;

	LRESULT OnTelemetryData(WPARAM wParam, LPARAM lParam);
	CMSCheckBox m_chkLegend1;
	CMSCheckBox m_chkLegend2;
	CMSCheckBox m_chkLegend3;
	CMSCheckBox m_chkLegend4;
	CMSCheckBox m_chkLegend5;
	CMSCheckBox m_chkLegend6;
	afx_msg void OnBnClickedCheckLegend1();
	afx_msg void OnBnClickedCheckLegend2();
	afx_msg void OnBnClickedCheckLegend3();
	afx_msg void OnBnClickedCheckLegend4();
	afx_msg void OnBnClickedCheckLegend5();
	afx_msg void OnBnClickedCheckLegend6();
	CMSButton8 m_btnZoomIn;
	CMSButton8 m_btnZoomOut;
	CMSButton8 m_btnZoomAll;
	afx_msg void OnBnClickedButtonZoomin();
	afx_msg void OnBnClickedButtonZoomout();
	afx_msg void OnBnClickedButtonZoomall();
	CMSButton8 m_btnLoadMotion;
	CMSButton8 m_btnSaveMotion;
	CMSButton8 m_btnMotionPlay;
	CMSButton8 m_btnMotionClear;
	CMSGroupBox m_GroupBox3;
	CMSCheckBox m_chkEnableMotionLog;
	afx_msg void OnBnClickedCheckLog();
	afx_msg void OnBnClickedButtonLoadMotion();
	afx_msg void OnBnClickedButtonClearMotion();
	afx_msg void OnBnClickedButtonMotionPlay();
	afx_msg void OnBnClickedButtonSaveMotion();
	CMSLabel m_lblMotionDataName;
	CMSSliderCtrl m_Slider_PlaySpeed;
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	CMSButton8 m_btnMotionReset;
	afx_msg void OnBnClickedButtonMotionReset();
	CMSLabel m_lblSamplingTime;
	CMSGroupBox m_GroupBox4;
	CMSLabel m_Label10;
	CMSLabel m_Label11;
	CMSLabel m_Label12;
	CMSLabel m_Label13;
	CMSLabel m_Label14;
	CMSLabel m_Label15;
	CMSSliderCtrl m_Slider_Roll;
	CMSSliderCtrl m_Slider_Pitch;
	CMSSliderCtrl m_Slider_Yaw;
	CMSSliderCtrl m_Slider_Surge;
	CMSSliderCtrl m_Slider_Sway;
	CMSSliderCtrl m_Slider_Heave;
	CMSCheckBox m_chkLegend7;
	CMSLabel m_Label40;
	CMSLabel m_Legend7;
	CMSSliderCtrl m_Slider_TractionLoss;
	afx_msg void OnBnClickedCheckLegend7();
};
