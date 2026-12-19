#pragma once
#ifndef _CBYTHREAD_H
#define _CBYTHREAD_H

#include <process.h>

class CbyThread
{
public:
	enum {RETN_OK, RETN_ERR, RETN_STOPPED};

protected:
	unsigned m_threadID;
	HANDLE m_hThread;
	BOOL m_IsStopped;

public:
	CbyThread(void);
	virtual ~CbyThread(void);

	BOOL Start ();
	BOOL Stop ();
	void Stop_Async();
	DWORD GetThreadID () { return m_threadID; }
	HANDLE GetThreadHandle () { return m_hThread; }
	DWORD GetExitCode () const;
	BOOL IsStopped () { return m_IsStopped; }
	BOOL IsRunning () { return m_hThread != NULL; }

protected:
	virtual unsigned ThreadFunction() {
		return NULL;
	}// = 0;
	static unsigned __stdcall ThreadStarter (void* PtrToInstance);
};

#endif