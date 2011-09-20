
#include "stdAfx.h"
#include <tchar.h>

#define MAX_COMMANDDATA 1024
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CDeviceCmd::CDeviceCmd(void):
nfcopenfd(0x00)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CDeviceCmd::~CDeviceCmd(void)
{
	//컴포트 닫기
	nfcserial.Close();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::initDevice()
{
	//시리얼 통신
	nfcserial.Open(3);

	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;
	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NfcOpen, data, 0, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(&CommandData[0], CommandDatalen);

	int readsize = nfcserial.ReadData(data, MAX_COMMANDDATA);
	byte Respdata[MAX_COMMANDDATA];
	byte RespCommandData[MAX_COMMANDDATA];
	int Resplen=MAX_COMMANDDATA;
	byte RespCommand;
	byte RespError = CAQCmdFormat::RespCommandData(Respdata, readsize, &RespCommandData[0], Resplen, RespCommand);
	if(RespError==CAQCmdFormat::Ok && RespCommand==CAQCmdFormat::NfcOpen)
	{
		// 오픈 fd 값 저장
		nfcopenfd = RespCommandData[0];

		//Polling Reader TypeA Mode
		data[0]=CAQCmdFormat::Reader_TypeA;
		data[1]=CAQCmdFormat::P2P_None;
		data[2]=CAQCmdFormat::Card_None;
		CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::PollingLoopStart, data, 0, &CommandData[0], CommandDatalen);
		int sendsize = nfcserial.SendData(CommandData, CommandDatalen);

		int readsize = nfcserial.ReadData(data, MAX_COMMANDDATA);
		byte RespError = CAQCmdFormat::RespCommandData(Respdata, readsize, &RespCommandData[0], Resplen, RespCommand);
		if(RespError==CAQCmdFormat::Ok && RespCommand==CAQCmdFormat::PollingLoopStart)
		{
		}
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::EventLoop(byte* RespCommandData, int& Resplen)
{
	if(nfcserial.IsOpened())
	{
		byte data[MAX_COMMANDDATA];
		byte RespCommand;
		int len = nfcserial.ReadData(data, MAX_COMMANDDATA);
		if(len>0)
		{
// 			CString str;
// 			str.format(_T("길이:%d"),len);
// 			CString str2="data:";
// 			str2+=CTypeChangHelp::bytetohexbytevalue(data, len);
			byte RespError = CAQCmdFormat::RespCommandData(data, len, &RespCommandData[0], Resplen, RespCommand);
			if(RespError==CAQCmdFormat::Ok && RespCommand==CAQCmdFormat::EventData)
			{
				return TRUE;
			}
		}
	}
	return FALSE;

// 	byte data[1024];
// 	byte CommandData[1024];
// 	int  CommandDatalen=1024;
// 	data[0]=0x10;
// 	data[1]=0x20;
// 	data[2]=0x03;
// 	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NfcOpen, data, 3, &CommandData[0], CommandDatalen);

// 	byte data1[1024];
// 	byte RespCommandData[1024];
// 	int Resplen=1024;
// 	byte RespCommand;
// 	data1[0]=0x02;
// 	data1[1]=0x05;
// 	data1[2]=0x00;
// 	data1[3]=0x10;
// 	data1[4]=0x00;
// 	data1[5]=0x10;
// 	data1[6]=0x20;
// 	data1[7]=0x03;
// 	byte RespError = CAQCmdFormat::RespCommandData(data1, 8, &RespCommandData[0], Resplen, RespCommand);
}