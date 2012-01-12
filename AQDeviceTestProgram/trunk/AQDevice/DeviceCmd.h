
#ifndef __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CDeviceCmd
{
	//======================================================//
	//			인터페이스 객체 선언
	//======================================================//
	IMyObject* obj;
	IOutput* debug;
	DWORD WaitTime;
public:
	enum ComKind{
		Ok =  0x00,
		CrcError = 0x01,
		UnKnownCommand = 0x02,
		Timeout = 0x03,
		NfcOpen = 0x10,
		NfcClose = 0x11,
		PollingLoopStart = 0x12,
		PollingLoopStop = 0x13,
		SetParameter = 0x14,
		GetParameter = 0x15,
		NdefDataWrite = 0x20,
		NdefDataRead = 0x21,
		NfcApduCmdResp = 0x22,
		SessionClose = 0x23,
		MifareAuth = 0x30,
		MifareRead = 0x31,
		MifareWrite = 0x32,
		MifareInc = 0x33,
		MifareDec = 0x34,
		MifareTranser = 0x35,
		MifareRestore = 0x36,
		FelicaCmdResp = 0x37,
		JewelTopazCmdResp = 0x38,
		Iso15693CmdResp = 0x39,
		Iso7816Open = 0x40,
		Iso7816Close = 0x41,
		Iso7816ApduCmdResp = 0x42,
		NfcIp1Send = 0x50,
		NfcIp1Recv = 0x51,
		NppServer = 0x52,
		NppClient = 0x53,
		EventData = 0x80,
		ReadReaderVersion = 0x99,
		None = 0xFF
	};
	//NFC 상태 플래그
	//폴링 스타트 Data
	//Tyep Value
	enum PollingEventMode{
		PollingEventType_Composite = 0x00,
		PollingEventType_Reader = 0x01,
		PollingEventType_P2p = 0x02,
		PollingEventType_Card = 0x03,
		PollingEventType_None = 0xFF
	};
	//Composite Mode Setting
	enum CompositeType{
		Composite_None = 0x00,
		Composite_AutoModeChange = 0x01,
		Composite_CardModeDataChange = 0x02
	};

	//Reader Mode Setting
	enum ReaderType{
		Reader_None = 0x00,
		Reader_TypeA = 0x01,
		Reader_TypeB = 0x02,
		Reader_Felica212 = 0x04,
		Reader_Felica424 = 0x08,
		Reader_Iso15693 = 0x10
	};

	//P2P Mode Setting
	enum P2PType{
		P2P_None = 0x00,
		P2P_106Kpassive = 0x01,
		P2P_212Kpassive = 0x02,
		P2P_424Kpassive = 0x04,
		P2P_106Kactive = 0x08,
		P2P_212Kactive = 0x10,
		P2P_424Kactive = 0x20
	};
	//NFC ReaderMode Event Discovered TargetType
	enum ReaderModeDiscovered{
		TypeA=0x01,
		MifareEtcTag=0x02,
		Mifare1k4k=0x04,
		TypeB=0x08,
		Felica=0x10,
		JewelTopaz=0x20,
		Iso15693=0x40
	};
	//Card Emulation Mode Setting
	enum CardEmulationType{
		Card_None = 0x00,
		Card_Hostcard = 0x01,
		Card_Swpcard = 0x02,
		Card_Wicard = 0x04
	};
	//NFC ReaderMode Event
	enum ReaderModeEvent{
		TargetDiscovered = 0x10,
		TargetEventLost = 0x11
	};
	//NFC P2pMode Event
	enum P2pModeEvent{
		NfcActivated=0x10,
		NfcDeactivated=0x11,
		NfcReciveData=0x12,
		NfcNppData=0x13,
		Llcp_Activated=0x14,
		Llcp_DeActivated=0x15
	};
	//NFC CardMode Event
	enum CardModeEvent{
		FieldOn = 0x11,
		CardDeactivated = 0x12,
		CardActivated = 0x13,
		FieldOff = 0x14,
		Transaction = 0x15
	};
private:
	//NFC Open fd
	byte nfcopenfd;
	//시리얼 통신 클래스
	CSerial nfcserial;
	//Resp Flag
	ComKind RespFlag;
	// 받은 데이터 길이
	byte NfcReceiveData[MAX_COMMANDDATA];
	//받은 데이터 길이
	int NfcReceivelen;
	// 받은 데이터 길이
	byte RespData[MAX_COMMANDDATA];
	//받은 데이터 길이
	int Resplen;
	// 받은 데이터 길이
	byte RespErrorData[MAX_COMMANDDATA];
	int RespErrorlen;
	//보낼 데이터(Tag data
	byte sendtagdatabuffer[MAX_COMMANDDATA];
	//보낼 데이터 길이
	int sendtagdatabufferlen;
	//
	CEvent RespEvent;
	//
	CThread NfcThread;

	//메시지 이벤트 윈도우 핸들
	HWND hWnd;
	// Nfc data num
	BOOL NFCCommandSetting;
	//시리얼 컴포트 저장
	CString ActiveComPort;
	//
	byte PollingStartCommand[POLLINGSTARTLEN+1];
	//
	BOOL bCardFieldOn;
	//
	BOOL bNFCOpen;
	//
	BOOL bISO7816Open;
	//
	byte Iso7816Opendata[2];
	//polling setting value
	PollingEventMode PollingMode;

	//P2P Mode 상태 체크 값
	//P2P 전송 후 디 엑티브 상태 후 시간 체크
	BOOL bP2PDeActiveTime;
	//시간 후 다시 P2P Client 호출
	DWORD P2PDeActiveTime;

	//Miare Read Write 후 원상복귀 타임아웃
	//타임아웃 시작 
	BOOL bMiareRWTime;
	//타임아웃 시간 설정
	DWORD MiareRWTime;

	//NFC 상태 플래그
	ComKind CmdfuncType;
	//P2P Server set
	BOOL bNppServerSet;

	//Mifare value
	byte MifareSector;
	byte MifareBlock;
	byte MifareKeyType;
	byte MifareKey[6];
	byte MifareKeylen;

	DWORD ResetLoopCount;
public:
	//생성자
	CDeviceCmd(void);
	//소멸자
	~CDeviceCmd(void);
	//실제 파서할 데이터 추출 함수
	int GetNfcLoddingData(byte* data, int& datalen);
	//이벤트 루프
	BOOL NfcLoop();
	//디바이스 초기화
	BOOL initDevice(HWND _hWnd, IMyObject* _obj);
	//디바이스 다시 초기화(시리얼 포트까지 초기화)
	BOOL ModeReset_init();
	//에러 상태 체크 함수
	BOOL GetNFCCommandErrorData(byte* ErrorData, UINT& ErrorDatalen);
	//디바이스 버전 채크
	BOOL AQDeviceVersion();
	//NFC Open
	BOOL NFCOpen();
	//NFC Close
	BOOL NFCClose();
	// 	data[0]=CAQCmdFormat::Reader_TypeA;
	// 	data[1]=CAQCmdFormat::P2P_None;
	// 	data[2]=CAQCmdFormat::Card_None;
	//Polling Start
	BOOL PollingSettingStart(byte reader, byte p2p, byte card);
	//Polling Start
	BOOL PollingStart(byte reader, byte p2p, byte card);
	//Polling ReStart
	BOOL PollingReStart();
	//Polling Stop
	BOOL PollingStop();
	//Session close
	BOOL SESSIONClose();
	//Serial Polling Loop
	ComKind NfcResponseLoop(byte* data, int readlen);
	//Apdu cmdresp
	BOOL NfcApduCommand(byte* data, int len);

	//Ndef data Write
	BOOL NDEFDataWrite(byte* data, int len);
	//Ndef data Read
	BOOL NDEFDataRead();
	//Event Call
	BOOL NfcEventCall(WPARAM wParam);
	//
	//NDEFData Change Message
	BOOL DeviceCmdCallMessage(WPARAM wParam);
	//thread 함수
	static DWORD WINAPI ThreadProcess(LPVOID lpArg);
	//Composite Mode Event
	void CompositeEventMessage(byte* data, int len);
	//Reader Mode Event
	void ReaderEventMessage(byte* data, int len);
	//P2p Mode Event
	void P2pEventMessage(byte* data, int len);
	//Card Mode Event
	void CardEventMessage(byte* data, int len);
	//
	void SetNFCCommandData(byte* senddata, int len);
	//카드 데이터 Change Loop
	BOOL NDEFWriteChangeLoop();
	//
	void NDEFWrite_init();
	//디버그 출력 창 호출
	void DebugEditCall(CString str);
	//Ndef Data Command 스트링 출력
	void NdefDataEditCall(CString str);
	//
	BOOL PollingStartting(byte Nfcmode, byte Nfctype, byte functype);

	//
	BOOL JEWELTOPAZCmdResp(byte _cmd, byte* _data, int len);
	//
	BOOL ISO15693CmdResp(byte _cmd, byte* payload, int len);
	//
	BOOL ISO7816Open(byte samIndex);
	//
	BOOL ISO7816Close();
	//
	BOOL ISO7816CmdResp(byte* cmddata, int len);
	//P2p 구현 함수
	//
	BOOL NFCIp1Send(byte mi, byte* _data, int len);
	//
	BOOL NPPServer();
	//
	BOOL NPPClient(byte* _data, int len);
	//Mifare
	//키 인증 함수
	BOOL MIFAREAuth(byte sector, byte keykind, const byte* keydata, int len);
	//Data Read 함수
	BOOL MIFARERead(byte sector, byte blocknum);
	//Data Write 함수
	BOOL MIFAREWrite(byte sector, byte blocknum, byte* _data, int len);
	//
	void MifareSetting(byte _Sector, byte _Block, byte _keytype, const byte* _key, int _keylen);
};
#endif// __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
