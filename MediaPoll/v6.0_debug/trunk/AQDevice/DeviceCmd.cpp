
#include "stdAfx.h"
#include <tchar.h>

#define MODECHANGE_B7A15A9D01DC403996FC45F7F92F52D3

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CDeviceCmd::CDeviceCmd(void):
nfcopenfd(0x00),
RespFlag(UnKnownCommand),
bPolling(FALSE),
SettingType(NfcEventUnKnownType),
NFCCommandNum(0),
NfcReceivelen(0)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CDeviceCmd::~CDeviceCmd(void)
{
	if(bPolling)
	{
		PollingStop();
	}
	if(nfcopenfd!=0x00)
	{
		NFCClose(); RespFlag=None;
	}
	//컴포트 닫기
	nfcserial.Close();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CDeviceCmd::initDevice(HWND _hWnd, IMyObject* _obj)
{
	//========================================
	// 오브젝트 관리 생성 관리 클래스
	//========================================
	obj=_obj;
	//========================================
	// 디버그 출력 클래스
	//========================================
	debug=obj->GetOutputObject();

	LoadCommandData();
	hWnd = _hWnd;
	//시리얼 통신
	nfcserial.Open(3);
	NfcThread.Create(ThreadProcess, (LPVOID)this);
	RespEvent.Create();

	//NFC Open
	if(NFCOpen())
	{
		//Polling Start
		//Reader Mode TypeA
		if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
		{
			SettingType=NfcEventReaderType;
		}
	}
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

	//1초 대기
	if(RespEvent.WaitForEvent(2000))
	{
		if(RespFlag==NfcOpen)
		{
			// 오픈 fd 값 저장
			nfcopenfd = RespData[0];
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
BOOL CDeviceCmd::NFCClose()
{
	//NFC Open
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	//NFC Close
	data[0]=nfcopenfd;
	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NfcClose, data, 1, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(&CommandData[0], CommandDatalen);

	//1초 대기
	if(RespEvent.WaitForEvent(1000))
	{
		if(RespFlag==NfcClose)
		{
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
BOOL CDeviceCmd::PollingStart(BOOL bData, byte reader, byte p2p, byte card)
{
	if(bPolling==FALSE)
	{
		//
		byte data[MAX_COMMANDDATA];
		byte CommandData[MAX_COMMANDDATA];
		int  CommandDatalen=MAX_COMMANDDATA;

		//Polling Reader TypeA Mode
		// 	data[0]=CAQCmdFormat::Reader_TypeA;
		// 	data[1]=CAQCmdFormat::P2P_None;
		// 	data[2]=CAQCmdFormat::Card_None;
		if(bData)
		{
			PollingStartData[NfcEventUnKnownType]=0;
			PollingStartData[NfcEventReaderType]=reader;
			PollingStartData[NfcEventP2pType]=p2p;
			PollingStartData[NfcEventCardType]=card;
		}
		data[0]=PollingStartData[NfcEventReaderType];
		data[1]=PollingStartData[NfcEventP2pType];
		data[2]=PollingStartData[NfcEventCardType];
		CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::PollingLoopStart, data, 3, &CommandData[0], CommandDatalen);
		int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
		//1초 대기
		if(RespEvent.WaitForEvent(1000))
		{
			if(RespFlag==PollingLoopStart)
			{
				bPolling=TRUE;
				return TRUE;
			}
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::PollingStop()
{
	if(bPolling==TRUE)
	{
		//
		byte data[MAX_COMMANDDATA];
		byte CommandData[MAX_COMMANDDATA];
		int  CommandDatalen=MAX_COMMANDDATA;

		CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::PollingLoopStop, data, 0, &CommandData[0], CommandDatalen);
		int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
		//1초 대기
		if(RespEvent.WaitForEvent(1000))
		{
			if(RespFlag==PollingLoopStop)
			{
				bPolling=FALSE;
				return TRUE;
			}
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
	//1초 대기
	if(RespEvent.WaitForEvent(1000))
	{
		if(RespFlag==SessionClose)
		{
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
BOOL CDeviceCmd::NfcApduCommand(byte* data, int len)
{
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NfcApduCmdResp, data, len, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	if(RespEvent.WaitForEvent(1000))
	{
		if(RespFlag==NfcApduCmdResp)
		{
			CString dt = CTypeChangHelp::byteToHexbyteValue(RespData, Resplen);
			//debug->Write(dt.GetBuffer(0));
			CString ComFind = dt.Right(4);
			//debug->Write(ComFind.GetBuffer(0));
			if(dt.GetLength()>=4 && ComFind.Compare("9000")==0)
			{
				return TRUE;
			}
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
BOOL CDeviceCmd::NDEFDataWrite(byte* data, int len)
{
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NdefDataWrite, data, len, &CommandData[0], CommandDatalen);
	CString dt = CTypeChangHelp::byteToHexbyteValue(CommandData, CommandDatalen);
	//debug->Write(dt.GetBuffer(0));
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	if(RespEvent.WaitForEvent(1000))
	{
		if(RespFlag==NdefDataWrite)
		{
			NDEFDataRead();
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
BOOL CDeviceCmd::NDEFDataRead()
{
	//
	byte data[MAX_COMMANDDATA];
	byte CommandData[MAX_COMMANDDATA];
	int  CommandDatalen=MAX_COMMANDDATA;

	CAQCmdFormat::makeCommandData(CAQCmdFormat::stx_aqformat, CAQCmdFormat::NdefDataRead, data, 0, &CommandData[0], CommandDatalen);
	int sendsize = nfcserial.SendData(CommandData, CommandDatalen);
	//1초 대기
	if(RespEvent.WaitForEvent(1000))
	{
		if(RespFlag==NdefDataRead)
		{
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
int CDeviceCmd::GetNfcLoddingData(byte* data, int& datalen)
{
	if(NfcReceivelen)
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
			//
			//남은 데이터 조정
			NfcReceivelen-=datalen;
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
				RespFlag=EventData;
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
			debug->Write(_T("CrcError"));
			if(PollingStop())
			{
				//Polling Start
				//Reader Mode TypeA
				if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
				{
					SettingType=NfcEventReaderType;
				}
			}
		}break;
	case UnKnownCommand:
		{
			debug->Write(_T("UnKnownCommand"));
			if(PollingStop())
			{
				//Polling Start
				//Reader Mode TypeA
				if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
				{
					SettingType=NfcEventReaderType;
				}
			}
		}break;
	case Timeout:
		{
			debug->Write(_T("Timeout"));
			if(PollingStop())
			{
				//Polling Start
				//Reader Mode TypeA
				if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
				{
					SettingType=NfcEventReaderType;
				}
			}
		}break;
	default:
		{
			CString dt = CTypeChangHelp::byteToHexbyteValue(RespData, Resplen);
			//debug->Write(dt.GetBuffer(0));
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
	if(data[0]==CAQCmdFormat::ReaderEvent_TargetDiscovered)
	{
		byte sendbuffer[MAX_COMMANDDATA];
		int intlen = CTypeChangHelp::ChangeHexCord(CAQCmdFormat::mau, &sendbuffer[0], MAX_COMMANDDATA);
		if(NfcApduCommand(sendbuffer, intlen))
		{
			debug->Write(_T("event Apdu Ok"));
		}
		else
		{
			if(PollingStop())
			{
				//Polling Start
				//Reader Mode TypeA
				if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
				{
					SettingType=NfcEventReaderType;
				}
			}
			return;
		}

#ifdef MODECHANGE_B7A15A9D01DC403996FC45F7F92F52D3

		intlen = CTypeChangHelp::ChangeHexCord(CAQCmdFormat::mode_w_cmd, &sendbuffer[0], MAX_COMMANDDATA);
		if(NfcApduCommand(sendbuffer, intlen))
		{
			debug->Write(_T("Card Mode Change Ok"));
		}
		else
		{
			if(PollingStop())
			{
				//Polling Start
				//Reader Mode TypeA
				if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
				{
					SettingType=NfcEventReaderType;
				}
			}
			return;
		}

		if(PollingStop())
		{
			intlen = commanddata.GetNdefData(NFCCommandNum, &sendbuffer[0], MAX_COMMANDDATA);
			if(NDEFDataWrite(sendbuffer, intlen))
			{
				if(PollingStart(TRUE, CAQCmdFormat::Reader_None, CAQCmdFormat::P2P_None,	CAQCmdFormat::Card_Hostcard))
				{
					PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_COMPLET, NULL);
					SettingType=NfcEventCardType;
				}
				else
				{
					if(PollingStop())
					{
						//Polling Start
						//Reader Mode TypeA
						if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
						{
							SettingType=NfcEventReaderType;
						}
					}
				}
			}
			else
			{
				if(PollingStop())
				{
					//Polling Start
					//Reader Mode TypeA
					if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
					{
						SettingType=NfcEventReaderType;
					}
				}
				return;
			}
		}
		else
		{
			if(PollingStop())
			{
				//Polling Start
				//Reader Mode TypeA
				if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
				{
					SettingType=NfcEventReaderType;
				}
			}
			return;
		}
#else
		intlen = commanddata.GetData(NFCCommandNum, &sendbuffer[0], MAX_COMMANDDATA);
		if(NfcApduCommand(sendbuffer, intlen))
		{
			PostMessage(hWnd, WM_NFCAQDEVICEMESSAGE, AQDCMSG_COMPLET, NULL);
		}
		else
		{
			if(PollingStop())
			{
				//Polling Start
				//Reader Mode TypeA
				if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
				{
					SettingType=NfcEventReaderType;
				}
			}
			return;
		}
		if(SESSIONClose())
		{
			debug->Write(_T("Session Ok"));
		}
		else
		{
			debug->Write(_T("Session Ok"));
			if(PollingStop())
			{
				//Polling Start
				//Reader Mode TypeA
				if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
				{
					SettingType=NfcEventReaderType;
				}
			}
		}
#endif

	}else if(data[0]==CAQCmdFormat::ReaderEvent_TargetEventLost)
	{
		if(PollingStop())
		{
			//Polling Start
			//Reader Mode TypeA
			if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
			{
				SettingType=NfcEventReaderType;
			}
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

}
//--------------------------------------------------------------
//|
//| //Event Call
//|
//---------------------------------------------------------------
void CDeviceCmd::CardEventMessage(byte* data, int len)
{
	if(data[0]==CAQCmdFormat::CardEvent_FieldOn)
	{
		debug->Write(_T("FieldOn"));
	}
	else if(data[0]==CAQCmdFormat::CardEvent_CardDeactivated)
	{
		debug->Write(_T("CardDeactivated"));
	}
	else if(data[0]==CAQCmdFormat::CardEvent_CardActivated)
	{
		debug->Write(_T("CardActivated"));
	}
	else if(data[0]==CAQCmdFormat::CardEvent_FieldOff)
	{
		debug->Write(_T("FieldOff"));
		if(PollingStop())
		{
			//Polling Start
			//Reader Mode TypeA
			if(PollingStart(TRUE, CAQCmdFormat::Reader_TypeA, CAQCmdFormat::P2P_None, CAQCmdFormat::Card_None))
			{
				SettingType=NfcEventReaderType;
			}
		}
	}
}