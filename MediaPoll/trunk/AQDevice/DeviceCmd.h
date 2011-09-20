
#ifndef __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define MAX_COMMANDDATA 1024
#define THREAD_LOOPTIME 200
class CDeviceCmd
{
	//======================================================//
	//			인터페이스 객체 선언
	//======================================================//
	IMyObject* obj;
	IOutput* debug;
	//NFC 상태 플래그
	enum ComKind{
		None =  0x00,
		NfcOpen = 0x10,
		NfcClose = 0x11,
		PollingLoopStart = 0x12,
		PollingLoopStop = 0x13,
		SetParameter = 0x14,
		GetParameter = 0x15,
		NdefDataWrite = 0x20,
		NdefDataRead = 0x21,
		NfcApduCmdResp = 0x22,
		Iso7816Open = 0x40,
		Iso7816Close = 0x41,
		Iso7816ApduCmdResp = 0x42,
		EventData = 0x80,
		ReadReaderVersion = 0x99};
	//NFC Open fd
	byte nfcopenfd;
	//시리얼 통신 클래스
	CSerial nfcserial;
	//Resp Flag
	ComKind RespFlag;
	// 받은 데이터 길이
	byte RespData[MAX_COMMANDDATA];
	//받은 데이터 길이
	int Resplen;
	//
	CEvent RespEvent;
	//
	CThread NfcThread;
	//
	BOOL bPolling;
	//Polling Type

	//메시지 이벤트 윈도우 핸들
	HWND hWnd;

public:
	//생성자
	CDeviceCmd(void);
	//소멸자
	~CDeviceCmd(void);
	//이벤트 루프
	BOOL NfcLoop();
	//디바이스 초기화
	void initDevice(HWND _hWnd, IMyObject* _obj);
	//NFC Open
	BOOL NFCOpen();
	//NFC Close
	BOOL NFCClose();
	//Polling Start
	BOOL PollingStart(byte reader, byte p2p, byte card);
	//Polling Stop
	BOOL PollingStop();
	//Serial Polling Loop
	ComKind NfcResponseLoop(byte* data, int readlen);
	//Apdu cmdresp
	BOOL NfcApduCommand(byte* data, int len);

	//Event Call
	BOOL NfcEventCall();

	//thread 함수
	static DWORD WINAPI ThreadProcess(LPVOID lpArg);
};
#endif// __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
