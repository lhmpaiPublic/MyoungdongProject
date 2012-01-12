
#include "stdAfx.h"
#include <tchar.h>

#define CARD_FILEDTIMEOUT 5000
#define P2P_ACTIVETIMEOUT 5000
#define READER_MIFARERWTIMEOUT 3000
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
bISO7816Open(FALSE),
PollingMode(PollingEventType_None),
sendtagdatabufferlen(0),
bP2PDeActiveTime(FALSE),
P2PDeActiveTime(0),
CmdfuncType(None),
bNppServerSet(FALSE),
bMiareRWTime(FALSE),
MiareRWTime(0),
MifareSector(0),
MifareBlock(0),
MifareKeyType(0),
MifareKeylen(0),
WaitTime(0),
ResetLoopCount(3)
{
	memset(&MifareKey[0], 0x00, 6);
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
	//에러 출력 데이터 버퍼
	memset(&RespErrorData[0], NULL, MAX_COMMANDDATA);
	RespErrorlen=0;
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
BOOL CDeviceCmd::GetNFCCommandErrorData(byte* ErrorData, UINT& ErrorDatalen)
{
	BOOL b=FALSE;
	memset(&ErrorData[0], 0, ErrorDatalen);
	if(RespErrorlen>0)
	{
		//보낼 데이터(Tag data
		memcpy(&ErrorData[4], &RespErrorData[0], RespErrorlen);
		ErrorDatalen=RespErrorlen;
		b=TRUE;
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
	ZeroMemory(&sendtagdatabuffer[0], MAX_COMMANDDATA);
	memcpy(&sendtagdatabuffer[0], senddata, len);
	//보낼 데이터 길이
	sendtagdatabufferlen=len;
	NFCCommandSetting = TRUE;
	CString dt = CTypeChangHelp::byteToHexbyteValue(sendtagdatabuffer, sendtagdatabufferlen);
	NdefDataEditCall(dt);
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
	if(ResetLoopCount<=0)
	{
		ResetLoopCount=3; return FALSE;
	}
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
	memset(&RespErrorData[0], NULL, MAX_COMMANDDATA);
	RespErrorlen=0;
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
					DebugEditCall(_T("PollingEventType_P2P init Call"));
					if(PollingReStart())
					{
						DebugEditCall(_T("ReStart Start Ok"));
					}
					else
					{
						DebugEditCall(_T("ReStart Error"));
					}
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
			ResetLoopCount--;
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::AQDeviceVersion()
{
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Open
	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::ReadReaderVersion, data, 0, &CommandData[0], CommandDatalen);
	nfcserial.SendData(&CommandData[0], CommandDatalen);
	DebugEditCall(_T("ReadReaderVersion sendcommand"));
	//CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	//DebugEditCall(dt.GetBuffer(0));

	//1초 대기
	if(RespEvent.WaitForEvent(1000))
	{
		if(RespFlag==ReadReaderVersion)
		{
			if(RespData[0]<='9')
			{
				CString version = _T("AQ Device Version=>");
				TCHAR v[10]={0,};
				memcpy(&v[0], &RespData[0], Resplen);
				version+=v;
				DebugEditCall(version);
				return TRUE;
			}
		}
	}
	DebugEditCall(_T("ReadReaderVersion Faile"));
	return FALSE;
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
	WaitTime = GetTickCount();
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
			AQDeviceVersion();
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
void CDeviceCmd::MifareSetting(byte _Sector, byte _Block, byte _keytype, const byte* _key, int _keylen)
{
	MifareSector=_Sector;
	MifareBlock=_Block;
	MifareKeyType=_keytype;
	MifareKeylen=_keylen;
	memcpy(&MifareKey[0], _key, _keylen) ;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::PollingStartting(byte Nfcmode, byte Nfctype, byte functype)
{
	BOOL b=FALSE;
	//Polling Reader TypeA Mode
	byte setreader = CAQCmdFormat::Reader_None;
	byte setp2p = CAQCmdFormat::P2P_None;
	byte setcard = CAQCmdFormat::Card_None;
	CmdfuncType =(ComKind) functype;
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
			setreader = Nfctype;
			switch(Nfctype)
			{
			case Reader_TypeA:
				{
					DebugEditCall(_T("Reader_TypeA Polling Type"));
				}break;
			case Reader_TypeB:
				{
					DebugEditCall(_T("Reader_TypeB Polling Type"));
				}break;
			case Reader_Felica212:
				{
					DebugEditCall(_T("Reader_Felica212 Polling Type"));
				}break;
			case Reader_Felica424:
				{
					DebugEditCall(_T("Reader_Felica424 Polling Type"));
				}break;
			case Reader_Iso15693:
				{
					DebugEditCall(_T("Reader_Iso15693 Polling Type"));
				}break;
			}
		}break;
	case PollingEventType_P2p:
		{
			PollingMode =PollingEventType_P2p;
			DebugEditCall(_T("P2p event Mode"));
			setp2p = Nfctype;
			//P2P 서버(수진 모드 일때)
			if(CmdfuncType==NppServer)
			{
				bNppServerSet = TRUE;
			}
			switch(Nfctype)
			{
			case P2P_106Kpassive:
				{
					DebugEditCall(_T("P2P_106Kpassive Polling Type"));
				}break;
			case P2P_212Kpassive:
				{
					DebugEditCall(_T("P2P_212Kpassive Polling Type"));
				}break;
			case P2P_424Kpassive:
				{
					DebugEditCall(_T("P2P_424Kpassive Polling Type"));
				}break;
			case P2P_106Kactive:
				{
					DebugEditCall(_T("P2P_106Kactive Polling Type"));
				}break;
			case P2P_212Kactive:
				{
					DebugEditCall(_T("P2P_212Kactive Polling Type"));
				}break;
			case P2P_424Kactive:
				{
					DebugEditCall(_T("P2P_424Kactive Polling Type"));
				}break;
			}
		}break;
	case PollingEventType_Card:
		{
			PollingMode =PollingEventType_Card;
			DebugEditCall(_T("Card event Mode"));
			setcard = Nfctype;
			switch(Nfctype)
			{
			case Card_Hostcard:
				{
					DebugEditCall(_T("Card_Hostcard Polling Type"));
				}break;
			case Card_Swpcard:
				{
					DebugEditCall(_T("Card_Swpcard Polling Type"));
				}break;
			case Card_Wicard:
				{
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
		b = TRUE;
	}
	return b;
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
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
BOOL CDeviceCmd::JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len)
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen=1;
	//cmd
	memcpy(&data[sendcmdlen], &_cmd, sendcmdlen);
	//payload data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::JewelTopazCmdResp, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("JEWELTOPAZCmdResp sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==JewelTopazCmdResp)
		{
			CString respstring = CTypeChangHelp::byteToHexbyteValue(RespData, Resplen);
			CString ComFind = respstring.Right(4);
			if(dt.GetLength()>=4 && ComFind.Compare("9000")==0)
			{
				//DebugEditCall(_T("JewelTopaz Command Ok"));
				return TRUE;
			}
		}
	}
	DebugEditCall(_T("JewelTopaz Command Faile"));
	return FALSE;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
BOOL CDeviceCmd::ISO15693CmdResp(byte _cmd, byte* payload, int len)
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen=1;
	//cmd
	memcpy(&data[sendcmdlen], &_cmd, sendcmdlen);
	//payload data
	memcpy(&data[sendcmdlen], &payload[0], len);
	sendcmdlen+=len;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::Iso15693CmdResp, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("ISO15693CmdResp sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	//DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==Iso15693CmdResp)
		{
			CString respstring = CTypeChangHelp::byteToHexbyteValue(RespData, Resplen);
			CString ComFind = respstring.Right(4);
			if(dt.GetLength()>=4 && ComFind.Compare("9000")==0)
			{
				//DebugEditCall(_T("Iso15693 Command Ok"));
				return TRUE;
			}
		}
	}
	DebugEditCall(_T("Iso15693 Command Faile"));
	return FALSE;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
BOOL CDeviceCmd::ISO7816Open(byte samIndex)
{
	//ISO7816 Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 1;
	//SAM INDEX
	memcpy(&data[0], &samIndex, sendcmdlen);
	//NFC Open
	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::Iso7816Open, data, sendcmdlen, &CommandData[0], CommandDatalen);
	nfcserial.SendData(&CommandData[0], CommandDatalen);
	DebugEditCall(_T("ISO7816Open sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	//DebugEditCall(dt.GetBuffer(0));

	//1초 대기
	if(RespEvent.WaitForEvent(1000))
	{
		if(RespFlag==Iso7816Open)
		{
			// 오픈 fd 값 저장
			memcpy(&Iso7816Opendata[0], &RespData[0], 2);
			//DebugEditCall(_T("ISO7816Open Ok"));
			bISO7816Open=TRUE;
			return TRUE;
		}
	}
	DebugEditCall(_T("ISO7816Open Faile"));
	return FALSE;
}

// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
BOOL CDeviceCmd::ISO7816Close()
{
	if(bISO7816Open==FALSE)
	{
		return FALSE;
	}
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 1;
	//fd
	memcpy(&data[0], &Iso7816Opendata[1], sendcmdlen);

	//NFC Close
	data[0]=nfcopenfd;
	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::Iso7816Close, data, sendcmdlen, &CommandData[0], CommandDatalen);
	DebugEditCall(_T("Iso7816Close sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	//DebugEditCall(dt.GetBuffer(0));
	int sendsize = nfcserial.SendData(&CommandData[0], CommandDatalen);

	//1초 대기
	if(RespEvent.WaitForEvent(1000))
	{
		if(RespFlag==Iso7816Close)
		{
			//DebugEditCall(_T("Iso7816Close Ok"));
			bISO7816Open=FALSE;
			return TRUE;
		}
	}
	DebugEditCall(_T("Iso7816Close Faile"));
	return FALSE;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
BOOL CDeviceCmd::ISO7816CmdResp(byte* cmddata, int len)
{
	if(bISO7816Open==FALSE)
	{
		return FALSE;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 1;
	//fd
	memcpy(&data[0], &Iso7816Opendata[1], sendcmdlen);
	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &cmddata[0], len);
	sendcmdlen+=len;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::Iso7816ApduCmdResp, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("ISO7816CmdResp sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==Iso7816ApduCmdResp)
		{
			CString respstring = CTypeChangHelp::byteToHexbyteValue(RespData, Resplen);
			CString ComFind = respstring.Right(4);
			if(dt.GetLength()>=4 && ComFind.Compare("9000")==0)
			{
				//DebugEditCall(_T("Iso7816ApduCmdResp Command Ok"));
				return TRUE;
			}
		}
	}
	DebugEditCall(_T("Iso7816ApduCmdResp Command Faile"));
	return FALSE;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
BOOL CDeviceCmd::NFCIp1Send(byte mi, byte* _data, int len)
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 1;
	//fd
	memcpy(&data[0], &mi, sendcmdlen);
	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NfcIp1Send, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("NfcIp1Send sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==NfcIp1Send)
		{
			//DebugEditCall(_T("NfcIp1Send Command Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("NfcIp1Send Command Faile"));
	return FALSE;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
BOOL CDeviceCmd::NPPServer()
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NppServer, data, 0, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("NppServer sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==NppServer)
		{
			//DebugEditCall(_T("NppServer Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("NppServer Faile"));
	return FALSE;
}
// --------------------------------------------------------------
// |
// |
// |
// ---------------------------------------------------------------
BOOL CDeviceCmd::NPPClient(byte* _data, int len)
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 4;
	//길이 카피
	data[0] = (byte) ((len >> 24) & 0xFF);
	data[1] = (byte) ((len >> 16) & 0xFF);
	data[2] = (byte) ((len >> 8) & 0xFF);
	data[3] = (byte) (len & 0xFF);

	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NppClient, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("NppClient sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==NppClient)
		{
			DebugEditCall(_T("NppClient Command Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("NppClient Command Faile"));
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::MIFAREAuth(byte sector, byte keykind, const byte* keydata, int len)
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 2;
	//길이 카피
	data[0] = sector;
	data[1] = keykind;

	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &keydata[0], len);
	sendcmdlen+=len;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::MifareAuth, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("MifareAuth sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==MifareAuth)
		{
			//DebugEditCall(_T("MifareAuth Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("MifareAuth Faile"));
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::MIFARERead(byte sector, byte blocknum)
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 2;
	//길이 카피
	data[0] = sector;
	data[1] = blocknum;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::MifareRead, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("MifareRead sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==MifareRead)
		{
			//DebugEditCall(_T("MifareRead Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("MifareRead Faile"));
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::MIFAREWrite(byte sector, byte blocknum, byte* _data, int len)
{
	if(bNFCOpen==FALSE)
	{
		return FALSE;
	}
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	int sendcmdlen = 2;
	//길이 카피
	data[0] = sector;
	data[1] = blocknum;

	//cmddata n Apdu data
	memcpy(&data[sendcmdlen], &_data[0], len);
	sendcmdlen+=len;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::MifareWrite, data, sendcmdlen, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	DebugEditCall(_T("MifareWrite sendcommand"));
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	DebugEditCall(dt.GetBuffer(0));
	//1초 대기
	if(RespEvent.WaitForEvent(500))
	{
		if(RespFlag==MifareWrite)
		{
			//DebugEditCall(_T("MifareWrite Ok"));
			return TRUE;
		}
	}
	DebugEditCall(_T("MifareWrite Faile"));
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
			if(bMiareRWTime==TRUE)
			{
				if(MiareRWTime<=GetTickCount())
				{
					bMiareRWTime=FALSE;
					PostMessage(hWnd, WM_MAINGDICALL, MifareRWTimeOut, NULL);
				}
			}

		}break;
	case PollingEventType_P2p:
		{
			switch(CmdfuncType)
			{
			case NppClient:
				{
					if(bP2PDeActiveTime == FALSE && NFCCommandSetting==TRUE)
					{
						NFCCommandSetting = FALSE;
						PostMessage(hWnd, WM_MAINGDICALL, P2PNdefDataChange, NULL);
					}
					else if(bP2PDeActiveTime==TRUE)
					{
						if(P2PDeActiveTime<=GetTickCount())
						{
							bP2PDeActiveTime=FALSE;
							NFCCommandSetting = FALSE;
							PostMessage(hWnd, WM_MAINGDICALL, P2PTimeOut, NULL);
						}
					}
				}
				break;
			case NppServer:
				{
					if(bNppServerSet == TRUE)
					{
						bNppServerSet = FALSE;
						PostMessage(hWnd, WM_MAINGDICALL, P2PServerSet, NULL);
					}
				}break;
			}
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
				CString timestring="";
				timestring.Format("RespTime: %.3f 초",(GetTickCount()-WaitTime)/1000.f);
				DebugEditCall(timestring.GetBuffer(0));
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
		case JewelTopazCmdResp:
			{
				RespFlag=JewelTopazCmdResp;
				RespEvent.SetEvent();
			}break;
		case Iso15693CmdResp:
			{
				RespFlag=Iso15693CmdResp;
				RespEvent.SetEvent();
			}break;
		case Iso7816Open:
			{
				RespFlag=Iso7816Open;
				RespEvent.SetEvent();
			}break;
		case Iso7816Close:
			{
				RespFlag=Iso7816Close;
				RespEvent.SetEvent();
			}break;
		case Iso7816ApduCmdResp:
			{
				RespFlag=Iso7816ApduCmdResp;
				RespEvent.SetEvent();
			}break;
		case NfcIp1Send:
			{
				RespFlag=NfcIp1Send;
				RespEvent.SetEvent();
			}break;
		case NppServer:
			{
				RespFlag=NppServer;
				RespEvent.SetEvent();
			}break;
		case NppClient:
			{
				RespFlag=NppClient;
				RespEvent.SetEvent();
			}break;
		case ReadReaderVersion:
			{
				RespFlag=ReadReaderVersion;
				RespEvent.SetEvent();
			}break;
		case MifareAuth:
			{
				RespFlag=MifareAuth;
				RespEvent.SetEvent();
			}break;
		case MifareRead:
			{
				RespFlag=MifareRead;
				RespEvent.SetEvent();
			}break;
		case MifareWrite:
			{
				RespFlag=MifareWrite;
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
	memcpy(&RespErrorData[0], &data[0], readlen);
	RespErrorlen=readlen;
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
	case P2PNdefDataChange:
		{
			if(NPPClient(sendtagdatabuffer, sendtagdatabufferlen))
			{
				DebugEditCall(_T("NPPClient Ok"));
			}
			else
			{
				DebugEditCall(_T("NPPClient Fiale"));
			}
		}break;
	case P2PTimeOut:
		{
			if(NPPClient(sendtagdatabuffer, sendtagdatabufferlen))
			{
				DebugEditCall(_T("Time Out NPPClient Ok"));
			}
			else
			{
				DebugEditCall(_T("NPPClient Fiale"));
			}
		}break;
	case P2PServerSet:
		{
			if(NPPServer())
			{
				DebugEditCall(_T("P2PServerSet Ok"));
			}
			else
			{
				DebugEditCall(_T("P2PServerSet Fiale"));
			}
		}break;
	case MifareRWTimeOut:
		{
			if(PollingReStart())
			{
				DebugEditCall(_T("ReStart Ok"));
			}
			else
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
	switch(data[0])
	{
	case TargetDiscovered:
		{
			switch(data[1])
			{
			case TypeA:
				{
					DebugEditCall(_T("TypeA"));
					byte sendbuffer[MAX_COMMANDDATA];
					int intlen = CTypeChangHelp::ChangeHexCord(CAQCmdFormat::mau, &sendbuffer[0], MAX_COMMANDDATA);
					if(NfcApduCommand(sendbuffer, intlen))
					{
						DebugEditCall(_T("event Apdu Ok"));
					}
					else
					{
						DebugEditCall(_T("No AQ Card"));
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
				}break;
			case MifareEtcTag:
				{
					DebugEditCall(_T("MifareEtcTag"));
				}break;
			case Mifare1k4k:
				{
					DebugEditCall(_T("Mifare1k4k"));
					switch(CmdfuncType)
					{
					case MifareRead:
						{
							if(MifareKeylen>0 && MIFAREAuth(MifareSector, CAQCmdFormat::MIFAREKEY_ABKEY[MifareKeyType], &MifareKey[0], MifareKeylen))
							{
								if(MIFARERead(MifareSector, MifareBlock))
								{
									CString dt=_T("Mifare ReadData => ");
									dt += CTypeChangHelp::byteToHexbyteValue(RespData, Resplen);
									DebugEditCall(dt.GetBuffer(0));

									DebugEditCall(_T("Mifare1k4k Read Ok"));
									bMiareRWTime=TRUE;
									MiareRWTime=GetTickCount()+READER_MIFARERWTIMEOUT;
									return;
								}
							}
						}
						break;
					case MifareWrite:
						{
							if(MifareKeylen>0 && MIFAREAuth(MifareSector, CAQCmdFormat::MIFAREKEY_ABKEY[MifareKeyType], &MifareKey[0], MifareKeylen))
							{
								sendtagdatabuffer, sendtagdatabufferlen;
								if(sendtagdatabufferlen>46)
								{
									DebugEditCall(_T("Write data overflow"));
									return;
								}
								for (int block = 0, sddt = 0; block < 3; block++, sddt+=16)
								{
									if(MIFAREWrite(MifareSector, block, &sendtagdatabuffer[sddt], 16)==FALSE)
									{
										DebugEditCall(_T("Write FAILE"));
										break;
									}
								}
							}
						}break;
					}
					if(ModeReset_init()==FALSE)
					{
						DebugEditCall(_T("ReStart Error"));
					}
				}break;
			case TypeB:
				{
					DebugEditCall(_T("TypeB"));
				}break;
			case Felica:
				{
					DebugEditCall(_T("Felica"));
				}break;
			case JewelTopaz:
				{
					DebugEditCall(_T("JewelTopaz"));
				}break;
			case Iso15693:
				{
					DebugEditCall(_T("Iso15693"));
				}break;
			}
		}break;
	case TargetEventLost:
		{
			DebugEditCall(_T("TargetEventLost"));
			if(PollingReStart())
			{
				DebugEditCall(_T("ReStart Ok"));
			}
			else
			{
				DebugEditCall(_T("ReStart Error"));
			}

		}break;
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
	switch(data[0])
	{
	case NfcActivated:
		{
			DebugEditCall(_T("NfcActivated"));

		}break;
	case NfcDeactivated:
		{
			DebugEditCall(_T("NfcDeactivated"));

		}break;
	case NfcReciveData:
		{
			DebugEditCall(_T("NfcReciveData"));

		}break;
	case NfcNppData:
		{
			DebugEditCall(_T("NfcNppData"));
			byte p2pdata[MAX_COMMANDDATA];
			memcpy(&p2pdata[0], &data[1], len-1);
			int sendcmdlen = 2;
			DebugEditCall(_T("NPP Data"));
			CString dt = CTypeChangHelp::byteToHexbyteValue(p2pdata, len-1);
			DebugEditCall(dt.GetBuffer(0));

		}break;
	case Llcp_Activated:
		{
			DebugEditCall(_T("Llcp_Activated"));
		}break;
	case Llcp_DeActivated:
		{
			DebugEditCall(_T("Llcp_DeActivated"));
			bP2PDeActiveTime=TRUE;
			P2PDeActiveTime=GetTickCount()+P2P_ACTIVETIMEOUT;
		}break;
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
	switch(data[0])
	{
	case FieldOn:
		{
			DebugEditCall(_T("FieldOn"));
			bCardFieldOn=TRUE;
		}break;
	case CardDeactivated:
		{
			DebugEditCall(_T("CardDeactivated"));
		}break;
	case CardActivated:
		{
			DebugEditCall(_T("CardActivated"));
		}break;
	case FieldOff:
		{
			DebugEditCall(_T("FieldOff"));
			PostMessage(hWnd, WM_MAINGDICALL, FiledOffMsg, NULL);
		}break;
	case Transaction:
		{
			DebugEditCall(_T("NdefComplete"));
			PostMessage(hWnd, WM_MAINGDICALL, tagcomplet, NULL);
		}break;
	}
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CDeviceCmd::DebugEditCall(CString str)
{
	UINT len = str.GetLength();
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], str.GetBuffer(), len);
	PostMessage(hWnd, WM_COMMANDDEBUGSTRING,DebugEdit,(LPARAM)data);
}
//--------------------------------------------------------------
//|
//| //
//|
//---------------------------------------------------------------
void CDeviceCmd::NdefDataEditCall(CString str)
{
	UINT len = str.GetLength();
	byte* data = new byte[len+5];
	ZeroMemory(data, len+5);
	memcpy(&data[0], &len, 4);
	memcpy(&data[4], str.GetBuffer(), len);
	PostMessage(hWnd, WM_COMMANDDEBUGSTRING,NdefEdit,(LPARAM)data);
}