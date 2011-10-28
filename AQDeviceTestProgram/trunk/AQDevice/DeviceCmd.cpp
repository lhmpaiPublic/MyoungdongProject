
#include "stdAfx.h"
#include <tchar.h>

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CDeviceCmd::CDeviceCmd(void):
nfcopenfd(0x00),
RespFlag(UnKnownCommand),
NFCCommandSetting(FALSE),
NfcReceivelen(0),
bCardFieldOn(FALSE),
bNFCOpen(FALSE),
PollingMode(PollingEventType_None),
sendtagdatabufferlen(0)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CDeviceCmd::~CDeviceCmd(void)
{
	PollingStop();
	NFCClose(); RespFlag=None;
	//컴포트 닫기
	nfcserial.Close();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::initDevice(HWND _hWnd, IMyObject* _obj)
{
	BOOL b=FALSE;
	//========================================
	// 오브젝트 관리 생성 관리 클래스
	//========================================
	obj=_obj;
	//========================================
	// 디버그 출력 클래스
	//========================================
	debug=MYDEBUG;
	hWnd = _hWnd;

	//COM 포트 레지스트리 검색
	vector<CString> valueString;
	CRegistHelp::GetFindRegKeyEnumValue(HKEY_LOCAL_MACHINE, _T("HARDWARE\\DEVICEMAP\\SERIALCOMM"), valueString);
	ActiveComPort="";
	for (int i = 0; i <(int) valueString.size(); i++)
	{
		if(valueString[i].Compare(_T("COM1"))!=0&&valueString[i].Compare(_T("COM2"))!=0)
		{
			DebugEditCall(valueString[i]);
			//시리얼 통신
			if(nfcserial.Open(valueString[i]))
			{
				DebugEditCall(_T("Serial Open ok"));
				//스래드 작동
				NfcThread.Create(ThreadProcess, (LPVOID)this);
				RespEvent.Create();
				ActiveComPort=valueString[i];
// 				//NFC Open
// 				if(NFCOpen())
// 				{
// 					ActiveComPort=valueString[i];
// 					b=TRUE;
// 					break;
//				}
				b=TRUE;
				break;
			}
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::SetNFCCommandData(byte* senddata, int len)
{
	//보낼 데이터(Tag data
	memcpy(&sendtagdatabuffer[0], senddata, len);
	//보낼 데이터 길이
	sendtagdatabufferlen=len;
	NFCCommandSetting = TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NDEFWriteChangeLoop()
{
	BOOL b=FALSE;
	DebugEditCall(_T("NDEFWriteChangeLoop"));
	if(NDEFDataWrite(sendtagdatabuffer, sendtagdatabufferlen))
	{
		if(PollingReStart())
		{
			b=TRUE;
			DebugEditCall(_T("Card Mode Start Ok"));
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::NDEFWrite_init()
{
	DebugEditCall(_T("NDEFWriteChangeLoop"));
	if(NDEFDataWrite(sendtagdatabuffer, sendtagdatabufferlen))
	{
		if(PollingReStart())
		{
			DebugEditCall(_T("Card Mode Start Ok"));
		}
		else
		{
			DebugEditCall(_T("Card Mode Start Error"));
		}
	}
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::ModeReset_init()
{
	BOOL b=FALSE;
	DebugEditCall(_T("Mode ReStart"));
	NFCClose();
	//컴포트 닫기
	nfcserial.Close();
	//
	NfcReceivelen=0;
	RespFlag=None;
	memset(&NfcReceiveData[0], NULL, MAX_COMMANDDATA);
	memset(&RespData[0], NULL, MAX_COMMANDDATA);
	//시리얼 통신
	if(ActiveComPort.GetLength()>3 && nfcserial.Open(ActiveComPort))
	{
		DebugEditCall(_T("Serial Open ok"));
		//NFC Open
		if(NFCOpen())
		{
			switch(PollingMode)
			{
			case PollingEventType_Composite:
				{

				}break;
			case PollingEventType_Reader:
				{
					DebugEditCall(_T("PollingEventType_Reader init Call"));
					if(PollingReStart())
					{
						DebugEditCall(_T("ReStart Start Ok"));
					}
					else
					{
						DebugEditCall(_T("ReStart Error"));
					}

				}break;
			case PollingEventType_P2p:
				{

				}break;
			case PollingEventType_Card:
				{
					DebugEditCall(_T("PollingEventType_Card init Call"));
					if(NDEFDataWrite(sendtagdatabuffer, sendtagdatabufferlen))
					{
						if(PollingReStart())
						{
							DebugEditCall(_T("ReStart Ok"));
						}
						else
						{
							DebugEditCall(_T("ReStart Error"));
						}
					}
				}break;
			}
			b=TRUE;
		}
	}
	return b;
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NFCOpen()
{
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Open
	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NfcOpen, data, 0, &CommandData[0], CommandDatalen);
	nfcserial.SendData(&CommandData[0], CommandDatalen);
	DebugEditCall(_T("sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));

	//1초 대기
	if(RespEvent.WaitForEvent(1000))
	{
		if(RespFlag==NfcOpen)
		{
			// 오픈 fd 값 저장
			nfcopenfd = RespData[0];
			DebugEditCall(_T("NFCOpen Ok"));
			bNFCOpen=TRUE;
			return TRUE;
		}
	}
	DebugEditCall(_T("NFCOpen Faile"));
	return FALSE;
}

//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NFCClose()
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Close
	data[0]=nfcopenfd;
	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NfcClose, data, 1, &CommandData[0], CommandDatalen);
	DebugEditCall(_T("sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	int sendsize = nfcserial.SendData(&CommandData[0], CommandDatalen);

	//1초 대기
	if(RespEvent.WaitForEvent(1000))
	{
		if(RespFlag==NfcClose)
		{
			DebugEditCall(_T("NFCClose Ok"));
			bNFCOpen=FALSE;
			return TRUE;
		}
	}
	DebugEditCall(_T("NFCClose Faile"));
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::PollingStartting(byte Nfcmode, byte Nfctype, byte functype)
{
	//Polling Reader TypeA Mode
	byte setreader = CAQCmdFormat::Reader_None;
	byte setp2p = CAQCmdFormat::P2P_None;
	byte setcard = CAQCmdFormat::Card_None;
	switch(Nfcmode)
	{
	case PollingEventType_Composite:
		{
			PollingMode = PollingEventType_Composite;
			DebugEditCall(_T("Composite event Mode"));
			switch(Nfctype)
			{
			case Composite_AutoModeChange:
				{
				}break;
			case Composite_CardModeDataChange:
				{
				}break;
			}
		}break;
	case PollingEventType_Reader:
		{
			PollingMode =PollingEventType_Reader;
			DebugEditCall(_T("Reader event Mode"));
			switch(Nfctype)
			{
			case Reader_TypeA:
				{
					setreader = CAQCmdFormat::Reader_TypeA;
					DebugEditCall(_T("Reader_TypeA Polling Type"));
				}break;
			case Reader_TypeB:
				{
					setreader = CAQCmdFormat::Reader_TypeB;
					DebugEditCall(_T("Reader_TypeB Polling Type"));
				}break;
			case Reader_Felica212:
				{
					setreader = CAQCmdFormat::Reader_Felica212;
					DebugEditCall(_T("Reader_Felica212 Polling Type"));
				}break;
			case Reader_Felica424:
				{
					setreader = CAQCmdFormat::Reader_Felica424;
					DebugEditCall(_T("Reader_Felica424 Polling Type"));
				}break;
			case Reader_Iso15693:
				{
					setreader = CAQCmdFormat::Reader_Iso15693;
					DebugEditCall(_T("Reader_Iso15693 Polling Type"));
				}break;
			}
		}break;
	case PollingEventType_P2p:
		{
			PollingMode =PollingEventType_P2p;
			DebugEditCall(_T("P2p event Mode"));
			switch(Nfctype)
			{
			case P2P_106Kpassive:
				{
					setp2p = CAQCmdFormat::P2P_106Kpassive;
					DebugEditCall(_T("P2P_106Kpassive Polling Type"));
				}break;
			case P2P_212Kpassive:
				{
					setp2p = CAQCmdFormat::P2P_212Kpassive;
					DebugEditCall(_T("P2P_212Kpassive Polling Type"));
				}break;
			case P2P_424Kpassive:
				{
					setp2p = CAQCmdFormat::P2P_424Kpassive;
					DebugEditCall(_T("P2P_424Kpassive Polling Type"));
				}break;
			case P2P_106Kactive:
				{
					setp2p = CAQCmdFormat::P2P_106Kactive;
					DebugEditCall(_T("P2P_106Kactive Polling Type"));
				}break;
			case P2P_212Kactive:
				{
					setp2p = CAQCmdFormat::P2P_212Kactive;
					DebugEditCall(_T("P2P_212Kactive Polling Type"));
				}break;
			case P2P_424Kactive:
				{
					setp2p = CAQCmdFormat::P2P_424Kactive;
					DebugEditCall(_T("P2P_424Kactive Polling Type"));
				}break;
			}
		}break;
	case PollingEventType_Card:
		{
			PollingMode =PollingEventType_Card;
			DebugEditCall(_T("Card event Mode"));
			switch(Nfctype)
			{
			case Card_Hostcard:
				{
					setcard = CAQCmdFormat::Card_Hostcard;
					DebugEditCall(_T("Card_Hostcard Polling Type"));
				}break;
			case Card_Swpcard:
				{
					setcard = CAQCmdFormat::Card_Swpcard;
					DebugEditCall(_T("Card_Swpcard Polling Type"));
				}break;
			case Card_Wicard:
				{
					setcard = CAQCmdFormat::Card_Wicard;
					DebugEditCall(_T("Card_Wicard Polling Type"));
				}break;
			}
		}break;
	default:
		{
			PollingMode =PollingEventType_None;
			DebugEditCall(_T("None event Mode"));
		}break;
	}
	if(PollingMode != PollingEventType_None && PollingSettingStart(setreader, setp2p,	setcard))
	{
		DebugEditCall(_T("Polling Start Ok"));
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::PollingSettingStart(byte reader, byte p2p, byte card)
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	//
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//Polling Reader TypeA Mode
	// 	data[0]=CAQCmdFormat::Reader_TypeA;
	// 	data[1]=CAQCmdFormat::P2P_None;
	// 	data[2]=CAQCmdFormat::Card_None;
	PollingStartCommand[0]=reader;
	PollingStartCommand[1]=p2p;
	PollingStartCommand[2]=card;
	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::PollingLoopStart, PollingStartCommand, POLLINGSTARTLEN, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==PollingLoopStart)
		{
			DebugEditCall(_T("Polling Start Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("Polling Start Faile"));
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::PollingStart(byte reader, byte p2p, byte card)
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	//
	byte StartCommand[POLLINGSTARTLEN+1];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	StartCommand[0]=reader;
	StartCommand[1]=p2p;
	StartCommand[2]=card;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::PollingLoopStart, StartCommand, POLLINGSTARTLEN, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==PollingLoopStart)
		{
			DebugEditCall(_T("Polling Start Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("Polling Start Faile"));
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::PollingReStart()
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	//
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;
	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::PollingLoopStart, PollingStartCommand, POLLINGSTARTLEN, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==PollingLoopStart)
		{
			DebugEditCall(_T("Polling ReStart Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("Polling ReStart Faile"));
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::PollingStop()
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::PollingLoopStop, data, 0, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==PollingLoopStop)
		{
			DebugEditCall(_T("Polling Stop Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("Polling Stop Faile"));
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::SESSIONClose()
{
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::SessionClose, data, 0, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(1000))
	{
		if(RespFlag==SessionClose)
		{
			DebugEditCall(_T("SESSIONClose Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("SESSIONClose Faile"));
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NfcApduCommand(byte* data, int len)
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NfcApduCmdResp, data, len, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==NfcApduCmdResp)
		{
			CString respstring = CTypeChangHelp::byteToHexbyteValue(RespData, Resplen);
			CString ComFind = respstring.Right(4);
			if(dt.GetLength()>=4 && ComFind.Compare("9000")==0)
			{
				DebugEditCall(_T("NfcApduCommand Ok"));
				return TRUE;
			}
		}
	}
	DebugEditCall(_T("NfcApduCommand Faile"));
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NDEFDataWrite(byte* data, int len)
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NdefDataWrite, data, len, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==NdefDataWrite)
		{
			DebugEditCall(_T("NDEFDataWrite Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("NDEFDataWrite Faile"));
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NDEFDataRead()
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NdefDataRead, data, 0, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==NdefDataRead)
		{
			DebugEditCall(_T("NDEFDataRead Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("NDEFDataRead Faile"));
	return FALSE;
}
//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
int CDeviceCmd::GetNfcLoddingData(byte* data, int& datalen)
{
	if(NfcReceivelen>0)
	{
		memset(&data[0], NULL, datalen);
		//Resp 데이터 길이
		byte lenth[2];
		lenth[0]=NfcReceiveData[2];
		lenth[1]=NfcReceiveData[1];
		//데이터 길이 
		memcpy(&datalen, &lenth[0], 2);
		//stx len + len len 2 +  Crc len 추가
		datalen+=5;
		if(NfcReceivelen>=datalen)
		{
			memcpy(&data[0], &NfcReceiveData[0], datalen);
			DebugEditCall(_T("RespData"));
			CString dt = CTypeChangHelp::byteToHexbyteValue(data, datalen);
			DebugEditCall(dt.GetBuffer(0));
			//
			//남은 데이터 조정
			NfcReceivelen-=datalen;
			if(NfcReceivelen<4) NfcReceivelen=0;
			if(NfcReceivelen>0)
			{
				byte backdata[MAX_COMMANDDATA];
				memcpy(&backdata[0], &NfcReceiveData[datalen], NfcReceivelen);
				//조정 데이터 저장
				memcpy(&NfcReceiveData[0], &backdata[0], NfcReceivelen);
			}
			return datalen;
		}
	}
	return 0;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NfcLoop()
{
	switch(PollingMode)
	{
	case PollingEventType_Composite:
		{

		}break;
	case PollingEventType_Reader:
		{

		}break;
	case PollingEventType_P2p:
		{

		}break;
	case PollingEventType_Card:
		{
			if(bCardFieldOn==FALSE && NFCCommandSetting==TRUE)
			{
				NFCCommandSetting = FALSE;
				PostMessage(hWnd, WM_MAINGDICALL, NdefDataChange, NULL);
			}
		}break;
	}
	if(NfcReceivelen==0)
	{
		if(nfcserial.IsOpened())
		{
			memset(&NfcReceiveData[0], NULL, MAX_COMMANDDATA);
			NfcReceivelen = nfcserial.ReadData(NfcReceiveData, MAX_COMMANDDATA);
		}
	}
	// 받은 데이터 길이
	int datalen=MAX_COMMANDDATA;
	byte data[MAX_COMMANDDATA];
	Resplen = GetNfcLoddingData(&data[0], datalen);
	if(Resplen>0)
	{
		byte RespError;
		switch(RespError = NfcResponseLoop(data, Resplen))
		{
		case EventData:
			{
				PostMessage(hWnd, WM_NFCEVENTCALL, EventData, NULL);
			}break;
		case NfcOpen:
			{
				RespFlag=NfcOpen;
				RespEvent.SetEvent();
			}break;
		case NfcClose:
			{
				RespFlag=NfcClose;
				RespEvent.SetEvent();
			}break;
		case PollingLoopStart:
			{
				RespFlag=PollingLoopStart;
				RespEvent.SetEvent();
			}break;
		case PollingLoopStop:
			{
				RespFlag=PollingLoopStop;
				RespEvent.SetEvent();
			}break;
		case NfcApduCmdResp:
			{
				RespFlag=NfcApduCmdResp;
				RespEvent.SetEvent();
			}break;
		case SessionClose:
			{
				RespFlag=SessionClose;
				RespEvent.SetEvent();
			}break;
		case NdefDataWrite:
			{
				RespFlag=NdefDataWrite;
				RespEvent.SetEvent();
			}break;
		case NdefDataRead:
			{
				RespFlag=NdefDataRead;
				RespEvent.SetEvent();
			}break;
		case CrcError:
			{
				RespFlag=CrcError;
				PostMessage(hWnd, WM_NFCEVENTCALL, RespError, NULL);
			}break;
		case UnKnownCommand:
			{
				RespFlag=UnKnownCommand;
				PostMessage(hWnd, WM_NFCEVENTCALL, RespError, NULL);
			}break;
		case Timeout:
			{
				RespFlag=Timeout;
				PostMessage(hWnd, WM_NFCEVENTCALL, RespError, NULL);
			}break;
		default:
			{
				RespFlag=None;
				PostMessage(hWnd, WM_NFCEVENTCALL, RespError, NULL);
			}break;
		}
	}
	return FALSE;
}
//Serial Polling Loop
CDeviceCmd::ComKind CDeviceCmd::NfcResponseLoop(byte* data, int readlen)
{
	Resplen=MAX_COMMANDDATA;
	byte RespCommand;
	byte RespError = CAQCmdFormat::RespCommandData(data, readlen, &RespData[0], Resplen, RespCommand);
	if(RespError==CAQCmdFormat::Ok)
	{
		return (CDeviceCmd::ComKind)RespCommand;
	}
	//에러 코드가 발생할 때 데이터를 모두 출력하게 한다
	memcpy(&RespData[0], &data[0], readlen);
	Resplen=readlen;
	return (CDeviceCmd::ComKind)RespError;
}

//--------------------------------------------------------------
//|
//| 
//|
//---------------------------------------------------------------
DWORD WINAPI CDeviceCmd::ThreadProcess(LPVOID lpArg)
{
	CDeviceCmd *aqdevice = (CDeviceCmd *)lpArg;
	while (aqdevice->NfcThread.IsRunning() && aqdevice->NfcThread.WaitForThread(THREAD_LOOPTIME)==FALSE)
	{
		aqdevice->NfcLoop();
	}
	return 0;
}
//--------------------------------------------------------------
//|
//| //Event Call
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NfcEventCall(WPARAM wParam)
{
	switch(wParam)
	{
	case EventData:
		{
			switch(RespData[0])
			{
			case PollingEventType_Reader:
				{
					ReaderEventMessage(RespData+1, Resplen-1);
				}break;
			case PollingEventType_P2p:
				{
					P2pEventMessage(RespData+1, Resplen-1);
				}break;
			case PollingEventType_Card:
				{
					CardEventMessage(RespData+1, Resplen-1);
				}break;
			}
		}break;
	case CrcError:
		{
			DebugEditCall(_T("CrcError"));
			if(ModeReset_init()==FALSE)
			{
				DebugEditCall(_T("ReStart Error"));
			}
		}break;
	case UnKnownCommand:
		{
			DebugEditCall(_T("UnKnownCommand"));
			if(ModeReset_init()==FALSE)
			{
				DebugEditCall(_T("ReStart Error"));
			}
		}break;
	case Timeout:
		{
			DebugEditCall(_T("Timeout"));
			if(ModeReset_init()==FALSE)
			{
				DebugEditCall(_T("ReStart Error"));
			}
		}break;
	default:
		{
			DebugEditCall(_T("Error Data Full View"));
			CString dt = CTypeChangHelp::byteToHexbyteValue(RespData, Resplen);
			DebugEditCall(dt.GetBuffer(0));
			CString errdata;
			errdata.Format(_T("ErrorCode:%02x"), wParam);
			DebugEditCall(errdata.GetBuffer(0));
			if(ModeReset_init()==FALSE)
			{
				DebugEditCall(_T("ReStart Error"));
			}
		}break;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//| //Event Call
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::DeviceCmdCallMessage(WPARAM wParam)
{
	switch(wParam)
	{
	case NdefDataChange:
		{
			BOOL bError = TRUE;
			DebugEditCall(_T("Ndef Change"));
			if(PollingStop())
			{
				if(NDEFWriteChangeLoop())
				{
					bError=FALSE;
				}
			}
			if(bError && ModeReset_init())
			{
				DebugEditCall(_T("ReStart Ok"));
			}
		}break;
	case FiledOffMsg:
		{
			bCardFieldOn=FALSE;	
		}break;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//| //Event Call
//|
//---------------------------------------------------------------
void CDeviceCmd::CompositeEventMessage(byte* data, int len)
{
	DebugEditCall(_T("Composite Mode Event"));
	if(ModeReset_init()==FALSE)
	{
		DebugEditCall(_T("ReStart Error"));
	}
}
//--------------------------------------------------------------
//|
//| //Event Call
//|
//---------------------------------------------------------------
void CDeviceCmd::ReaderEventMessage(byte* data, int len)
{
	DebugEditCall(_T("Reader Mode Event"));
	if(data[0]==CAQCmdFormat::ReaderEvent_TargetDiscovered)
	{
		byte sendbuffer[MAX_COMMANDDATA];
		int intlen = CTypeChangHelp::ChangeHexCord(CAQCmdFormat::mau, &sendbuffer[0], MAX_COMMANDDATA);
		if(NfcApduCommand(sendbuffer, intlen))
		{
			DebugEditCall(_T("event Apdu Ok"));
		}
		else
		{
			if(ModeReset_init()==FALSE)
			{
				DebugEditCall(_T("ReStart Error"));
			}
			return;
		}

		if(NfcApduCommand(sendtagdatabuffer, sendtagdatabufferlen))
		{
			PostMessage(hWnd, WM_MAINGDICALL, tagcomplet, NULL);
		}
		else
		{
			if(ModeReset_init()==FALSE)
			{
				DebugEditCall(_T("ReStart Error"));
			}
			return;
		}
		if(SESSIONClose())
		{
			DebugEditCall(_T("Session Ok"));
		}
		else
		{
			DebugEditCall(_T("Session Fiale"));
			if(ModeReset_init()==FALSE)
			{
				DebugEditCall(_T("ReStart Error"));
			}
		}

	}else if(data[0]==CAQCmdFormat::ReaderEvent_TargetEventLost)
	{
		DebugEditCall(_T("TargetEventLost"));
// 		if(ModeReset_init()==FALSE)
// 		{
// 			DebugEditCall(_T("ReStart Error"));
// 		}
		if(PollingReStart())
		{
			DebugEditCall(_T("ReStart Ok"));
		}
		else
		{
			DebugEditCall(_T("ReStart Error"));
		}
	}
}
//--------------------------------------------------------------
//|
//| //Event Call
//|
//---------------------------------------------------------------
void CDeviceCmd::P2pEventMessage(byte* data, int len)
{
	DebugEditCall(_T("P2P Mode Event"));
	if(ModeReset_init()==FALSE)
	{
		DebugEditCall(_T("ReStart Error"));
	}
}
//--------------------------------------------------------------
//|
//| //Event Call
//|
//---------------------------------------------------------------
void CDeviceCmd::CardEventMessage(byte* data, int len)
{
	DebugEditCall(_T("Card Mode Event"));
	if(data[0]==CAQCmdFormat::CardEvent_FieldOn)
	{
		DebugEditCall(_T("FieldOn"));
		bCardFieldOn=TRUE;
	}
	else if(data[0]==CAQCmdFormat::CardEvent_CardDeactivated)
	{
		DebugEditCall(_T("CardDeactivated"));
	}
	else if(data[0]==CAQCmdFormat::CardEvent_CardActivated)
	{
		DebugEditCall(_T("CardActivated"));
	}
	else if(data[0]==CAQCmdFormat::CardEvent_FieldOff)
	{
		DebugEditCall(_T("FieldOff"));
		PostMessage(hWnd, WM_MAINGDICALL, FiledOffMsg, NULL);
	}else if(data[0]==CAQCmdFormat::CardEvent_Transaction)
	{
		DebugEditCall(_T("NdefComplete"));
		PostMessage(hWnd, WM_MAINGDICALL, tagcomplet, NULL);
	}
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CDeviceCmd::DebugEditCall(CString str)
{
	ATOM atom = GlobalAddAtom(str); 
	PostMessage(hWnd, WM_COMMANDDEBUGSTRING,0,(LPARAM)atom);
}