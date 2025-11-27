#include "stdafx.h"
#include "MyPort.h"
#include <windows.h>

CMyPort::CMyPort(): hComm(INVALID_HANDLE_VALUE) {}



CMyPort::~CMyPort()
{
	ClosePort();
}

BOOL CMyPort::OpenPort(CString portName, DWORD baudRate)
{
	ClosePort();
	CString fullPortName = _T("\\\\.\\") + portName;
	hComm = CreateFile(fullPortName, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
	if (hComm == INVALID_HANDLE_VALUE) return FALSE;

	DCB dcb = { 0 };
	dcb.DCBlength = sizeof(DCB);
	if (!GetCommState(hComm, &dcb)) return FALSE;

	dcb.BaudRate = baudRate;
	dcb.ByteSize = 8;
	dcb.StopBits = ONESTOPBIT;
	dcb.Parity = NOPARITY;
	SetCommState(hComm, &dcb);

	COMMTIMEOUTS timeouts = { 0 };
	timeouts.ReadIntervalTimeout = 50;
	timeouts.ReadTotalTimeoutConstant = 50;
	timeouts.ReadTotalTimeoutMultiplier = 10;
	SetCommTimeouts(hComm, &timeouts);

	return TRUE;
}

void CMyPort::ClosePort()
{
	if (hComm != INVALID_HANDLE_VALUE) {
		CloseHandle(hComm);
		hComm = INVALID_HANDLE_VALUE;
	}
}

BOOL CMyPort::ReadData(BYTE * buffer, DWORD bufferSize, DWORD & bytesRead)
{
	bytesRead = 0;
	if (hComm == INVALID_HANDLE_VALUE)
		return false;

	BOOL result = ReadFile(hComm, buffer, bufferSize, &bytesRead, NULL);
	return result && bytesRead > 0;
}

BOOL CMyPort::WriteData(const BYTE * buffer, DWORD bufferSize)
{
	if (hComm == INVALID_HANDLE_VALUE) return FALSE;
	DWORD bytesWritten = 0;
	return WriteFile(hComm, buffer, bufferSize, &bytesWritten, NULL);
}

BOOL CMyPort::IsOpen() const
{
	return hComm != INVALID_HANDLE_VALUE;
}
