
/***************************************************************************************
* @ClassName	    CMyPort
* @Description      this  class is used connect a Port(COM)
* @author			SANAM SAH
* @Member			Variable: See below
*                   Function: See below
* @exception
* @see
* @version			1.0
****************************************************************************************/

#pragma once
class CMyPort
{
public:
	CMyPort();
	~CMyPort();

	BOOL OpenPort(CString portName, DWORD baudRate);
	void ClosePort();
	BOOL ReadData(BYTE* buffer, DWORD bufferSize, DWORD& bytesRead);
	BOOL WriteData(const BYTE* buffer, DWORD bufferSize);
	BOOL IsOpen() const;

private:
	HANDLE hComm;
};

