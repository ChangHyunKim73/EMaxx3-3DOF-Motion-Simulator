#include "StdAfx.h"
#include "CbyThread.h"

CbyThread::CbyThread(void)
{
	m_threadID = -1;
	m_hThread = NULL;
	m_IsStopped = TRUE;
}

CbyThread::~CbyThread(void)
{
	Stop ();
	if (m_hThread != NULL) ::CloseHandle (m_hThread);
}

BOOL CbyThread::Start ()
{
	m_IsStopped = FALSE;
	
	if (IsRunning ()) return TRUE;
	if (m_hThread != NULL) ::CloseHandle (m_hThread);

	m_hThread = (HANDLE)_beginthreadex (NULL,
		0, &ThreadStarter, this, 0, &m_threadID);
	if (m_hThread == 0)
	{
		m_threadID = -1;
		return FALSE;
	}

	return TRUE;
}
BOOL CbyThread::Stop ()
{
	if (!IsRunning ()) return TRUE;

	m_IsStopped = TRUE;
	
	::WaitForSingleObject(m_hThread, 1000);// INFINITE);

	::CloseHandle(m_hThread);
	m_threadID = -1;	
	m_hThread = NULL;

	return TRUE;
}

void CbyThread::Stop_Async()
{
	if (IsRunning ())  m_IsStopped = TRUE;
}

DWORD CbyThread::GetExitCode () const
{
	DWORD dwExitCode;
	BOOL bSuccess = ::GetExitCodeThread (m_hThread, &dwExitCode);

	return dwExitCode;
}

unsigned __stdcall CbyThread::ThreadStarter (void* PtrToInstance)
{
	CbyThread *pInstance = reinterpret_cast<CbyThread*>(PtrToInstance);
	unsigned iRetCode = pInstance->ThreadFunction();
	//::CloseHandle (pInstance->m_hThread);
	pInstance->Stop ();

	_endthreadex(iRetCode);

	return iRetCode;
}