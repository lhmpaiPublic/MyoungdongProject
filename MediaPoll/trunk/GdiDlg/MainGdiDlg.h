
#ifndef __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CWTLIExplorer;
class CCouponPopDlg;
class CMainGdiDlg : public IMainGdiDlg
{
	DWORD aniFlag;
	DWORD aniTime;
public:
	//생성자
	CMainGdiDlg();
	//소멸자
	~CMainGdiDlg();
	//=================스래드 함수===========================//

	//=======================================================//
	//			변수 선언
	//======================================================//
	HWND hWnd;
	ULONG_PTR m_gdiplusToken;
	//======================================================//
	//			인터페이스 객체 선언
	//======================================================//
	IMyObject* obj;
	IOutput* debug;
	//======================================================//
	//			버튼 객체
	//======================================================//
	CComPtr<WMPLib::IWMPPlayer4> pWMP;
	CComPtr<WMPLib::IWMPControls> pCtrl;
	CComPtr<WMPLib::IWMPSettings> pSetting;
	//
	CSuperStatic mpw;
	//모드 변경 버튼
	CSuperButton couponbtn1;
	CSuperButton couponbtn2;
	CSuperButton couponbtn3;
	CSuperButton couponbtn4;
	CSuperButton couponbtn5;
	CSuperButton couponbtn6;
	CSuperButton couponbtn7;
	CSuperButton couponbtn8;
	CSuperButton couponbtn9;
	CSuperButton couponbtn10;
	CSuperButton couponbtn11;
	CSuperButton couponbtn12;

	CWTLIExplorer* pBrowser;

	//경로 저장
	CString FilePath;
	int filenum;

	//
	CCouponPopDlg* coupondlg;
	//aq 디바이스
	CDeviceCmd AqDevice;
	//|=============================================
	//|듀얼아이 카드 클래스 생성
	//|==================================================
	//CDualiCardMg* dualicard;
	BOOL bCardConnection;
	int NFCCommandNum;
	BOOL bCouponClick;
	//======================================================//
	//			일반 함수
	//======================================================//
	//그림을 다시 그리기 위해서 호출
	virtual void MainGdiinvalidateRect(CRect* Rc, BOOL bErase);

	CString   ChangeExt(CString sPathName, CString sNewExt, char find=_T('\\'));

	void buttonAnimation();
	//=======================================================//
	//======================================================//
	//			변수
	//======================================================//
	CListBox List;
	//폰트 설정
	LOGFONT fontinfo;
	//폰트 칼라
	COLORREF fontcolor;

	//======================================================//
	//			인터페이스 선언 재 정의 함수
	//======================================================//
	//초기 생성 
	virtual void initInterfaceObject(IMyObject* _obj);
	//클래스에 있는 객체 메모리 해제
	virtual void ControlDestroy();
	//Dlg 클래스 초기화
	virtual void initDlg(HWND _hWnd);
	//Dlg 그리기 함수
	virtual void DrawPaint();
	//버튼 클릭 메시지(버튼 클릭 전체)
	virtual BOOL ButtonClickedMessage(UINT uNotifyCode, int nID);

	//
	virtual BOOL MediaPlayTimer(UINT_PTR nIDEvent);
	//NFC Call
	virtual BOOL NfcEventCall(WPARAM wParam);
	//UI 조정 이벤트 받기 위한 함수
	virtual BOOL NfcAqDeviceMessage(WPARAM wParam);
	//
	//virtual BOOL CardFindConnectLoop(DWORD* conectflag);
	//=======================================================//
};
#endif// __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
