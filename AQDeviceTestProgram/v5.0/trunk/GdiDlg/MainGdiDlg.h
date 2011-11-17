
#ifndef __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
#define __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CMainGdiDlg : public IMainGdiDlg
{
	//
	CNfcUriRecord st;
	//
	CAtlListAqCmd cmdlist;
	//aq 디바이스
	CDeviceCmd AqDevice;

	CAtlList<int> comFunc;

	//Command data 저장소
	CAtlmapNfcData commanddata;

	//
	BOOL bPollingStart;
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

	//NFCOpen button
	CSuperButton NfcOpenbut;
	//NFCOpen button
	CSuperButton NfcClosebut;
	//NFCOpen button
	CSuperButton CmdMakebut;

	//NFCOpen button
	CSuperButton PollingLoopStartbut;
	//NFCOpen button
	CSuperButton PollingLoopStopbut;

	//default Command Text
	CSuperStatic DefaultCommandText;
	//Mifare Setting value
	CSuperStatic MifareValue;
	//Mifare Sector Num
	CSuperStatic MifareSectorNum;
	//Mifare Key type(Akey Bkey)
	CSuperStatic MifareKeyType;
	//Mifare Key
	CSuperStatic MifareKey;
	//Mifare Block Num(0x00~0x03)
	CSuperStatic MifareBlockNum;
	//Command Text
	CSuperStatic CommandEditText;
	//Data Command View Text
	CSuperStatic CommandListViewEditText;
	//전송 Data Command Value String
	CSuperEditImpl CommandValueStringEdit;
	//전송 Data Command
	CSuperEditImpl CommandEdit;
	//Data Command 출력 에디터
	CSuperEditImpl CommandListViewEdit;
	//Mifare Sector Edit
	CSuperEditImpl MifareSectorEdit;
	//Mifare Block Edit
	CSuperEditImpl MifareBlockEdit;
	//Mifare Key Edit
	CSuperEditImpl MifareKeyEdit;
	//NFC Mode List
	CSuperCombo NfcModeList;
	//NFC Type List
	CSuperCombo NfcTypeList;
	//NFC Command Func
	CSuperCombo NfcCommandFuncList;
	//Mifare Key Type
	CSuperCombo MifareNFCKeyType;
	//Mifare key
	CSuperCombo MifareNFCKey;

	//Ndef Default List
	CSuperCombo NdefDefaultList;

	CSuperListBox TestListBox;
	//======================================================//
	//			일반 함수
	//======================================================//
	//그림을 다시 그리기 위해서 호출
	virtual void MainGdiinvalidateRect(CRect* Rc, BOOL bErase);
	//Data Setting
	void DataSetting();
	// Command Data 만들기
	void LoadCommandData();
	//=======================================================//
	//======================================================//
	//			변수
	//======================================================//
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
	//NFC Call
	virtual BOOL NfcEventCall(WPARAM wParam);
	//User Message
	virtual BOOL UserMessage(UINT uMsg, WPARAM wParam = 0, LPARAM lParam = 0L);
	//컨트롤 Notify
	virtual BOOL ControlNotifyMessage(UINT uNotifyCode, int nID, CWindow wndCtl);

	//WM_COPYDATA Message
	virtual BOOL CopyDataMessage(PCOPYDATASTRUCT pCopyDataStruct);
	//=======================================================//
};
#endif// __MAINGDIDLG_74F736E25AB94b5dA789E4730F58F2A1_H__
