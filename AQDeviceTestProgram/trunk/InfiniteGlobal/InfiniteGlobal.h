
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
	//Main Gdi Message Call
	//tag 전송 완료
	tagcomplet = 0x10
};

#endif //__INFINITEGLOBAL_B7A15A9D01DC403996FC45F7F92F52D3_H__