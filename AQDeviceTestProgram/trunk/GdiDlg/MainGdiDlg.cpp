#include "stdAfx.h"
#include "MainGdiDlg.h"

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CMainGdiDlg::CMainGdiDlg():
debug(NULL),
obj(NULL),
hWnd(NULL)
{}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CMainGdiDlg::~CMainGdiDlg()
{
}
//--------------------------------------------------------------
//|
//|사용중인 객체를 메모리에서 제거한다
//|
//---------------------------------------------------------------
void CMainGdiDlg::ControlDestroy()
{
	CommandListViewEditText.DestroyWindow();
	CommandListViewEdit.DestroyWindow();
	CommandEditText.DestroyWindow();
	CommandEdit.DestroyWindow();
	CommandValueStringEdit.DestroyWindow();
	NfcModeList.DestroyWindow();
	NfcTypeList.DestroyWindow();
	NfcOpenbut.DestroyWindow();
	NfcClosebut.DestroyWindow();
	CmdMakebut.DestroyWindow();
	PollingLoopStartbut.DestroyWindow();
	PollingLoopStopbut.DestroyWindow();
	NfcCommandFuncList.DestroyWindow();
}
//--------------------------------------------------------------
//|
//|선언된 객체를 생성한다
//|
//---------------------------------------------------------------
void CMainGdiDlg::initInterfaceObject(IMyObject* _obj)
{
	//========================================
	// 오브젝트 관리 생성 관리 클래스
	//========================================
	obj=_obj;
}
//--------------------------------------------------------------
//|
//|dlg 초기화 
//|
//---------------------------------------------------------------
void CMainGdiDlg::initDlg(HWND _hWnd)
{
	//========================================
	// HWND 저장
	//========================================
	hWnd = _hWnd;
	//========================================
	// Rgn으로 원을 그린다
	//========================================
	//
	fontinfo.lfHeight   = 21;
	fontinfo.lfWeight   = 0;
	fontinfo.lfEscapement  = 0;
	fontinfo.lfOrientation  = 0;
	fontinfo.lfWeight   = FW_BOLD;
	fontinfo.lfItalic   = FALSE;
	fontinfo.lfUnderline  = FALSE;
	fontinfo.lfStrikeOut  = FALSE;
	fontinfo.lfCharSet   = DEFAULT_CHARSET;
	fontinfo.lfOutPrecision = OUT_DEFAULT_PRECIS;
	fontinfo.lfClipPrecision = CLIP_CHARACTER_PRECIS;
	fontinfo.lfQuality   = DEFAULT_QUALITY;
	fontinfo.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
	_tcscpy_s(fontinfo.lfFaceName,sizeof(fontinfo.lfFaceName),_T("굴림체"));
	fontcolor=RGB(255,0,0);

	//Composite Mode Setting
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Composite, CAQCmdFormat::Composite_CardModeDataChange, "CardModeDataChange");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Composite, CAQCmdFormat::Composite_AutoModeChange, "AutoModeChange");	

	//Reader Mode Setting
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Reader, CAQCmdFormat::Reader_Iso15693, "Reader_Iso15693");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Reader, CAQCmdFormat::Reader_Felica424, "Reader_Felica424");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Reader, CAQCmdFormat::Reader_Felica212, "Reader_Felica212");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Reader, CAQCmdFormat::Reader_TypeB, "Reader_TypeB");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Reader, CAQCmdFormat::Reader_TypeA, "Reader_TypeA");

	//P2P Mode Setting
	cmdlist.AddData(CAQCmdFormat::PollingEventType_P2p, CAQCmdFormat::P2P_424Kactive, "P2P_424Kactive");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_P2p, CAQCmdFormat::P2P_212Kactive, "P2P_212Kactive");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_P2p, CAQCmdFormat::P2P_106Kactive, "P2P_106Kactive");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_P2p, CAQCmdFormat::P2P_424Kpassive, "P2P_424Kpassive");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_P2p, CAQCmdFormat::P2P_212Kpassive, "P2P_212Kpassive");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_P2p, CAQCmdFormat::P2P_106Kpassive, "P2P_106Kpassive");
	
	//Card Emulation Mode Setting
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Card, CAQCmdFormat::Card_Wicard, "Card_Wicard");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Card, CAQCmdFormat::Card_Swpcard, "Card_Swpcard");
	cmdlist.AddData(CAQCmdFormat::PollingEventType_Card, CAQCmdFormat::Card_Hostcard, "Card_Hostcard");

	CRect parentRect;
	::GetClientRect(_hWnd, &parentRect);

	//NFC Open
	NfcOpenbut.Create(hWnd, CRect(parentRect.left,parentRect.top+ 5, parentRect.left+120, parentRect.top+40),_T("NFCOpen"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTON_NFCOPEN);
	//NFC Close
	NfcClosebut.Create(hWnd, CRect(parentRect.left+120,parentRect.top+ 5, parentRect.left+240, parentRect.top+40),_T("NFCClose"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTON_NFCCLOSE);
	//Command Data Make
	CmdMakebut.Create(hWnd, CRect(parentRect.right-90,parentRect.top+ 40, parentRect.right-10, parentRect.top+80),_T("CmdMake"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTON_CMDMAKE);

	//Polling Start
	PollingLoopStartbut.Create(hWnd, CRect(parentRect.left+610, parentRect.bottom-270, parentRect.left+710, parentRect.bottom-240),_T("PollingStart"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTON_POLLINGLOOPSTART);
	//Polling Stop
	PollingLoopStopbut.Create(hWnd, CRect(parentRect.left+720, parentRect.bottom-270, parentRect.left+820, parentRect.bottom-240),_T("PollingStop"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERBUTTON_POLLINGLOOPSTOP);

	//COMMAND Text
	CommandEditText.Create(hWnd, CRect(parentRect.left, parentRect.top+50, parentRect.left+80, parentRect.top+80),_T("COMMAND"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERSTATIC);
	//COMMAND View Text
	CommandListViewEditText.Create(hWnd, CRect(parentRect.left, parentRect.bottom-230, parentRect.left+200, parentRect.bottom-210),_T("COMMAND VIEW"), WS_CHILD | WS_VISIBLE , 0, IDC_SUPERSTATIC);

	DWORD dwEditStyle = WS_VISIBLE|WS_CHILD|WS_BORDER|WS_HSCROLL|ES_MULTILINE;;
	//COMMAND
	CommandValueStringEdit.Create(hWnd, CRect(parentRect.left+80, parentRect.top+40, parentRect.right-100, parentRect.top+80), _T(""), dwEditStyle, WS_EX_CLIENTEDGE, IDC_SUPEREDIT_COMMANDAPDUSTRING);
	//Edit Style
	//DWORD dwEditStyle = WS_VISIBLE|WS_CHILD|WS_BORDER|WS_HSCROLL|ES_MULTILINE;;
	//COMMAND
	CommandEdit.Create(hWnd, CRect(parentRect.left, parentRect.top+80, parentRect.right, parentRect.top+125), _T(""), dwEditStyle, WS_EX_CLIENTEDGE, IDC_SUPEREDIT_COMMAND);
	//Edit Style
	DWORD dwEditMultilineStyle = WS_VISIBLE|WS_CHILD|WS_BORDER|WS_HSCROLL|WS_VSCROLL|ES_MULTILINE;
	//COMMAND View
	CommandListViewEdit.Create(hWnd, CRect(parentRect.left, parentRect.bottom-200, parentRect.right, parentRect.bottom), _T(""), dwEditMultilineStyle, WS_EX_CLIENTEDGE, IDC_SUPEREDIT_COMMANDVIEW);
	

	//Combo Style
	DWORD dwStyle = WS_VISIBLE|WS_CHILD|WS_BORDER | WS_CLIPCHILDREN | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED;
	NfcModeList.Create(hWnd, CRect(parentRect.left, parentRect.bottom-270, parentRect.left+200, parentRect.bottom-245), _T(""), dwStyle,NULL, IDC_SUPERCOMBO_NFCPOLLINGMODE );
	NfcModeList.SetItemHeight(-1,25);
	NfcModeList.AddString("Composite Mode");
	NfcModeList.AddString("Reader Mode");
	NfcModeList.AddString("P2P Mode");
	NfcModeList.AddString("Card Emulation Mode");
	NfcModeList.SetCurSel(1);

	NfcTypeList.Create(hWnd, CRect(parentRect.left+200, parentRect.bottom-270, parentRect.left+400, parentRect.bottom-245), _T(""), dwStyle,NULL, IDC_SUPERCOMBO_NFCPOLLINGTYPE );
	NfcTypeList.SetItemHeight(-1,25);
	cmdlist.GetCmdNameCombo(CAQCmdFormat::PollingEventType_Reader, &NfcTypeList);
	NfcTypeList.SetCurSel(0);

	NfcCommandFuncList.Create(hWnd, CRect(parentRect.left+400, parentRect.bottom-270, parentRect.left+600, parentRect.bottom-245), _T(""), dwStyle,NULL, IDC_SUPERCOMBO_NFCPOLLINGTYPE );
	NfcCommandFuncList.SetItemHeight(-1,25);
	NfcCommandFuncList.AddString("NdefDataWrite");
	comFunc.AddHead(CAQCmdFormat::NdefDataWrite);
	NfcCommandFuncList.AddString("NdefDataRead");
	comFunc.AddHead(CAQCmdFormat::NdefDataRead);
	NfcCommandFuncList.AddString("NfcApduCmdResp");
	comFunc.AddHead(CAQCmdFormat::NfcApduCmdResp);
	NfcCommandFuncList.AddString("SessionClose");
	comFunc.AddHead(CAQCmdFormat::SessionClose);
	NfcCommandFuncList.AddString("MifareAuth");
	comFunc.AddHead(CAQCmdFormat::MifareAuth);
	NfcCommandFuncList.AddString("MifareRead");
	comFunc.AddHead(CAQCmdFormat::MifareRead);
	NfcCommandFuncList.AddString("MifareWrite");
	comFunc.AddHead(CAQCmdFormat::MifareWrite);
	NfcCommandFuncList.AddString("MifareInc");
	comFunc.AddHead(CAQCmdFormat::MifareInc);
	NfcCommandFuncList.AddString("MifareDec");
	comFunc.AddHead(CAQCmdFormat::MifareDec);
	NfcCommandFuncList.AddString("MifareTranser");
	comFunc.AddHead(CAQCmdFormat::MifareTranser);
	NfcCommandFuncList.AddString("MifareRestore");
	comFunc.AddHead(CAQCmdFormat::MifareRestore);
	NfcCommandFuncList.AddString("NppServer");
	comFunc.AddHead(CAQCmdFormat::NppServer);
	NfcCommandFuncList.AddString("NppClient");
	comFunc.AddHead(CAQCmdFormat::NppClient);
	NfcCommandFuncList.SetCurSel(0);
	if(AqDevice.initDevice(hWnd, obj))
	{
	}
}
//--------------------------------------------------------------
//|
//|Dlg 그리기 함수
//|
//---------------------------------------------------------------
void CMainGdiDlg::DrawPaint()
{
	CPaintDC dc(hWnd);
}
//--------------------------------------------------------------
//|
//| 버튼 클릭 이벤트 메시지
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ButtonClickedMessage(UINT uNotifyCode, int nID)
{
	BOOL b=FALSE;
	switch(nID)
	{
	case IDC_SUPERBUTTON_NFCOPEN:
		{
			AqDevice.NFCOpen();
		}break;
	case IDC_SUPERBUTTON_NFCCLOSE:
		{
			AqDevice.NFCClose();
		}break;
	case IDC_SUPERBUTTON_POLLINGLOOPSTART:
		{
			int cursel =  NfcTypeList.GetCurSel();
			CString str;
			NfcTypeList.GetLBText(cursel,str);
			AqDevice.NFCClose();

		}break;
	case IDC_SUPERBUTTON_POLLINGLOOPSTOP:
		{
			AqDevice.PollingStop();
		}break;
	case IDC_SUPERBUTTON_CMDMAKE:
		{
		}break;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|강제로 다시 그리기
//|
//---------------------------------------------------------------
void CMainGdiDlg::MainGdiinvalidateRect(CRect* Rc, BOOL bErase)
{
	InvalidateRect(hWnd, Rc, bErase);
	//InvalidateRect를 강제로 바로 실행 하기 위해존제..
	UpdateWindow(hWnd);
}
//--------------------------------------------------------------
//|
//|//User Message
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::UserMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch(uMsg)
	{
	case WM_MAINGDICALL:
		{
// 			CString str="ddddddddddddddd";
// 			ATOM atom = GlobalAddAtom(str); 
// 			PostMessage(hWnd, WM_MAINGDICALL,0,(LPARAM)atom);
// 			char vc_b[256]; 
// 			ATOM atom = (ATOM)lParam; 
// 			GlobalGetAtomName(atom, vc_b, 256); 
// 			CommandListViewEdit.MultiAddText(vc_b);

		}break;
	case WM_COMMANDDEBUGSTRING:
		{
			char vc_b[256]; 
			ATOM atom = (ATOM)lParam; 
			GlobalGetAtomName(atom, vc_b, 256); 
			CommandListViewEdit.MultiAddText(vc_b);

		}break;
	default:
		{
		}break;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|//User Message
//|
//---------------------------------------------------------------
BOOL CMainGdiDlg::ControlNotifyMessage(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	switch(uNotifyCode)
	{
	case CBN_SELCHANGE:
		{
			switch(nID)
			{
			case IDC_SUPERCOMBO_NFCPOLLINGMODE:
				{
					int cursel = NfcModeList.GetCurSel();
					NfcTypeList.ResetContent();
					cmdlist.GetCmdNameCombo(cursel, &NfcTypeList);
					NfcTypeList.SetCurSel(0);
				}break;
			}

		}break;
	default:
		{
		}break;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|//Data Setting
//|
//---------------------------------------------------------------
void CMainGdiDlg::DataSetting()
{

}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------

BOOL CMainGdiDlg::NfcEventCall(WPARAM wParam)
{
	return AqDevice.NfcEventCall(wParam);;
}