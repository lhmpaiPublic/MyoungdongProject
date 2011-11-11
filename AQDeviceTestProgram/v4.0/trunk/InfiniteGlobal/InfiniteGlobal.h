
#ifndef __INFINITEGLOBAL_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __INFINITEGLOBAL_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define BUFFSIZE_1024 1024
#define BUFFSIZE_2048 2048
#define BUFFSIZE_4096 4096

//USER Message
#define WM_MAINGDICALL WM_USER+120
//디버그 메시지 출력 에디터 호출
#define WM_COMMANDDEBUGSTRING WM_USER+121
//NFCEVENT CALL 메시지(스래드에서 호출)
#define WM_NFCEVENTCALL WM_USER + 122

//Call wParam

enum MyCmdCall{
	//NFC 상태 플래그
	//data change
	NdefDataChange = 0x01,
	//file off msg
	FiledOffMsg = 0x02,
	//
	FiledOnTimeOut=0x03,
	//P2P 데이터 변경 메시지
	P2PNdefDataChange = 0x04,
	//타임아웃(P2P에서는 아직 폰이 떨어졌는지를 판단할 수 있는 장치가 없다)
	P2PTimeOut = 0x05,
	//P2P Server(수신) 호출
	P2PServerSet = 0x06,
	//Mifare Read Write 완료 타임아웃
	MifareRWTimeOut = 0x07,
	//Main Gdi Message Call
	//tag 전송 완료
	tagcomplet = 0x10
};
//NFC CardMode Event
enum EditWriteCmd{
	DebugEdit = 0x01,
	NdefEdit = 0x02
};

#endif //__INFINITEGLOBAL_B7A15A9D01DC403996FC45F7F92F52D3_H__