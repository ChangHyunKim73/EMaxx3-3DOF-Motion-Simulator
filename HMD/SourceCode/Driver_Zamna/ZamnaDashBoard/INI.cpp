// INI.cpp: implementation of the CINI class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "INI.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CINI::CINI()
{
	WCHAR tPath[512];
	GetCurrentDirectory(512,tPath);
	m_strPath = tPath;
	m_strLanguage = _T("english");

	m_bRecoverINIMode = false;
	m_Version = 1.0;

	m_strHardwareManagerPassword = _T("SUPER1234");
	m_strMasterPassword = _T("MASTER");
	m_strEngineerPassword = _T("ENG");
	m_nCurrentPasswordLevel = 0;
}

CINI::~CINI()
{
}

bool CINI::Load()
{
	CString sSection,tmpbuf;
	CString filename = m_strPath + _T("\\default.ini");

	//if(Open(m_strPath + _T("\\default.ini"))){
	if (Open(filename)) {//2019/06
		while(!EOF_Data()){
			sSection = GetSection();
			if(sSection == _T("PRODUCT_INFO")){
				m_Operator		= GetData_String();
				m_DeviceName	= GetData_String();
				//gDevice.Load(m_DeviceName);
			}else if(sSection == _T("PASSWORD")){
				m_strMasterPassword = GetData_String();
				m_strEngineerPassword = GetData_String();
				m_strMasterPassword.MakeUpper();
				m_strEngineerPassword.MakeUpper();
			}else if (sSection == _T("SCRIPT")) {
				//gScript[0].SetScriptFile(GetData_String());
				//gScript[1].SetScriptFile(GetData_String());
				//gScript[2].SetScriptFile(GetData_String());
				//gScript[3].SetScriptFile(GetData_String());
			}else if(sSection == _T("VER")) m_Version = GetData_double();
		}
		Close();
	}else{
		Close();
		return false;
	}
	
	if (m_bRecoverINIMode == false && IsINIDataBroken()) {
		AfxMessageBox(_T("INI data error!!! recover backup INI data"));
		CopyFile(filename + _T(".bak"), filename, FALSE);
		m_bRecoverINIMode = true;
		Load();
	}

	m_bRecoverINIMode = false;

	return true;
}

bool CINI::IsINIDataBroken()
{
	//if (m_Dispenser.IDLEPosition.X == 0 && m_Dispenser.IDLEPosition.Y == 0 && m_Dispenser.IDLEPosition.Z == 0 &&
		//m_Dispenser.PurgePosition.X == 0 && m_Dispenser.PurgePosition.Y == 0 && m_Dispenser.PurgePosition.Z == 0 &&
		//m_Dispenser.NeedleCleaningPosition.X == 0 && m_Dispenser.NeedleCleaningPosition.Y == 0 && m_Dispenser.NeedleCleaningPosition.Z == 0) return true;
	return false;
}

void CINI::Save()
{
	CString sSection,tmpbuf,tmpbuf2;	
	CString filename = m_strPath + _T("\\default.ini");

	if (IsINIDataBroken()) {
		AfxMessageBox(_T("INI data error!!! can not save data."));
		return;
	}

	CopyFile(filename, filename + _T(".bak"), FALSE);

	//if(Open(m_strPath + _T("\\default.ini"),true)){
	if (Open(filename, true)) {//2019/06
		WriteData(_T("//"));
		WriteData(_T("// Zamna HMD MAEULSOFT Inc."));
		WriteData(_T("// INI DATA"));
		WriteData(_T("//"));
		WriteData(_T("VER:%0.1f"),_INI_VERSION);
		WriteData(_T("LANGUAGE:%s"),m_strLanguage);

		WriteData(_T("PASSWORD:%s,%s"),m_strMasterPassword,m_strEngineerPassword);
	}
	Close();
}

bool CINI::LoadHardwareInfo()
{
	
	return true;
}

void CINI::SaveHardwareInfo()
{
	
}

int CINI::GetUserLevel()
{
	/*
	CMSKeyboard kb;
	CString strPassword;
	int pLevel = m_nCurrentPasswordLevel;
	kb.m_strTitle = _T("Input Password...");
	kb.m_bPasswordMode = true;
	if(kb.GetValue(strPassword)){
		strPassword.MakeUpper();
		if(strPassword == m_strHardwareManagerPassword){
			strPassword = gLang.GetString(1039);//"Hardware Manager";
			m_nCurrentPasswordLevel = 3;
		}else if(strPassword == m_strMasterPassword){
			strPassword = gLang.GetString(1040);//"Master";
			m_nCurrentPasswordLevel = 2;
		}else if(strPassword == m_strEngineerPassword){
			strPassword = gLang.GetString(1041);//"Engineer";
			m_nCurrentPasswordLevel = 1;
		}
		else if(strPassword == _T("")){
			strPassword = gLang.GetString(1042);//"Operator";
			m_nCurrentPasswordLevel = 0;
		}else{
			gMsgBox.MsgBox(_T("User Level"),gLang.GetString(1127));//"Password not matched");
			return -1;
		}
		//gMsgBox.MsgBox("User Level"),strPassword + " Level changed");
		((CDisCraftDlg *)AfxGetApp()->m_pMainWnd)->m_lblLevel.SetText(gLang.GetString(1045)+ " : " + strPassword);
	}else
		return -1;

	CString tmpstr,strPrevLevel,strNewLevel;
	switch(pLevel){
		case 0:strPrevLevel = _T("Operator");break;
		case 1:strPrevLevel = _T("Engineer");break;
		case 2:strPrevLevel = _T("Master");break;
		case 3:strPrevLevel = _T("Supervisor");break;
		default:strPrevLevel = _T("Unknow Level");break;
	}
	switch(m_nCurrentPasswordLevel){
		case 0:strNewLevel = _T("Operator");break;
		case 1:strNewLevel = _T("Engineer");break;
		case 2:strNewLevel = _T("Master");break;
		case 3:strNewLevel = _T("Supervisor");break;
		default:strNewLevel = _T("Unknow Level");break;
	}
	tmpstr.Format(_T("Change User Level [%s] to [%s]"),strPrevLevel,strNewLevel);
	gHistory.AddSystemEventLog(CMSHistory::EVENT_OPERATION,tmpstr);

	return m_nCurrentPasswordLevel;
	*/
	return 0;
}

void CINI::SetUserLevel(int Level)
{
	/*
	CString strPassword;
	switch(Level){
		case 3:
			strPassword = gLang.GetString(1039);//"Hardware Manager";
			break;
		case 2:
			strPassword = gLang.GetString(1040);//"Master";
			break;
		case 1:
			strPassword = gLang.GetString(1041);//"Engineer";
			break;
		case 0:
			strPassword = gLang.GetString(1042);//"Operator";
		default:
			return;
	}
	int pLevel = m_nCurrentPasswordLevel;
	m_nCurrentPasswordLevel = Level;
	//gMsgBox.MsgBox("User Level"),strPassword + " Level changed");
	((CDisCraftDlg *)AfxGetApp()->m_pMainWnd)->m_lblLevel.SetText(gLang.GetString(1045)+ " : " + strPassword);

	CString tmpstr,strPrevLevel,strNewLevel;
	switch(pLevel){
		case 0:strPrevLevel = _T("Operator");break;
		case 1:strPrevLevel = _T("Engineer");break;
		case 2:strPrevLevel = _T("Master");break;
		case 3:strPrevLevel = _T("Supervisor");break;
		default:strPrevLevel = _T("Unknow Level");break;
	}
	switch(m_nCurrentPasswordLevel){
		case 0:strNewLevel = _T("Operator");break;
		case 1:strNewLevel = _T("Engineer");break;
		case 2:strNewLevel = _T("Master");break;
		case 3:strNewLevel = _T("Supervisor");break;
		default:strNewLevel = _T("Unknow Level");break;
	}
	tmpstr.Format(_T("Change User Level [%s] to [%s]"),strPrevLevel,strNewLevel);
	gHistory.AddSystemEventLog(CMSHistory::EVENT_OPERATION,tmpstr);
	*/
}

