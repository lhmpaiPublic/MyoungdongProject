
#ifndef __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CDeviceCmd
{
	byte nfcopenfd;
	//시리얼 통신 클래스
	CSerial nfcserial;
public:
	//생성자
	CDeviceCmd(void);
	//소멸자
	~CDeviceCmd(void);
	//이벤트 루프
	BOOL EventLoop(byte* RespCommandData, int& Resplen);
	//디바이스 초기화
	void initDevice();
};
#endif// __DEVICECMD_74F736E25AB94b5dA789E4730F58F2A1_H__
