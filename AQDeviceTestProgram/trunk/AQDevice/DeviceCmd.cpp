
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
NFCCommandNum(0),
NFCCommandSettingNum(0),
NfcReceivelen(0),
bCardFieldOn(FALSE),
bNFCOpen(FALSE)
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
	LoadCommandData();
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
void CDeviceCmd::SetNFCCommandNum(int num)
{
	NFCCommandNum=num;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::SetFirstNFCCommandNum(int num)
{
	DebugEditCall(_T("SetFirstNFCCommandNum"));
	NFCCommandNum=num;
	NFCCommandSettingNum = NFCCommandNum;
	byte sendbuffer[MAX_COMMANDDATA];
	int intlen = commanddata.GetNdefData(NFCCommandNum, &sendbuffer[0], MAX_COMMANDDATA);
	if(NDEFDataWrite(sendbuffer, intlen))
	{
		if(PollingSettingStart(CAQCmdFormat::Reader_None, CAQCmdFormat::P2P_None,	CAQCmdFormat::Card_Hostcard))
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
BOOL CDeviceCmd::NDEFWriteChangeLoop()
{
	BOOL b=FALSE;
	DebugEditCall(_T("NDEFWriteChangeLoop"));
	byte sendbuffer[MAX_COMMANDDATA];
	int intlen = commanddata.GetNdefData(NFCCommandNum, &sendbuffer[0], MAX_COMMANDDATA);
	if(NDEFDataWrite(sendbuffer, intlen))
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
	byte sendbuffer[MAX_COMMANDDATA];
	int intlen = commanddata.GetNdefData(NFCCommandSettingNum, &sendbuffer[0], MAX_COMMANDDATA);
	if(NDEFDataWrite(sendbuffer, intlen))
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
			NDEFWrite_init();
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
void CDeviceCmd::LoadCommandData()
{
	byte apdu[MAX_COMMANDDATA];
	int apdulen = MAX_COMMANDDATA;
	CouponRecord::makeApduData("E52P", apdu, apdulen);
	commanddata.AddData(0, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	CouponRecord::makeApduData("E51B", apdu, apdulen);
	commanddata.AddData(1, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	CouponRecord::makeApduData("E53D", apdu, apdulen);
	commanddata.AddData(2, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	CouponRecord::makeApduData("E52A", apdu, apdulen);
	commanddata.AddData(3, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	CouponRecord::makeApduData("E52L", apdu, apdulen);
	commanddata.AddData(4, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	CouponRecord::makeApduData("E53K", apdu, apdulen);
	commanddata.AddData(5, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	CouponRecord::makeApduData("E51F", apdu, apdulen);
	commanddata.AddData(6, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	CouponRecord::makeApduData("E53G", apdu, apdulen);
	commanddata.AddData(7, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	CouponRecord::makeApduData("E53B", apdu, apdulen);
	commanddata.AddData(8, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	CouponRecord::makeApduData("E53C", apdu, apdulen);
	commanddata.AddData(9, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	CouponRecord::makeApduData("E51G", apdu, apdulen);
	commanddata.AddData(10, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	CouponRecord::makeApduData("E51K", apdu, apdulen);
	commanddata.AddData(11, apdu, apdulen);

	apdulen = MAX_COMMANDDATA;
	AdvertRecord::makeApduData("Galaxy Note", "samasung", "Product Ad", apdu, apdulen);
	commanddata.AddData(12, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	AdvertRecord::makeApduData("Mercedes Benz CLS", "Benz", "Brand Ad", apdu, apdulen);
	commanddata.AddData(13, apdu, apdulen);
	apdulen = MAX_COMMANDDATA;
	AdvertRecord::makeApduData("Blue Salt", "AQ Cinema", "Movie Ad", apdu, apdulen);
	commanddata.AddData(14, apdu, apdulen);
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
BOOL CDeviceCmd::PollingStartting(byte Nfcmode, byte Nfctype, byte functype, CString commanddata)
{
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
// 	if(bCardFieldOn==FALSE && NFCCommandSettingNum != NFCCommandNum)
// 	{
// 		NFCCommandSettingNum = NFCCommandNum;
// 		PostMessage(hWnd, WM_DEVICECMDCALLMESSAGE, NdefDataChange, NULL);
// 	}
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
			case NfcEventReaderType:
				{
					ReaderEventMessage(RespData+1, Resplen-1);
				}break;
			case NfcEventP2pType:
				{
					P2pEventMessage(RespData+1, Resplen-1);
				}break;
			case NfcEventCardType:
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
			DebugEditCall(_T("Unknown data"));
			CString dt = CTypeChangHelp::byteToHexbyteValue(RespData, Resplen);
			DebugEditCall(dt.GetBuffer(0));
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
void CDeviceCmd::ReaderEventMessage(byte* data, int len)
{
	DebugEditCall(_T("Reader Mode Event"));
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
// 	DebugEditCall(_T("Card Mode Event"));
// 	if(data[0]==CAQCmdFormat::CardEvent_FieldOn)
// 	{
// 		DebugEditCall(_T("FieldOn"));
// 		bCardFieldOn=TRUE;
// 		PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_COMPLET, NULL);
// 	}
// 	else if(data[0]==CAQCmdFormat::CardEvent_CardDeactivated)
// 	{
// 		DebugEditCall(_T("CardDeactivated"));
// 	}
// 	else if(data[0]==CAQCmdFormat::CardEvent_CardActivated)
// 	{
// 		DebugEditCall(_T("CardActivated"));
// 	}
// 	else if(data[0]==CAQCmdFormat::CardEvent_FieldOff)
// 	{
// 		DebugEditCall(_T("FieldOff"));
// 		PostMessage(hWnd, WM_DEVICECMDCALLMESSAGE, FiledOffMsg, NULL);
// 	}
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